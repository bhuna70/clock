#include<stdio.h>
#include <string.h>
#include<stdlib.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

void listContacts(AddressBook *addressBook)
{
    // Sort contacts by name
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if (strcmp(addressBook->contacts[j].name,addressBook->contacts[j + 1].name) > 0)//compare
            {
                Contact temp;/// create it as temp use
                
                //sort the list in order
                

                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    // Print contacts
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%s, %s, %s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}
//initialize 
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;//declare count as 0
    loadContactsFromFile(addressBook);
    
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
      for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if (strcmp(addressBook->contacts[j].name,addressBook->contacts[j + 1].name) > 0)//compare
            {
                Contact temp;//use for temparary

                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *str)
{
    for(int i=0;str[i]!=0;i++)
    {
        if( !(str[i]>='A'&&str[i]<='Z'||str[i]>='a'&&str[i]<='z'||str[i]==' '||str[i]=='.')) // not valid
        {
            return 0; // invalid
        }
    }

    return 1; //valid
}
int validate_phone(char *str)
{
    int count=0;
    for(int i=0;str[i];i++)
    {
        if(str[i]<'0'||str[i]>'9')
        {
            return 0;//valid
        }
        count++;//increment the count
    }
    if(count==10)
    {
        return 1;//valid
    }
    else
    {
        return 0;//invalid
    }
}
int validate_mail(char *str)
{
    if(!(str[0]>='a' && str[0]<='z'))
    {
        return 0;//valid
    }

    int at = 0;//check for index place 
    int dot = 0;//check for index 

    for(int i=0; str[i] != '\0'; i++)
    {
        if(str[i] == '@')
        {
            at = 1;
        }

        if(str[i] == '.')
        {
            dot = 1;
        }
    }

    if(at == 1 && dot == 1)
    {
        return 1;//invalid
    }

    return 0;//valid

}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */

    char str1[30], str2[20], str3[30];
    int res;

    do
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", str1);

        res = validate_name(str1);
        if(res==0)
        {
            printf("Invalid name:Enter again");
        }
    }while(res == 0); // 0 means invalid
    do{
        printf("Enter the phone : ");
        scanf(" %s",str2);
        res=validate_phone(str2);
        if(res==0)
        {
            printf("Invalid phone:Enter again");
        }

    }while(res==0); //0 means invalid
    do{
        printf("Enter the mail : ");
        scanf(" %s",str3);
        res=validate_mail(str3);
        if(res==0)
        {
            printf("Invalid mail:Enter again");
        }
    }while(res==0); // 0 means invalid


    int ind = addressBook->contactCount;
    strcpy(addressBook->contacts[ind].name, str1);
    strcpy(addressBook->contacts[ind].phone, str2);
    strcpy(addressBook->contacts[ind].email, str3);

    addressBook->contactCount++;//incrementthe contact count


}
//check for the valid name
int search_by_name(AddressBook *addressBook)
{
    char name[50];
    int found=0;

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, name) == 0)//comparing already existed one and given are equal
        {
           printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

           //if equal printing

             return i;// returning index value
        }
    }
    printf("Contact not found\n");


    return -1; // -1 means index can't be in negative
}

//check for valid phone number

int search_by_phone(AddressBook *addressBook)
{
    char phone[20];

    printf("Enter phone: ");
    scanf(" %19s", phone);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, phone) == 0)//comparing phone number if equal print
        {
           printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
  

            return i;// i means returning index value
        }
    }
    printf("Contact not found");

    return -1;//-1 means index value can't be negative
}
//check for valid email id

int search_by_mail(AddressBook *addressBook)
{
    char email[50];

    printf("Enter mail: ");
    scanf("  %49s", email);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

    
           

            return i;//found
        }
    }
    printf("Contact not found");

    return -1;//not found
}
//logic to search contacts
void searchContact(AddressBook *addressBook) 
{

    int choice;
    printf("1.Serach by name\n");
     printf("2.Serach by phone\n");
    printf("3.Serach by email\n");

    printf("Enter choice: ");
     if (scanf("%d", &choice) != 1)
    {
        printf("Invalid choice\n");

        // Clear input buffer
        while (getchar() != '\n');

        return;
    }

    switch(choice)
    {
        case 1:
            search_by_name(addressBook);
            break;
        case 2:
            search_by_phone(addressBook);
            break;
        case 3:
            search_by_mail(addressBook);
            break;
        default:
            printf("Invalid choise");
            


    }

}
// logic for edit contact
void editContact(AddressBook *addressBook)
{
    int choice;
    printf("1.Search by name\n");
    printf("2.Search by phone\n");
    printf("3.Search by email\n");
    printf("Enter you choice:");

   if (scanf("%d", &choice) != 1)
    {
        printf("Invalid choice\n");

        // Clear input buffer
        while (getchar() != '\n');

        return;
    }
    int index;
    switch(choice)
    {
        case 1:
            index=search_by_name(addressBook);
            break;
        case 2:
            index=search_by_phone(addressBook);
            break;
        case 3:
            index=search_by_mail(addressBook);
            break;
        default:
            printf("Invalid choise");
            return;
    }
    if(index==-1)//if index is -1 not found
    {
        printf("Contact not found\n");
        return;
    }
    int field;
    printf("\n1.Edit name\n");
    printf("2.Edit phone\n");
    printf("3.Edit email\n");
    printf("Enter field");

  if (scanf("%d", &field) != 1)
    {
        printf("Invalid choice\n");

        // Clear input buffer
        while (getchar() != '\n');

        return;
    }
    switch(field)
{

    case 1:
        do
        {
            //add the newcontact details

            printf("Enter new name: ");
            scanf(" %[^\n]", addressBook->contacts[index].name);

            if(validate_name(addressBook->contacts[index].name) == 0)
            {
                printf("Invalid name. Enter again\n");
            }
            //replace the name

        }while(validate_name(addressBook->contacts[index].name) == 0);

        break;

    case 2:
    
        do
        {
            printf("Enter new phone: ");
            scanf("%s", addressBook->contacts[index].phone);

            if(validate_phone(addressBook->contacts[index].phone) == 0)
            {
                printf("Invalid phone. Enter again\n");
            }
            //replace the phone number

        }while(validate_phone(addressBook->contacts[index].phone) == 0);

        break;

    case 3:
        do
        {
            printf("Enter new mail: ");
            scanf("%s", addressBook->contacts[index].email);

            if(validate_mail(addressBook->contacts[index].email) == 0)
            {
                printf("Invalid mail. Enter again\n");
            }
            //replace the new email

        }while(validate_mail(addressBook->contacts[index].email) == 0);

        break;

    default:
        printf("Invalid field");
        return;
}
//go to function save contact
 saveContactsToFile(addressBook);

printf("Contact updated successfully\n");
    
}
//logic to delete contacts
void deleteContact(AddressBook *addressBook)
{
    int choice;
    printf("1:Enter name:\n");
    printf("2:Enter phone:\n");
    printf("3:Enter mail:\n");
    printf("Enter choice:");
    int index;
    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid choice\n");

        // Clear input buffer
        while (getchar() != '\n');

        return;
    }

    switch(choice)
    {
        case 1:
            index=search_by_name(addressBook);
            break;
        case 2:
            index=search_by_phone(addressBook);
            break;
        case 3:
            index=search_by_mail(addressBook);
            break;
        default:
            printf("Invalid choise");
            return ;


    }
    if(index==-1)// -1 means index not found
    {
       
        return;
    }
    for(int i=index;i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];//after deleting contacts should be moved  
    }
    addressBook->contactCount--;//size decrease
       printf("Contact deleted successfully\n");
}
   

