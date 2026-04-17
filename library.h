#ifndef LIBRARY_H
#define LIBRARY_H

// Function prototypes for library operations


typedef struct
{
    int reader_id;
    int chosen_book_id;
} ReaderArgs;


int IssueBook();

void initialize_library();
void add_reader(void* arg);
void add_writer(int writer_id);
void remove_writer();
void add_book(const char *book_name);
void remove_book(const char *book_name);
void update_book(const char *old_book_name, const char *new_book_name);
void view_books();
void view_reader_count();
void borrow_book(int book_id);
void return_book(int book_id);

#endif
