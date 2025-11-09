#include "main.h"

void save(hash_t *hash_table)
{
    char file_name[15];     // To store the file name entered by the user
    printf("Enter the filename to save (with .txt extension): ");
    scanf("%s", file_name);

    char *ext = strrchr(file_name, '.');    // To check the '.' is present or not

    if (ext == NULL || strcmp(ext, ".txt") != 0)    // To check the extension is prsent or not
    {
        printf(YELLOW "Error: File '%s' does not have a valid .txt extension.\n" RESET, file_name);
        return;
    }

    int data_found = 0;
    FILE *fptr = fopen(file_name, "w"); // Opening the file in write mode

    for (int i = 0; i < 28; i++)    // Running the loop for 28 times
    {
        if (hash_table[i].link != NULL)     // to check wheather the index contain data or not
        {
            main_t *t1 = hash_table[i].link;   // Pointer to the hash table link part

            while (t1 != NULL)      // Running loop until all the words
            {
                data_found = 1;
                fprintf(fptr, "#%d;%s;%d;", i, t1->word, t1->file_count);   // To print the data to the file

                sub_t *t2 = t1->s_link;     // Pointer to the sun node
                while (t2 != NULL)      // Running loop until the all the filenames and word count printed to the file
                {
                    fprintf(fptr, "%s;%d;", t2->file_name, t2->word_count);
                    t2 = t2->sub_link;   // To traverse to the next subnode
                }

                fprintf(fptr, "#\n");
                t1 = t1->m_link;  // To traverse to the next mainnode 
            }
        }
    }

    if (data_found)
        printf(GREEN "✅ Database saved successfully to '%s'\n" RESET, file_name);
    else
        printf(YELLOW "⚠️  No data found in hash table. '%s' created but empty.\n" RESET, file_name);
    fclose(fptr);   // To close the file
}