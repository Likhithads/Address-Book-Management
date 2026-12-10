/*
Name:Likitha D S
ID:26018_330
Project Name:AddressBook
Start date:
End date:
*/
#include <stdio.h>
#include "contact.h"//User defined header

int main() 
{
    //Declaring integer variable
    int choice;
    //Declaring structure variable 
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    //creating menu using do-while loop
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
        //prompting msg to enter choice
        printf("Enter your choice: ");
        //reading choice from user
        scanf("%d", &choice);
        //using switch case to perform functions according to user's choice
        switch (choice) 
        {
            case 1:
                //calling createcontact function
                createContact(&addressBook);
                break;
            case 2:
                printf("Enter Searching method\n");
                printf("1.Search by Name\n");
                printf("2.Search by Phone\n");
                printf("3.Search by Email\n");
                int search;//declaring integer variable
                scanf("%d",&search);//reading search from user
                searchContact(&addressBook,search);//calling one function to search contact
                break;
            case 3:
                //prompting msg to choose the searching method
                printf("Enter Searching method\n");
                printf("1.Search by name\n");
                printf("2.Search by phone\n");
                printf("3.Search by email\n");
                int esearch;
                scanf("%d",&esearch); 
                editContact(&addressBook,esearch);//calling one function to edit contact
                break;
            case 4:
                printf("Enter searching method\n");
                printf("1.Search by name\n");
                printf("1.Search by phone\n");
                printf("1.Search by email\n");
                int dsearch;
                scanf("%d",&dsearch);
                deleteContact(&addressBook,dsearch);//calling function to delete contact
                break;
            case 5:   
                printf("Enter Sorting method\n");
                printf("1.Sort by Name\n");
                printf("2.Sort by Phone\n");
                printf("3.Sort by Email\n");
                int sortCriteria;
                scanf("%d",&sortCriteria);       
                listContacts(&addressBook,sortCriteria);//calling function to listcontact
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);//calling savecontacts to file function
                break;
            default:
                printf("Invalid choice. Please try again.\n");//prompting default msg
        }
    } while (choice != 6);
    
    return 0;
}
