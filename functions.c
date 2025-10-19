/*
Name  : Dineshkumar R
Date  : 12/10/2025
Title : Inverted Search
*/
#include "header.h"

// Function to create a new file node
FileNode *create_file_node(const char *filename)
{
    FileNode *new_node = (FileNode *)malloc(sizeof(FileNode));
    if (new_node)
    {
        strcpy(new_node->filename, filename);
        new_node->word_count = 1;
        new_node->next = NULL;
    }
    return new_node;
}

// Function to create a new word node
WordNode *create_word_node(const char *word, const char *filename)
{
    WordNode *new_node = (WordNode *)malloc(sizeof(WordNode));
    if (new_node)
    {
        strcpy(new_node->word, word);
        new_node->file_count = 1;
        new_node->file_list = create_file_node(filename);
        new_node->next = NULL;
    }
    return new_node;
}

// Hash function for words
int hash_function(const char *word)
{
    if (isalpha(word[0]))
    {
        return tolower(word[0]) - 'a';
    }
    return HASH_SIZE - 1; // For non-alphabet characters
}

// Initialize database
void init_database(Database *db)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        db->hash_table[i] = NULL;
    }
    db->file_list = NULL;
}

// Check if file exists in file list
int file_exists(FileNode *file_list, const char *filename)
{
    FileNode *current = file_list;
    while (current)
    {
        if (strcmp(current->filename, filename) == 0)
        {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

// Add file to file list
void add_file_to_list(FileNode **file_list, const char *filename)
{
    if (file_exists(*file_list, filename))
    {
        return; // File already exists
    }

    FileNode *new_node = create_file_node(filename);
    if (*file_list == NULL)
    {
        *file_list = new_node;
    }
    else
    {
        FileNode *current = *file_list;
        while (current->next)
        {
            current = current->next;
        }
        current->next = new_node;
    }
}

// Update word count in files+
void update_word_count(FileNode *file_list, const char *filename)
{
    FileNode *current = file_list;
    while (current)
    {
        if (strcmp(current->filename, filename) == 0)
        {
            current->word_count++;
            return;
        }
        current = current->next;
    }
}

// Insert or update word in database
void insert_word(Database *db, const char *word, const char *filename)
{
    int index = hash_function(word);
    WordNode *current = db->hash_table[index];
    WordNode *prev = NULL;

    // Search for the word in the hash bucket
    while (current != NULL && strcmp(current->word, word) < 0)
    {
        prev = current;
        current = current->next;
    }

    // If word found
    if (current != NULL && strcmp(current->word, word) == 0)
    {
        // Check if file already exists in the word's file list+++++++++++++++++++++++++++++++++++++++++

        if (file_exists(current->file_list, filename))
        {
            update_word_count(current->file_list, filename);
        }
    else
    {
            FileNode *new_file = create_file_node(filename);
            if (current->file_list == NULL)
            {
                current->file_list = new_file;
            }
            else
            {
                FileNode *file_current = current->file_list;
                while (file_current->next)
                {
                    file_current = file_current->next;
                }
                file_current->next = new_file;
            }
            current->file_count++;
        }
    }
    else
    {
        // Word not found, insert new word node
        WordNode *new_node = create_word_node(word, filename);
        if (prev == NULL)
        {
            new_node->next = db->hash_table[index];
            db->hash_table[index] = new_node;
        }
        else
        {
            new_node->next = current;
            prev->next = new_node;
        }
    }

    // Add file to main file list
    add_file_to_list(&db->file_list, filename);
}

// Process a file and add words to database
void process_file(Database *db, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {

        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char word[MAX_WORD_LENGTH];
    int char_index = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF)
    {
        if (isalpha(ch))
        {
            word[char_index++] = tolower(ch);
            if (char_index >= MAX_WORD_LENGTH - 1)
            {
                word[char_index] = '\0';
                insert_word(db, word, filename);
                char_index = 0;
            }
        }
        else if (char_index > 0)
        {
            word[char_index] = '\0';
            insert_word(db, word, filename);
            char_index = 0;
        }
    }

    // Process last word if any
    if (char_index > 0)
    {
        word[char_index] = '\0';
        insert_word(db, word, filename);
    }

    fclose(file);
    printf("Successful: Creation of DATABASE for file: %s\n", filename);
}


// Save database to file
void save_database(Database *db, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        printf("Error: Could not create file %s\n", filename);
        return;
    }

    for (int i = 0; i < HASH_SIZE; i++)
    {
        WordNode *current = db->hash_table[i];
        if (current != NULL)
        {
            fprintf(file, "#:%d\n", i);

            while (current != NULL)
            {
                fprintf(file, "%s:%d:", current->word, current->file_count);

                FileNode *file_current = current->file_list;
                while (file_current != NULL)
                {
                    fprintf(file, "%s:%d:", file_current->filename, file_current->word_count);
                    file_current = file_current->next;
                }
                fprintf(file, "#\n");

                current = current->next;
            }
        }
    }

    fclose(file);
    printf("Database is saved to %s\n", filename);
}

// Load database from file
void load_database(Database *db, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Note: No existing database found. Starting fresh.\n");
        return;
    }

    char line[1024];
    int current_index = -1;

    while (fgets(line, sizeof(line), file))
    {
        if (line[0] == '#')
        {
            // Parse index line
            sscanf(line, "#:%d", &current_index);
        }
        else
        {
            // Parse word line
            char *token = strtok(line, ":");
            char word[MAX_WORD_LENGTH];
            strcpy(word, token);

            token = strtok(NULL, ":");
            int file_count = atoi(token);

            WordNode *word_node = NULL;

            for (int i = 0; i < file_count; i++)
            {
                token = strtok(NULL, ":");
                char filename[MAX_FILENAME_LENGTH];
                strcpy(filename, token);

                token = strtok(NULL, ":");
                int count = atoi(token);

                if (word_node == NULL)
                {
                    // First file for this word, create word node
                    word_node = create_word_node(word, filename);
                    word_node->file_list->word_count = count;

                    // Insert into hash table
                    if (current_index >= 0 && current_index < HASH_SIZE)
                    {
                        if (db->hash_table[current_index] == NULL)
                        {
                            db->hash_table[current_index] = word_node;
                        }
                        else
                        {
                            WordNode *curr = db->hash_table[current_index];
                            WordNode *prev = NULL;

                            while (curr != NULL && strcmp(curr->word, word) < 0)
                            {
                                prev = curr;
                                curr = curr->next;
                            }

                            if (prev == NULL)
                            {
                                word_node->next = db->hash_table[current_index];
                                db->hash_table[current_index] = word_node;
                            }
                            else
                            {
                                word_node->next = curr;
                                prev->next = word_node;
                            }
                        }
                    }
                }
                else
                {
                    // Additional files for this word
                    FileNode *new_file = create_file_node(filename);
                    new_file->word_count = count;

                    FileNode *file_curr = word_node->file_list;
                    while (file_curr->next != NULL)
                    {
                        file_curr = file_curr->next;
                    }
                    file_curr->next = new_file;
                    word_node->file_count++;
                }

                // Add file to main file list
                add_file_to_list(&db->file_list, filename);
            }
        }
    }

    fclose(file);
    printf("Database loaded from %s\n", filename);
}
