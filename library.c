#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "library.h"
#include "sync.h"

#define MAX_BOOKS 100

// Structure to represent a book 📚
typedef struct
{
    int id;
    char name[50];
    int total_copies;
    int available_copies;
    int is_available;
} Book;

Book books[MAX_BOOKS];
int book_count = 0;

pthread_mutex_t books_mutex = PTHREAD_MUTEX_INITIALIZER;

void updateFile()
{
    FILE *file = fopen("books.txt", "w");
    if (!file)
    {
        printf("\033[1;93mError: Could not open books.txt for writing!\033[0m\n");
        return;
    }

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].is_available)
        {
            fprintf(file, "%d,%s,%d,%d\n", books[i].id, books[i].name, books[i].total_copies, books[i].available_copies);
        }
    }

    fclose(file);
}

// Load books from books.txt at startup 🚀
void loadBooksFromFile()
{
    FILE *file = fopen("books.txt", "r");
    if (!file)
    {
        printf("\033[1;93mbooks.txt not found. Starting with empty library.\033[0m\n");
        return;
    }

    book_count = 0;
    while (fscanf(file, "%d,%49[^,],%d,%d\n", &books[book_count].id, books[book_count].name, &books[book_count].total_copies, &books[book_count].available_copies) == 4)
    {
        books[book_count].is_available = 1;
        book_count++;
    }

    fclose(file);
}

int IssueBook()
{

    printf("\n\033[1;94m📖 Available Books for Reading:\033[0m\n");
    printf("\033[1;92m-------------------------------------------------\033[0m\n"); // Reduced dash length
    for (int i = 0; i < book_count; i++)
    {
        if (books[i].is_available && books[i].available_copies > 0)
        {
            printf("\033[1;96mID:\033[0m \033[1;93m%-3d\033[0m \033[1;96m| Name:\033[0m \033[1;93m%-20s\033[0m \033[1;96m| Available Copies:\033[0m \033[1;93m%-2d\033[0m\n",
                   books[i].id, books[i].name, books[i].available_copies);
        }
    }
    printf("\033[1;92m-------------------------------------------------\033[0m\n"); // Reduced dash length

    int chosen_id;

    int found = 0;
    while (!found)
    {
        printf("\nEnter Book ID to read: ");
        scanf("%d", &chosen_id);

        for (int i = 0; i < book_count; i++)
        {
            if (books[i].is_available && books[i].id == chosen_id)
            {
                found = 1;
                if (books[i].available_copies < 1)
                {
                    printf("\033[1;91mNo available copies for \"%s\". Choose another book.\033[0m\n", books[i].name);
                    break;
                }
            }
        }
        if (!found)
        {
            printf("\033[1;91mInvalid Book ID selected. Please Try Again.\033[0m\n");
        }
    }

    return chosen_id;
}

// Initialize library 📖
void initialize_library()
{
    loadBooksFromFile();
    initialize_sync();
}

void add_reader(void *arg)
{

    ReaderArgs *reader_args = (ReaderArgs *)arg;
    int reader_id = reader_args->reader_id;
    int chosen_id = reader_args->chosen_book_id;

    reader_enter();

    pthread_mutex_lock(&books_mutex);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].is_available && books[i].id == chosen_id)
        {

                books[i].available_copies--;
                sleep(1);
                printf("\n\033[1;96mReader %d has started reading \"%s\"...\033[0m\n", reader_id, books[i].name);
                updateFile();
                pthread_mutex_unlock(&books_mutex);
                
                sleep(15);
                
                pthread_mutex_lock(&books_mutex);
                books[i].available_copies++;
                updateFile();
                printf("\n\033[1;93m[SYSTEM] Reader %d finished reading \"%s\".\033[0m\n\n> ", reader_id, books[i].name);
                fflush(stdout);
                break;
            }
        }

    pthread_mutex_unlock(&books_mutex);

    reader_exit();
}

void add_writer(int writer_id)
{
    printf("\n\033[1;35m✅ Writer %d is Created.\033[0m\n", writer_id);
    usleep(100000);
    printf("\n\n\033[1;96mChecking if any reader exist.. \033[0m\n");
    usleep(100000);
    if (reader_count > 0)
    {
        printf("\n\n\033[1;96mWaiting For Readers to End.. \033[0m\n\n");        
    }
    else
        printf("\n\n\033[1;96mNo reader Currently exist.\033[0m\n");

    
    writer_enter();
    printf("\n\033[1;35m✅ Writer %d is now active.\033[0m\n", writer_id);
}

void remove_writer()
{
    writer_exit();
    printf("\033[1;35m✅ Writer has finished updating records and exited.\033[0m\n");
}

void add_book(const char *book_name)
{
    pthread_mutex_lock(&books_mutex);

    if (book_count < MAX_BOOKS)
    {
        books[book_count].id = book_count + 1;
        strcpy(books[book_count].name, book_name);
        books[book_count].total_copies = 5;
        books[book_count].available_copies = 5;
        books[book_count].is_available = 1;
        book_count++;
        printf("\n\033[1;92m✅ Book \"%s\" added to the library with 5 copies.\033[0m\n", book_name);
        updateFile();
    }
    else
    {
        printf("\n\033[1;91mLibrary is full. Cannot add more books.\033[0m\n");
    }

    pthread_mutex_unlock(&books_mutex);
}

void remove_book(const char *book_name)
{
    pthread_mutex_lock(&books_mutex);

    for (int i = 0; i < book_count; i++)
    {
        if (strcmp(books[i].name, book_name) == 0 && books[i].is_available == 1)
        {
            books[i].is_available = 0;
            printf("\n\033[1;91m✅ Book \"%s\" has been removed.\033[0m\n", book_name);
            updateFile();
            pthread_mutex_unlock(&books_mutex);
            return;
        }
    }

    printf("\033[1;91mBook \"%s\" not found.\033[0m\n", book_name);

    pthread_mutex_unlock(&books_mutex);
}

void update_book(const char *old_book_name, const char *new_book_name)
{
    pthread_mutex_lock(&books_mutex);

    for (int i = 0; i < book_count; i++)
    {
        if (strcmp(books[i].name, old_book_name) == 0 && books[i].is_available == 1)
        {
            strcpy(books[i].name, new_book_name);
            printf("\n\033[1;93m✅ Book \"%s\" updated to \"%s\".\033[0m\n", old_book_name, new_book_name);
            updateFile();
            pthread_mutex_unlock(&books_mutex);
            return;
        }
    }

    printf("\033[1;91mBook \"%s\" not found.\033[0m\n", old_book_name);

    pthread_mutex_unlock(&books_mutex);
}

void view_books()
{
    pthread_mutex_lock(&books_mutex);

    if (book_count == 0)
    {
        printf("\n\033[1;91mNo books available. 📚\033[0m\n");
    }
    else
    {
        printf("\n\033[1;94m📖 Books in Library:\033[0m\n");
        printf("\033[1;92m-------------------------------------------------\033[0m\n"); // Reduced dash length
        for (int i = 0; i < book_count; i++)
        {
            if (books[i].is_available)
            {
                printf("\033[1;96mID:\033[0m \033[1;93m%-3d\033[0m \033[1;96m| Name:\033[0m \033[1;93m%-20s\033[0m \033[1;96m| Total:\033[0m \033[1;93m%-2d\033[0m \033[1;96m| Available:\033[0m \033[1;93m%-2d\033[0m\n",
                       books[i].id, books[i].name, books[i].total_copies, books[i].available_copies);
            }
        }
        printf("\033[1;92m-------------------------------------------------\033[0m\n"); // Reduced dash length
    }

    pthread_mutex_unlock(&books_mutex);
}

void view_reader_count()
{
    int current_readers = get_reader_count();
    printf("\n\033[1;96mCurrently, %d reader(s) are reading.\033[0m\n", current_readers);
}

// Borrow a book (only by writer) 📥
void borrow_book(int book_id)
{
    pthread_mutex_lock(&books_mutex);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].id == book_id && books[i].is_available)
        {
            if (books[i].available_copies > 0)
            {
                books[i].available_copies--;
                printf("\n\033[1;92m✅ Book \"%s\" borrowed successfully. Remaining copies: %d\033[0m\n", books[i].name, books[i].available_copies);
                updateFile();
            }
            else
            {
                printf("\n\033[1;91mNo copies available for \"%s\".\033[0m\n", books[i].name);
            }
            pthread_mutex_unlock(&books_mutex);
            return;
        }
    }

    printf("\n\033[1;91mBook ID %d not found.\033[0m\n", book_id);

    pthread_mutex_unlock(&books_mutex);
}

// Return a book (only by writer) 📤
void return_book(int book_id)
{
    pthread_mutex_lock(&books_mutex);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].id == book_id && books[i].is_available)
        {
            if (books[i].available_copies < books[i].total_copies)
            {
                books[i].available_copies++;
                printf("\n\033[1;92mBook \"%s\" returned successfully. Available copies: %d\033[0m\n", books[i].name, books[i].available_copies);
                updateFile();
            }
            else
            {
                printf("\n\033[1;91mAll copies of \"%s\" are already in the library.\033[0m\n", books[i].name);
            }
            pthread_mutex_unlock(&books_mutex);
            return;
        }
    }

    printf("\n\033[1;91mBook ID %d not found.\033[0m\n", book_id);

    pthread_mutex_unlock(&books_mutex);
}
