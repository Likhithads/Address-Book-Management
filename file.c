#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) //definition of savecontactstofile function
{
    FILE *fptr = fopen("contact.csv","w");calling fopen function to open csv file
    if(fptr == NULL)
    {
        perror("");
        return ;
    }

    fprintf(fptr,"%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        
    }
    fclose(fptr);//closing file
}



void loadContactsFromFile(AddressBook *addressBook) //defining loadcontactsfromfile function
{
    FILE *fptr = fopen("contact.csv","r");//calling fopen function to open and read csv file
    if(fptr == NULL)
    {
        perror("");
        return ;
    }

    fscanf(fptr,"%d",&addressBook->contactCount);
    if(addressBook->contactCount<1)
    {
        printf("No Contacts found\n");
        fclose(fptr);
        return ;
    }

    for(int i=0;i<addressBook->contactCount;i++)
    {
        fscanf(fptr,"%49[^,],%19[^,],%49[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

    }
    fclose(fptr);//closing csv file
}
