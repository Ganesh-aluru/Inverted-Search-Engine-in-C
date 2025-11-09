#include "main.h"

int validate_files(char *file_name, Slist *head)
{
    char *ext = strrchr(file_name, '.');      // To check the dot is present or not

    if (ext == NULL || strcmp(ext, ".txt") != 0)    // To check .txt extension is present or not
    {
        printf(RED "Error: File '%s' does not have a valid .txt extension.\n" RESET, file_name);
        return FAILURE;
    }

    FILE *fptr = fopen(file_name, "r");     // To open the file in read mode
    if(fptr == NULL)        // To terminate the program if it not open
    {
        printf(RED "Error: File '%s' cannot be opened or doesn't exist.\n" RESET, file_name);
        return FAILURE;
    }

    fseek(fptr, 0, SEEK_END);   // To move file pointer to the end of file
    if(ftell(fptr) == 0)    //To terminate the function if the file is empty 
    {
        printf(YELLOW "⚠️  File %s is empty\n", file_name);
        fclose(fptr);
        return FAILURE;
    }
    rewind(fptr);   // Moving the pointer to the starting position

    Slist *temp = head;
        
    while(temp != NULL)     // Running the loop till all the file names present in the file linked list
    {
        if(strcmp(temp -> str, file_name) == 0)     // Terminate the function if the file name already present
        {
            printf(YELLOW "⚠️  File %s is duplicate\n" RESET, file_name);
            fclose(fptr);
            return FAILURE;
        }
        temp = temp -> f_link;      // To traverse through the file linked list
    }
    fclose(fptr);   // To close the file
    return SUCCESS;
}

// To add the filename to the linked list if validated
int insert_filename(Slist **head, char *str)
{
    Slist *new = malloc(sizeof(Slist));     // To create single linked list to store file name
    if(new == NULL)     // To terminate the function if the memory not allocated
    {
        printf(RED "❌ Memory is not allocated\n" RESET);
        return FAILURE;
    }

    strcpy(new -> str, str);
    new -> f_link = NULL;

    if(*head == NULL)   // If the linked list is empty add the filename at first
    {
        *head = new;
        printf(GREEN "✅ File %s is added successfully\n" RESET, str);
        return SUCCESS;
    }

    Slist *temp = *head;
    while(temp -> f_link != NULL)   // If some file names present and to traverse through the list
    {
        temp = temp -> f_link;
    }

    temp -> f_link = new;       // To add filename at last of the list
    printf(GREEN "✅ File %s is added successfully\n" RESET, str);
    return SUCCESS;
}