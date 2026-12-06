#include <stdio.h>
#include "file.h"



void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("file.csv", "w");//for creating the file

    if (fptr == NULL)
    {
        printf("fopen failed\n");//if not open terminate
        return;
    }

    fprintf(fptr, "#%d\n", addressBook->contactCount);//returns count

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);//printing the contacts in file
    }

    fclose(fptr);//close the file
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("file.csv", "r");

    if (fptr == NULL)
    {
        addressBook->contactCount = 0;
        return;
    }

    // Read contact count
    if (fscanf(fptr, "#%d\n", &addressBook->contactCount) != 1)
    {
        printf("Invalid file format.\n");
        addressBook->contactCount = 0;
        fclose(fptr);
        return;
    }

    int i = 0;

    // Read contacts directly into structure
    while (i < addressBook->contactCount)
    {
        if (fscanf(fptr, "%49[^,],%19[^,],%49[^\n]\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email) == 3)
        {
            i++;
        }
        else
        {
            break;
        }
    }

    // Actual number of contacts loaded
    addressBook->contactCount = i;

    fclose(fptr);//close the file

    printf("%d contacts loaded successfully.\n", i);
}