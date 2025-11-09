#include "main.h"

int create_database(hash_t *hash, Slist *head)
{
    // Check if the file list is empty
    if(head == NULL)    
    {
        printf(YELLOW "Warning: No files to open\n" RESET);
        return FAILURE;
    }

    char buffer[100];
    Slist *temp = head;     // pointer to traverse file linked list

    // Traverse through each file node
    while(temp != NULL)
    {
        FILE *fptr = fopen(temp -> str, "r");   // Open file in read mode
        if(fptr == NULL)
        {
            printf(RED "Error: Unable to open file: %s\n" RESET, temp -> str);
            temp = temp -> f_link;      // Move to next file
            continue;
        }

        // Read each word from the file
        while(fscanf(fptr, "%s", buffer) == 1)
        {
            int index = tolower(buffer[0]) - 'a';   // find hash index based on first character

            // Handle non-alphabetic starting characters
            if(index > 25)
            {
                if(isdigit(buffer[0]))
                    index = 26;     // index for digits
                else
                    index = 27;     // index for special characters
            }

            // no word exits yet at the hash index
            if(hash[index].link == NULL)
            {
                main_t *m_new = malloc(sizeof(main_t));     // Create main node
                if(m_new == NULL)
                {
                    printf(RED "Memory allocation is failed for m_new\n" RESET);
                    fclose(fptr);
                    return FAILURE;
                }

                sub_t *s_new = malloc(sizeof(sub_t));   // Create sub node
                if(s_new == NULL)
                {
                    printf(RED "Memory allocation is failed for s_new\n" RESET);
                    fclose(fptr);
                    free(m_new);
                    return FAILURE;
                }

                // Intialize main node
                strcpy(m_new -> word, buffer);
                m_new -> m_link = NULL;
                m_new -> file_count = 1;
                m_new -> s_link = s_new;

                // Initialize sub node
                strcpy(s_new -> file_name, temp -> str);
                s_new -> word_count = 1;
                s_new -> sub_link = NULL;

                // link new main node to hash index
                hash[index].link = m_new;
            }
            else
            {
                main_t *t1 = hash[index].link; // Traverse main node list
                main_t *p1 = NULL;
                // Search for word in existing main node
                while(t1 != NULL)
                {
                    if(strcmp(t1 -> word, buffer) == 0)
                    {
                        sub_t *t2 = t1 -> s_link;   // Traverse sub nodes
                        sub_t *p2 = NULL;

                        // Check if file already exists for this word
                        while(t2 != NULL)
                        {
                            if(strcmp(t2 -> file_name, temp -> str) == 0)
                            {
                                (t2 -> word_count)++;   // Increment count if word repeats
                                break;
                            }
                            else
                            {
                                p2 = t2;
                                t2 = t2 -> sub_link;
                            }
                        }

                        // If file not found, create new sub node
                        if(t2 == NULL)
                        {
                            sub_t *s_new = malloc(sizeof(sub_t));
                            if(s_new == NULL)
                            {
                                printf(RED "Memory allocation is failed for s_new\n" RESET);
                                fclose(fptr);
                                return FAILURE;
                            }
                            strcpy(s_new -> file_name, temp -> str);
                            s_new -> word_count = 1;
                            s_new -> sub_link = NULL;

                            // Link new sub node
                            if(p2 != NULL)
                                p2 -> sub_link = s_new;
                            else
                                t1 -> s_link = s_new;

                            (t1 -> file_count)++;   // Increment file count for this word
                            break;
                        }
                    }
                    else
                    {
                        p1 = t1;        // Move to next main node
                        t1  = t1 -> m_link;
                    }
                }

                // If word not found in main node list, create new one
                if(t1 == NULL)
                {
                    main_t *m_new = malloc(sizeof(main_t));
                    if(m_new == NULL)
                    {
                        printf(RED "Memory allocation is failed for m_new\n" RESET);
                        fclose(fptr);
                        return FAILURE;
                    }

                    sub_t *s_new = malloc(sizeof(sub_t));
                    if(s_new == NULL)
                    {
                        printf(RED "Memory allocation is failed for s_new\n" RESET);
                        fclose(fptr);
                        free(m_new);
                        return FAILURE;
                    }

                    // Initialize new main node
                    strcpy(m_new -> word, buffer);
                    m_new -> m_link = NULL;
                    m_new -> file_count = 1;
                    m_new -> s_link = s_new;

                    // Initialize sub node for new word
                    strcpy(s_new -> file_name, temp -> str);
                    s_new -> word_count = 1;
                    s_new -> sub_link = NULL;

                    // Link new main node at the end
                    p1 -> m_link = m_new;
                }
            }
        }

        fclose(fptr);       // Close current file
        temp = temp -> f_link;      // Move to next file
    }

    printf(GREEN "✅ Database created successfully\n" RESET);
    return SUCCESS;     // Indicate success
}