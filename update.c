#include "main.h"

// Function to remove a file from the linked list if it already exists
void remove_file_from_list(Slist **head, const char *filename)
{
    Slist *temp = *head, *prev = NULL;   // Initialize pointers for traversal

    // Traverse through the linked list
    while (temp)
    {
        // Check if current node’s file name matches the given filename
        if (strcmp(temp -> str, filename) == 0)
        {
            // If the node to delete is not the first node
            if (prev)
                prev -> f_link = temp -> f_link; // Bypass the current node
            else
                *head = temp -> f_link;      // If first node, move head to next node

            free(temp);                  // Free the memory of deleted node
            printf(YELLOW "Removed '%s' from file list (duplicate during update)\n" RESET, filename);
            return;                      // Exit after deleting (since filenames are unique)
        }

        prev = temp;                     // Move previous pointer forward
        temp = temp -> f_link;               // Move to the next node
    }
}

// Function to update hash table database from a saved .txt file
void update(hash_t *hash_table, Slist **head)
{
    char buffer[50];
    printf(CYAN "Enter the file name to be updated: " RESET);
    scanf("%s", buffer);

    // Check if file has a valid ".txt" extension
    char *ext = strrchr(buffer, '.');    // To check the '.' is present or not

    if (ext == NULL || strcmp(ext, ".txt") != 0)    // To check the extension is prsent or not
    {
        printf(RED "Error: File '%s' does not have a valid .txt extension.\n" RESET, buffer);
        return;
    }

    // Try to open the update file
    FILE *fptr = fopen(buffer, "r");
    if(fptr == NULL)
    {
        printf(RED "ERROR: file '%s' could not be opened\n" RESET, buffer);
        return;
    }

    // Validate file format (must start and end with '#')
    int ch = fgetc(fptr);
    if(ch != '#')
    {
        printf(RED "Error: Given file %s is not a valid file\n" RESET, buffer);
        fclose(fptr);
        return;
    }
    fseek(fptr, -2, SEEK_END);  // Move to second last character
    ch = fgetc(fptr);
    if(ch != '#')
    {
        printf(RED "Error: Given file %s is not a valid file\n" RESET, buffer);
        fclose(fptr);
        return;
    }
    rewind(fptr);   // Move file pointer back to start

    int index;
    // Read data for each hash index section in file
    while(fscanf(fptr, "#%d;", &index) != EOF)
    {
        // Allocate memory for a new main node
        main_t *m_new = malloc(sizeof(main_t));
        if(m_new == NULL)
        {
            printf(RED "Memory is not alloacted for main node while updating\n" RESET);
            fclose(fptr);
            return;
        }

        // Read word and file count for this main node
        fscanf(fptr, "%[^;];%d;", m_new -> word, &m_new -> file_count);

        // Link new main node to existing hash table index
        m_new -> m_link = hash_table[index].link;
        m_new -> s_link = NULL;
        int count = 0;

        // For each sub-node (file details), read and create sub nodes
        while(count < m_new -> file_count)
        {
            sub_t *s_new = malloc(sizeof(sub_t));
            if(s_new == NULL)
            {
                printf(RED "Memory is not allocated for sub node while updating\n" RESET);
                fclose(fptr);
                return;
            }

            // Read file name and word count from file
            fscanf(fptr, "%[^;];%d;", s_new -> file_name, &s_new -> word_count);
            // Remove file from linked list if already exists (avoid duplication
            remove_file_from_list(head, s_new->file_name);
            // Insert sub node at the beginning of sub-list
            s_new -> sub_link = m_new -> s_link;
            m_new -> s_link = s_new;

            count++;       // Increment sub node counter
        }

        fseek(fptr, 2, SEEK_CUR);   // Skip extra "#\n" or seperator in file

        // Insert the constructed main node into hash table at correct index
        hash_table[index].link = m_new;
    }

    fclose(fptr);   // Close the update file
    printf(GREEN "✔ Database Updated successfully from '%s'\n" RESET, buffer);
}