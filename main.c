/*
Name  : Dineshkumar R
Date  : 12/10/2025
Title : Inverted Search
*/
#include "header.h"

// Function to check if file has valid extension
int has_valid_extension(const char *filename)
{
    const char *dot = strrchr(filename, '.');
    if (!dot || dot == filename)
    {
        return 0; // No extension
    }
    return 1; // Has extension
}

// Function to validate database file format
int is_valid_database_file(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Error: Cannot open file '%s'\n", filename);
        return 0; // Cannot open file
    }

    char first_line[100];
    char last_line[100] = "";
    char ch;
    int line_count = 0;

    // Check first line starts with #
    if (fgets(first_line, sizeof(first_line), file))
    {
        if (first_line[0] != '#') {
            fclose(file);
            printf("First character is '%c', expected '#'\n", first_line[0]);
            return 0; // First line doesn't start with #
        }
    } else {
        fclose(file);
        printf("File is empty\n");
        return 0; // Empty file
    }

    // Read to the last line
    rewind(file);
    while (fgets(last_line, sizeof(last_line), file))
    {
        line_count++;
    }

    fclose(file);

    // Remove newline character from last line
    last_line[strcspn(last_line, "\n")] = 0;
    last_line[strcspn(last_line, "\r")] = 0; // Handle Windows line endings

    // Check if last character of last line is #
    int last_line_len = strlen(last_line);
    if (last_line_len > 0 && last_line[last_line_len - 1] == '#')
    {
        return 1; // Valid format
    }
    else
    {
        printf("Last character is '%c', expected '#'\n", last_line_len > 0 ? last_line[last_line_len - 1] : ' ');
        return 0;
    }
}

// Function to display database in table format
void display_database_table(Database *db)
{
    if (db->file_list == NULL)
    {
        printf("Database is empty.\n");
        return;
    }

    printf("\n+---------+--------------+------------+--------------------------------------------------------------+\n");
    printf("| Index   | Word         | File Count | Files (Filename: Count)                                      |\n");
    printf("+---------+--------------+------------+--------------------------------------------------------------+\n");

    for (int i = 0; i < HASH_SIZE; i++)
    {
        WordNode *current = db->hash_table[i];
        while (current != NULL)
        {
            // Prepare files string
            char files_info[200] = "";
            FileNode *file_current = current->file_list;
            while (file_current != NULL)
            {
                char temp[50];
                sprintf(temp, "%s: %d", file_current->filename, file_current->word_count);
                if (strlen(files_info) > 0)
                {
                    strcat(files_info, ", ");
                }
                strcat(files_info, temp);
                file_current = file_current->next;
            }

            printf("| %-7d | %-12s | %-10d | %-60s |\n",
                   i, current->word, current->file_count, files_info);

            current = current->next;
        }
    }
    printf("+---------+--------------+------------+--------------------------------------------------------------+\n");
}

// Function to display search results in same format as display database
void display_search_results(Database *db, const char *word)
{
    int index = hash_function(word);
    WordNode *current = db->hash_table[index];

    while (current != NULL && strcmp(current->word, word) != 0)
    {
        current = current->next;
    }

    printf("\n+------------------------------------------------------------------------------+\n");
    printf("|                             SEARCH RESULTS                                    |\n");
    printf("+---------+--------------+------------+--------------------------------------------------------------+\n");
    printf("| Index   | Word         | File Count | Files (Filename: Count)                                      |\n");
    printf("+---------+--------------+------------+--------------------------------------------------------------+\n");

    if (current == NULL) {
        printf("| %-7s | %-12s | %-10s | %-60s |\n",
               "N/A", word, "0", "No files found");
    }
    else
    {
        // Prepare files string
        char files_info[200] = "";
        FileNode *file_current = current->file_list;
        while (file_current != NULL)
        {
            char temp[50];
            sprintf(temp, "%s: %d", file_current->filename, file_current->word_count);
            if (strlen(files_info) > 0)
            {
                strcat(files_info, ", ");
            }
            strcat(files_info, temp);
            file_current = file_current->next;
        }

        printf("| %-7d | %-12s | %-10d | %-60s |\n",
               index, current->word, current->file_count, files_info);
    }
    printf("+---------+--------------+------------+--------------------------------------------------------------+\n");
}

// Function to search word and display in database format
void search_word_box(Database *db, const char *word)
{
    display_search_results(db, word);
}

int main(int argc, char *argv[])
{
    Database db;
    init_database(&db);

    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char word[MAX_WORD_LENGTH];
    char db_filename[MAX_FILENAME_LENGTH];
    int database_created = 0; // Track if command line database is created

    while (1)
    {
        printf("\n+------------------------------------------------------------+\n");
        printf("|               INVERTED SEARCH SYSTEM MENU                  |\n");
        printf("+------------------------------------------------------------+\n");
        printf("| 1. Create DATABASE (Process command line files)            |\n");
        printf("| 2. Display Database                                        |\n");
        printf("| 3. Update FILES (Add new files)                         |\n");
        printf("| 4. Search                                                  |\n");
        printf("| 5. Save Database                                           |\n");
        printf("| 6. Update DATABASE(Load Saved Database)                                           |\n");
        printf("| 7. Exit                                                    |\n");
        printf("+------------------------------------------------------------+\n");
        printf("Enter your choice: ");

        // Better input handling
        if (scanf("%d", &choice) != 1)
        {
            // Clear input buffer if invalid input
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input! Please enter a number between 1-7.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                if (database_created)
                {
                    printf("Database already created from command line files.\n");
                    printf("Use 'Update DATABASE' to add more files or 'Load Database' to merge with saved database.\n");
                }
                else if (argc > 1)
                {
                    printf("=== Creating database from command line files ===\n");
                    for (int i = 1; i < argc; i++)
                    {
                        // Check file extension
                        if (!has_valid_extension(argv[i]))
                        {
                            printf("Warning: '%s' does not have a valid file extension. Skipping.\n", argv[i]);
                            continue;
                        }

                        // Process the file
                        process_file(&db, argv[i]);
                    }
                    database_created = 1;
                    printf("=== Database creation from command line files complete ===\n");
                }
                else
                {
                    printf("No command line files provided to create database.\n");
                    printf("Usage: %s file1.txt file2.txt ...\n", argv[0]);
                }
                break;
            }

            case 2:
                display_database_table(&db);
                break;

            case 3:
            {
                printf("Enter new file names to add to database (press Enter after each file, empty line to stop):\n");
                getchar(); // Clear input buffer

                int file_count = 0;
                while (1)
                {
                    printf("File %d: ", file_count + 1);
                    if (fgets(filename, sizeof(filename), stdin) == NULL) break;

                    // Remove newline character
                    filename[strcspn(filename, "\n")] = 0;

                    // Stop if empty line
                    if (strlen(filename) == 0)
                    {
                        break;
                    }

                    // Validate file extension
                    if (!has_valid_extension(filename))
                    {
                        printf("Error: '%s' does not have a valid file extension. Please use files with extensions.\n", filename);
                        continue;
                    }

                    // Process the file
                    process_file(&db, filename);
                    file_count++;
                }

                if (file_count > 0)
                {
                    printf("Successfully added %d new files to database.\n", file_count);
                }
                else
                {
                    printf("No files were added.\n");
                }
                break;
            }

            case 4:
                printf("Enter the word you want to search: ");
                scanf("%s", word);
                search_word_box(&db, word);
                break;

            case 5:
            {
                printf("Enter the filename to save database: ");
                scanf("%s", db_filename);

                // Check if user provided .txt extension
                if (!has_valid_extension(db_filename))
                {
                    printf("Error: Database filename must have .txt extension\n");
                    break;
                }

                // Verify it's .txt extension
                const char *dot = strrchr(db_filename, '.');
                if (dot && strcmp(dot, ".txt") != 0)
                {
                    printf("Error: Database must be saved with .txt extension\n");
                    break;
                }

                save_database(&db, db_filename);
                printf("Combined database saved to '%s'\n", db_filename);
                break;
            }

            case 6:
            {
                printf("Enter the database filename to load: ");
                scanf("%s", db_filename);

                // Check if file has .txt extension
                if (!has_valid_extension(db_filename))
                {
                    printf("Error: Database filename must have .txt extension\n");
                    break;
                }

                // Verify it's .txt extension
                const char *dot = strrchr(db_filename, '.');
                if (dot && strcmp(dot, ".txt") != 0)
                {
                    printf("Error: Database file must have .txt extension\n");
                    break;
                }

                if (is_valid_database_file(db_filename))
                {
                    // Load database and merge with existing
                    printf("Loading and merging database '%s' with current database...\n", db_filename);
                    load_database(&db, db_filename);
                    printf("Database '%s' loaded and merged successfully.\n", db_filename);
                }
                else
                {
                    printf("Error: '%s' is not a valid database file format.\n", db_filename);
                }
                break;
            }

            case 7:
                printf("Existing Inverted Search Menu.\n");
                return 0;
                break;

            default:
                printf("Invalid choice! Please enter 1-7.\n");
        }

        if (choice == 7)
        {
            break;
        }
    }

    printf("Existing Inverted Search Menu.\n");
    return 0;
}
