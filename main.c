#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include "library.h"
#include <string.h>
#include <unistd.h>  // For sleep()

// Global flag to track writer status
int writer_in_progress = 0;

// Function prototypes
void display_menu();
void handle_operation(int choice);

int main()
{
    int choice;
    char msg1[] = "\n\n\033[1;92mWELCOME TO LIBRARY\033[0m\n";

    char msg2[] = "\n\n\033[1;92mLibrary system is initializing...\033[0m\n";
    initialize_library();
    
    usleep(100000);
    system("clear"); // For Linux/Mac
    for (int i = 0; i < strlen(msg1); i++)
    {
        printf("%c", msg1[i]);
        fflush(stdout);
        usleep(40000); 
    }

    for (int i = 0; i < strlen(msg2); i++)
    {
        printf("%c", msg2[i]);
        fflush(stdout);
        usleep(65000); 
    }

    usleep(100000);

    while (1)
    {
        display_menu();
        fflush(stdout); 
        scanf("%d", &choice);

        handle_operation(choice);

        if (choice == 0)
        {
            break;
        }
    }

    return 0;
}

void display_menu()
{
    usleep(500000);

    // Clear screen (optional, uncomment if desired)
    system("clear"); // For Linux/Mac
    // system("cls");   // For Windows

    printf("\n\n");
    printf("\033[1;92m==============================================\033[0m\n"); // Light green
    printf("\033[1;92m       📚 Library Management System        \033[0m\n");    // Light green
    printf("\033[1;92m==============================================\033[0m\n"); // Light green
    printf("Please choose an operation:\n\n");

    // Option colors
    printf("\033[1;36m 1.\033[0m ➜ Add a Reader 📖\n");                // Cyan
    printf("\033[1;36m 2.\033[0m ➜ Add a Writer ✍️\n");                 // Cyan
    printf("\033[1;36m 3.\033[0m ➜ Add a Book 📚\n");                  // Cyan
    printf("\033[1;36m 4.\033[0m ➜ Remove a Book ❌\n");               // Cyan
    printf("\033[1;36m 5.\033[0m ➜ Update a Book 🔄\n");               // Cyan
    printf("\033[1;36m 6.\033[0m ➜ View All Books 📖\n");              // Cyan
    printf("\033[1;36m 7.\033[0m ➜ View No. of Current Readers 👥\n"); // Cyan

    if (writer_in_progress)
    {
        printf("\033[1;36m 8.\033[0m ➜ End Writer's Turn ⏹️\n"); // Cyan
        printf("\033[1;36m 9.\033[0m ➜ Borrow Book 📚\n");      // Cyan
        printf("\033[1;36m10.\033[0m ➜ Return Book 🔙\n");      // Cyan
    }

    printf("\033[1;31m 0.\033[0m ➜ Exit ❌\n"); // Red

    printf("\n\033[1;92m==============================================\033[0m\n"); // Light green
    printf("\033[1;36mEnter your choice: \033[0m");
}

void handle_operation(int choice)
{
    int reader_id, writer_id;
    char book_name[50];
    int book_id;

    switch (choice)
    {
    case 1:
        if (writer_in_progress)
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m Cannot add reader while a writer is active.\n");
            break;
        }
        printf("\n\033[1;34m🆔 Enter Reader ID: \033[0m");
        fflush(stdout);
        scanf("%d", &reader_id);

        ReaderArgs *args = malloc(sizeof(ReaderArgs));
        args->reader_id = reader_id;
        args->chosen_book_id = IssueBook();


        pthread_t reader_thread;
        pthread_create(&reader_thread, NULL, (void *)add_reader, (void *)args);
        pthread_detach(reader_thread);
        sleep(1);
        break;

    case 2:
        if (writer_in_progress)
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m Writer is already active. Please end current writer first.\n");
            break;
        }
        printf("\n\033[1;34m🆔 Enter Writer ID: \033[0m");
        fflush(stdout);
        scanf("%d", &writer_id);
        add_writer(writer_id);
        writer_in_progress = 1;
        break;

    case 3:
        if (!writer_in_progress)
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m A writer must be active to add books.\n");
            break;
        }
        printf("\n\033[1;34m📖 Enter Book Name: \033[0m");
        fflush(stdout);
        scanf("%s", book_name);
        add_book(book_name);
        break;

    case 4:
        if (!writer_in_progress)
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m A writer must be active to remove books.\n");
            break;
        }
        printf("\n\033[1;34m📖 Enter Book Name to remove: \033[0m");
        fflush(stdout);
        scanf("%s", book_name);
        remove_book(book_name);
        break;

    case 5:
        if (!writer_in_progress)
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m A writer must be active to update books.\n");
            break;
        }
        printf("\n\033[1;34m✏️ Enter Old Book Name to Update: \033[0m");
        fflush(stdout);
        scanf("%s", book_name);

        char new_name[50];
        printf("\n\033[1;34m🆕 Enter New Book Name to Update: \033[0m");
        fflush(stdout);
        scanf("%s", new_name);
        update_book(book_name, new_name);
        break;

    case 6:
        view_books();
        break;

    case 7:
        view_reader_count();
        break;

    case 8:
        if (writer_in_progress)
        {
            printf("\n\033[1;33m⚠️ [SYSTEM]\033[0m Ending writer's turn...\n\n");
            writer_in_progress = 0;
            remove_writer();
        }
        else
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m No writer is active at the moment.\n");
        }
        break;

    case 9:
        if (writer_in_progress)
        {
            printf("\n\033[1;34m📚 Enter Book ID to borrow: \033[0m");
            fflush(stdout);
            scanf("%d", &book_id);
            borrow_book(book_id);
        }
        else
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m Only a writer can borrow books. Please activate a writer.\n");
        }
        break;

    case 10:
        if (writer_in_progress)
        {
            printf("\n\033[1;34m📚 Enter Book ID to return: \033[0m");
            fflush(stdout);
            scanf("%d", &book_id);
            return_book(book_id);
        }
        else
        {
            printf("\n\033[1;31m❌ [ERROR]\033[0m Only a writer can return books. Please activate a writer.\n");
        }
        break;

    case 0:
        printf("\n\033[1;33m⚠️ [SYSTEM]\033[0m Exiting the program.\n\n");
        break;

    default:
        printf("\n\033[1;31m❌ [ERROR]\033[0m Invalid choice. Please try again.\n");
    }
}
