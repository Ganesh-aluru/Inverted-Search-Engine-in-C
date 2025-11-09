#include "main.h"

int main(int argc, char *argv[])
{
    // If no filenames are entered it will terminate the program here only
    if(argc <= 1)
    {
        printf(RED "No input files given\n" RESET);
        printf(YELLOW "Usage: ./a.out file1.txt file2.txt ...\n" RESET);
        return FAILURE;
    }
    
    // Hash table for the database
    hash_t hash_table[28];

    //Intialising the hash table indexes and link parts
    for(int i = 0; i < 28; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }

    // Pointer for the files linked list
    Slist *head = NULL;

    // To validate all the files
    for(int i = 1; argv[i] != NULL; i++)
    {
        if(validate_files(argv[i], head) == 0)
        {
            // printf("Skipping invalid file %s\n", argv[i]);
            continue;
        }

        // To insert the filename to the file linked list
        if(insert_filename(&head, argv[i]) == FAILURE)
        {
            continue;
        }
    }

    int is_created = 0;
    int is_updated = 0;
    int option; // To enter the option
    do
    {
        printf("\n");
        printf("================= MENU =================\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Save Database\n" );
        printf("5. Update Database\n" );
        printf("6. Exit\n");
        printf("========================================\n");
        printf("Choose an option: ");

        scanf("%d", &option);

        switch(option)
        {
            case 1:  // To create the database of the provided files
            if(is_created)
            {
                printf(RED "❌ Database already created!\n" RESET);
                break;
            }
            if(create_database(hash_table, head) == FAILURE)    // if hash table already created again creation is not possible
            {
                printf(RED "Creating database failed\n" RESET);
                return FAILURE;
            }
            is_created = 1;
            break;

            case 2:  // To display the hasg=h Table data
            display(hash_table);
            break;

            case 3:  // To Search the given word in the hash_table
            search(hash_table);
            break;

            case 4: // To save the hash table data to the backup file
            save(hash_table);
            break;

            case 5: // To update the hash table with file contents
            if(is_created || is_updated)
            {
                printf(RED "Update is not possible\n" RESET);
                break;
            }
            update(hash_table, &head);     // Function to update the hash table with .txt content
            is_updated = 1;
            break;

            case 6:  // To Exit from the program
            exit(0);
            break;

            default:
            printf(RED "Choose the correct option\n\n" RESET);
        }
    } while (option != 6);      // To run the loop if option is not 6(dont want exit)


    return SUCCESS;
}