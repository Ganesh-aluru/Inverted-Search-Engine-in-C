#include "main.h"

void display(hash_t *hash_table)
{
    int flag = 0;
    for (int i = 0; i < 28; i++)    // Running till all the indeces
    {
        if (hash_table[i].link != NULL)  // To print if the word present in the index
        {
            main_t *t1 = hash_table[i].link;    // Pointer to traverse through the all words
            int first_word = 1;     

            while (t1 != NULL)      // Running till the all the words printed
            {
                if (first_word)     // If the word is first word it print index
                {
                    printf(GREEN "[%02d]" RESET "\t" CYAN "[%s]" RESET "\t" YELLOW "%d.file(s)" RESET " : FILE : ", i, t1->word, t1->file_count);
                    first_word = 0;
                }
                else        // If the index has more than one word it prints only filename and word count
                {
                    printf("\t" CYAN "[%s]" RESET "\t" 
                           YELLOW "%d.file(s)" RESET " : FILE : ",
                           t1->word, t1->file_count);
                }

                sub_t *t2 = t1->s_link;     // Pointer to traverse through the sub nodes
                while (t2 != NULL)      // Running until all the sub nodes present
                {
                    printf(BLUE "%s" RESET " : " GREEN "%dtime(s)" RESET, 
                           t2->file_name, t2->word_count);
                    t2 = t2->sub_link;  // To traverse to next subnode
                    if (t2 != NULL)
                        printf("\t : ");
                }

                printf("\n");
                t1 = t1->m_link;    // To traverse to next main node(next word)
                flag = 1;
            }
            printf("\n");
        }
    }

    if(flag == 0)   // If the database is empty
    {
        printf(YELLOW "\nDatabase is empty\n" RESET);
    }
    else
    {
        printf(GREEN "\n✔ Display completed successfully.\n" RESET);
    }
}
