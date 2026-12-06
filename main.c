#include <stdio.h>
#include "contact.h"
#include "file.h"


int main() 
{
    int choice;
    AddressBook addressBook;

    addressBook.contactCount = 0;//initilize count is 0
    initialize(&addressBook); 
   // loadContactsFromFile(&addressBook);

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        // printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
            // go to function create contact
                createContact(&addressBook);
                break;
            case 2:
            // go to function search contact
                searchContact(&addressBook);
                break;
            case 3:
            // go to function edit contact
                editContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;
            case 4:
            // go to function delect contact
                deleteContact(&addressBook);
                break;
            case 5:
            // go to function list contact          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
