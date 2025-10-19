#ifndef FUNCTIONS_H_INCLUDED
#define FUNCTIONS_H_INCLUDED

// Function to create a new file node
FileNode *create_file_node(const char *filename) {
    FileNode *new_node = (FileNode *)malloc(sizeof(FileNode));
    if (new_node) {
        strcpy(new_node->filename, filename);
        new_node->word_count = 1;
        new_node->next = NULL;
    }
    return new_node;
}

// Function to create a new word node
WordNode *create_word_node(const char *word, const char *filename) {
    WordNode *new_node = (WordNode *)malloc(sizeof(WordNode));
    if (new_node) {
        strcpy(new_node->word, word);
        new_node->file_count = 1;
        new_node->file_list = create_file_node(filename);
        new_node->next = NULL;
    }
    return new_node;
}

// Hash function for words
int hash_function(const char *word) {
    if (isalpha(word[0])) {
        return tolower(word[0]) - 'a';
    }
    return HASH_SIZE - 1; // For non-alphabet characters
}

// Initialize database
void init_database(Database *db) {
    for (int i = 0; i < HASH_SIZE; i++) {
        db->hash_table[i] = NULL;
    }
    db->file_list = NULL;
}

// Check if file exists in file list
int file_exists(FileNode *file_list, const char *filename) {
    FileNode *current = file_list;
    while (current) {
        if (strcmp(current->filename, filename) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

// Add file to file list
void add_file_to_list(FileNode **file_list, const char *filename) {
    if (file_exists(*file_list, filename)) {
        return; // File already exists
    }

    FileNode *new_node = create_file_node(filename);
    if (*file_list == NULL) {
        *file_list = new_node;
    } else {
        FileNode *current = *file_list;
        while (current->next) {
            current = current->next;
        }
        current->next = new_node;
    }
}

// Update word count in file
void update_word_count(FileNode *file_list, const char *filename) {
    FileNode *current = file_list;
    while (current) {
        if (strcmp(current->filename, filename) == 0) {
            current->word_count++;
            return;
        }
        current = current->next;
    }
}

// Insert or update word in database
void insert_word(Database *db, const char *word, const char *filename) {
    int index = hash_function(word);
    WordNode *current = db->hash_table[index];
    WordNode *prev = NULL;

    // Search for the word in the hash bucket
    while (current != NULL && strcmp(current->word, word) < 0) {
        prev = current;
        current = current->next;
    }

    // If word found
    if (current != NULL && strcmp(current->word, word) == 0) {
        // Check if file already exists in the word's file list
        if (file_exists(current->file_list, filename)) {
            update_word_count(current->file_list, filename);
        } else {
            FileNode *new_file = create_file_node(filename);
            if (current->file_list == NULL) {
                current->file_list = new_file;
            } else {
                FileNode *file_current = current->file_list;
                while (file_current->next) {
                    file_current = file_current->next;
                }
                file_current->next = new_file;
            }
            current->file_count++;
        }
    } else {
        // Word not found, insert new word node
        WordNode *new_node = create_word_node(word, filename);
        if (prev == NULL) {
            new_node->next = db->hash_table[index];
            db->hash_table[index] = new_node;
        } else {
            new_node->next = current;
            prev->next = new_node;
        }
    }

    // Add file to main file list
    add_file_to_list(&db->file_list, filename);
}

// Process a file and add words to database
void process_file(Database *db, const char *filename);

// Display database
void display_database(Database *db);

// Search for a word in database
void search_word(Database *db, const char *word);

// Save database to file
void save_database(Database *db, const char *filename);

// Load database from file
void load_database(Database *db, const char *filename);

#endif // FUNCTIONS_H_INCLUDED
