#include "main.h"

void search(hash_t *hash_table)
{
    char buffer[50];    // To store the word entered by the user
    printf("\nEnter the word to search: ");
    scanf("%s", buffer);  // Taking input
    
    int index = tolower(buffer[0]) % 97;   // To find the index of the word to search
    if(index > 25)  
    {
        if(isdigit(buffer[0]))      // If the word sratting with digits or special characters
            index = 26;     // if digit index is 26
        else        
            index = 27;     // if if any other special characters index is 27
    }

    if(hash_table[index].link == NULL)      // if hash table index dont has data
    {
        printf(YELLOW "%s not found \n" RESET, buffer);
        return;
    }

    main_t *t1 = hash_table[index].link;    // poniter to the main node
    while(t1 != NULL)   // Running loop until all the main nodes
    {
        if(strcmp(t1 -> word, buffer) == 0)   // check if the word is matched or not
        {
            printf(GREEN "Entered Word %s present in %d file(s)\n" RESET, buffer, t1 -> file_count);
            sub_t *t2 = t1 -> s_link;   // Pointer to the sub node 
            while(t2 != NULL)       // Running until all the sub nodes
            {
                printf(GREEN "In file: %s  %d time(s)\n" RESET, t2 -> file_name, t2 -> word_count);
                t2 = t2 -> sub_link;
            }
            return;     // To stop if the word found
        }
        else
        {
            t1 = t1 -> m_link;      // if the word not found move to the next main node(next word)
        }
    }

    printf(YELLOW "Entered Word not found\n" RESET);     // If the word not found 
}