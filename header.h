/*
Name  : Dineshkumar R
Date  : 12/10/2025
Title : Inverted Search
*/
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_FILENAME_LENGTH 50
#define HASH_SIZE 27

// Structure for file node
typedef struct FileNode
{
    char filename[MAX_FILENAME_LENGTH];
    int word_count;
    struct FileNode *next;
} FileNode;

// Structure for word node
typedef struct WordNode
{
    char word[MAX_WORD_LENGTH];
    int file_count;
    FileNode *file_list;
    struct WordNode *next;
} WordNode;

// Structure for main database
typedef struct Database
{
    WordNode *hash_table[HASH_SIZE];
    FileNode *file_list;
} Database;

// Function declarations
FileNode *create_file_node(const char *filename);
WordNode *create_word_node(const char *word, const char *filename);
int hash_function(const char *word);
void init_database(Database *db);
int file_exists(FileNode *file_list, const char *filename);
void add_file_to_list(FileNode **file_list, const char *filename);
void update_word_count(FileNode *file_list, const char *filename);
void insert_word(Database *db, const char *word, const char *filename);
void process_file(Database *db, const char *filename);
void display_database(Database *db);
void display_database_table(Database *db);
void search_word(Database *db, const char *word);
void search_word_box(Database *db, const char *word);
void display_search_results(Database *db, const char *word);
void save_database(Database *db, const char *filename);
void load_database(Database *db, const char *filename);
int has_valid_extension(const char *filename);
int is_valid_database_file(const char *filename);

#endif
