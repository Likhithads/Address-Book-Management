#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
int validate_name(AddressBook *addressBook,char *name)//defining validate name function
{
   for(int j=0;name[j]!='\0';j++)
    {
        //if name has other than these characters it will give invalid input
        if(((name[j]>='A'&&name[j]<='Z')||(name[j]>='a'&&name[j]<='z')||(name[j]==' '))==0)
        {
            printf("Invalid Input\n");
            return 0;
        }
    }

    return 1;
   
}
int validate_phone(AddressBook *addressBook,char *phone)//defining validate phone function
{
   for(int j=0;phone[j]!='\0';j++)
    {
        if(!(phone[j]>='0'&&phone[j]<='9'))//if phone number contains digits
        {
            printf("Invalid Input\n");
            return 0;
        }
    }
    if(strlen(phone)!=10)//finding length and checking if it is not equal to 10
    {
        printf("Invalid Input\n");
        return 0;
    }
    //Checking if number is already present
    for(int j=0;j<addressBook->contactCount;j++)
    {
        if((strcmp(phone,addressBook->contacts[j].phone))==0)
        {
            printf("Phone number is already present\n");
            return 0;
        }
    }
    return 1;
   
}
int validate_email(AddressBook *addressBook,char *email)//definition of validate email function
{
  //checking if @ is present or not
    int count=0;
    int j;
    int pos=0;
    for(j=0;email[j]!='\0';j++)
    {
        if(email[j]=='@')
          {
            count++;
            pos=j;
          }
       
    }
    //checking if more than one @ IS PRESENT
    if(count!=1||pos<8)
    {
        printf("Invalid Input\n");
        return 0;
    }
    //Checking if @ is present at 0th position or at last position
    if(pos==0 || email[pos+1]=='\0')
    {
        {
            printf("Invalid Input\n");
            return 0;
        }
    }
    //checking if . is presnet
    int dot = 0;
    int epos = 0;
     for (int j = pos + 1;email[j] != '\0'; j++)
    {
      if (email[j]== '.')
      {
        dot = 1;
        epos=j;
      }
    }
    if(dot==0)
    {
        printf("Invalid Input\n");
        return 0;
    }
     if(email[epos+1]=='\0')
    {
        printf("Invalid Input\n");
        return 0;
    }
    //checking if email is laready present  
     for(int j=0;j<addressBook->contactCount;j++)
    {
        if((strcmp(email,addressBook->contacts[j].email))==0)
        {
            printf("Email is already present\n");
            return 0;
        }
    }
   
  return 1;
}
int search_name(AddressBook *addressBook)//defining search by name function
{
    char uname[30];//declaring string 
    printf("Enter Name to be searched: ");
    scanf(" %[^\n]",uname);//reading string from user
    //validating the entered name
    for(int i=0;uname[i]!='\0';i++)
    {
      if(!((uname[i]>='A'&&uname[i]<='Z')||(uname[i]>='a'&&uname[i]<='z')||(uname[i]==' ')))
        {
            printf("Invalid Input\n");
            return i;
        }
    }
    //checking if the name is already present
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if((strstr(addressBook->contacts[i].name,uname))!=NULL)
        {
            printf("%s  %s  %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    return -1;
          
}
int search_phone(AddressBook *addressBook)//defining search phone function
{
   
    char uphone[20];//declaring character string
    printf("Enter Phone number to be searched\n");
    scanf(" %[^\n]",uphone);//reading phone number from user
    //Validating phone number
    for(int i=0;uphone[i]!='\0';i++)
    {
       if(!(uphone[i]>='0'&&uphone[i]<='9'))
        {
            printf("Invalid Input\n");
            return -1;
        }
    } 
    if(strlen(uphone)!=10)
    {
      printf("Invalid Input\n");
      return -1;
    }
    //Searching contact by phone number
          
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if((strcmp(addressBook->contacts[i].phone,uphone))==0)
        {
            printf("%s  %s  %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    return -1;
}
int search_email(AddressBook *addressBook)
{

    char uemail[50];//declaring character string
    printf("Enter an email to be searched\n");
    scanf(" %[^\n]",uemail);//reading email from user
    //validating the entered email
    int count=0;
    int pos=0;
    for(int i=0;uemail[i]!='\0';i++)
    {
        if(uemail[i]=='@')
        {
            count++;
            pos=i;
        }
    }
    if(count!=1||pos<8)
    {
        printf("Invalid Input\n");
        return -1;
    }
    if(pos==0 || uemail[pos+1]=='\0')
    {
        printf("Invalid Input\n");
        return -1;
    }
    int dot=0;
    int epos=0;
    for(int i=0;uemail[i]!='\0';i++)
    {
        if(uemail[i]=='.')
        {
            dot=1;
            epos=i;
        }
    }
    if(dot==0)
    {
        printf("Invalid Input\n");
        return -1;
    }
    if(uemail[epos+1]=='\0')
    {
        printf("Invalid Input\n");
        return -1;
    }
    //Searching by email
    
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if((strcmp(addressBook->contacts[i].email,uemail))==0)
        {
            printf("%s  %s  %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
   return -1;
}
void listContacts(AddressBook *addressBook,int sortCriteria)//defining listcontacts function 
{
    
    // Sort contacts based on the chosen criteria
    switch(sortCriteria)
    {
        case 1: 
            //sorting by name
            printf("Sorting by Name\n");
            for(int i=0;i<addressBook->contactCount-1;i++)
            {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                    {
                        Contact temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
            }
            printf("No.\tName\t\tPhone\t\tEmail\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                
                printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
            break;
        case 2:
             //sorting by phone number
             printf("Sorting by phone\n");
             for(int i=0;i<addressBook->contactCount-1;i++)
             {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    //comparing jth phone number and j+1 phone number
                    if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                    {
                        Contact temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
             }
              printf("No.\tName\t\tPhone\t\tEmail\n");
             for(int i=0;i<addressBook->contactCount;i++)
            {
                printf("%d\t%s\t%s\t%s\t",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
            break;
        case 3:
             //sorting by email
             printf("Sorting by email\n");
             for(int i=0;i<addressBook->contactCount-1;i++)
             {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                    {
                        Contact temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
             }
              printf("No.\tName\t\tPhone\t\tEmail\n");
             for(int i=0;i<addressBook->contactCount;i++)
            {
                printf("%d\t%s\t%s\t%s\t",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
            break;
        default:
            printf("Enter between 1 to 3\n");             
    }
}

void initialize(AddressBook *addressBook) //defining initialize function
{
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);//calling loadcontactsfromfile function
}

void saveAndExit(AddressBook *addressBook) //defining saveandexit function
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)//defining createcontact function
{
    //checking if addressbook is full
	if(addressBook->contactCount==100)
    {
        printf("AddressBook is Full\n");
        return ;
    }
    
    char name[20];//declaring string
    printf("Enter Name: ");
    
    scanf(" %[^\n]",name);//read name from user
    if(validate_name(addressBook,name)==0)//checking if validate name 
    {
        printf("Invalid Input\n");
        return;
    }
     //to check if name is already present
    for(int j=0;j<addressBook->contactCount;j++)
    {
       if(strcmp(name,addressBook->contacts[j].name)==0)
        {
           printf("Name is already present\n");
            return;
        }
    }
    //calling strcpy function
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);


   
    char phone[20];//declaring string
    printf("Enter Phone number: ");
    
    scanf(" %[^\n]",phone);//reading phone number 
  
    if(validate_phone(addressBook,phone)==0)
    {
        printf("Invalid Input\n");
        return;
    }
    //Checking if number is already present
    for(int j=0;j<addressBook->contactCount;j++)
    {
        if((strcmp(phone,addressBook->contacts[j].phone))==0)
        {
            printf("Phone number is already present\n");
            return ;
        }
    }
    
    //calling strcpy function
   strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    

    printf("Enter email: ");
    char email[30];//declaring string
    scanf(" %[^\n]",email);//reading email from user
    
    if(validate_email(addressBook,email)==0)
    {
        printf("Invalid Input\n");
        return;
    }
     for(int j=0;j<addressBook->contactCount;j++)
    {
        if((strcmp(email,addressBook->contacts[j].email))==0)
        {
            printf("Email is already present\n");
            return ;
        }
    }

    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;
    
}

void searchContact(AddressBook *addressBook,int search) //defining searchcontact function
{
    
    
    /* Define the logic for search */
    switch(search)
    {
        case 1:
       {
         
         //Searching Contact by Name
        
         if((search_name(addressBook))==-1)
         {
            printf("Contact not found\n");
            return ;
         }
         break;
       }
       case 2:
       {
        //searching contact by phone
          if((search_phone(addressBook))==-1)
          {
            printf("Contact not found\n");
            return ;
          }  
          break;
       }
       case 3:
       {
        //searching contact by email
         if((search_email(addressBook))==-1)
         {
            printf("Contact not found\n");
            return ;
         }
        }

    }

}

void editContact(AddressBook *addressBook,int esearch)//calling editcontact function
{
	/* Define the logic for Editcontact */
    switch(esearch)
    {
        case 1:
        {
            int index=search_name(addressBook);//calling search name function
            if(index==-1)
            {
                printf("Contact not found\n");
                return ;
            }
            //choose editing method
            printf("Choose editing method\n");
            printf("1.Edit by name\n");
            printf("2.Edit by phone\n");
            printf("3.Edit by email\n");
            int choice;
            scanf("%d",&choice);
            switch(choice)
            {
                case 1:
                {    //edit by name
                     char name[30];
                     printf("Enter new name\n");
                     scanf(" %[^\n]", name);
                      if(validate_name(addressBook,name)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                     //to check if name is already present
                     for(int j=0;j<addressBook->contactCount;j++)
                    {
                       if(strcmp(name,addressBook->contacts[j].name)==0)
                     {
                           printf("Name is already present\n");
                           return;
                     }
                    }
                    
                     strcpy(addressBook->contacts[index].name,name);
                      break;
                }
                case 2:
                {
                    //edit by phone
                    char phone[20];
                    printf("Enter new phone number\n");
                    scanf(" %[^\n]",phone);
                    
                    if(validate_phone(addressBook,phone)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                    //Checking if number is already present
                   for(int j=0;j<addressBook->contactCount;j++)
                  {
                      if((strcmp(phone,addressBook->contacts[j].phone))==0)
                     {
                        printf("Phone number is already present\n");
                        return ;
                     }
                  }
                    strcpy(addressBook->contacts[index].phone,phone);
                    break;  
                }
                case 3:
                {
                    //edit by email
                    char email[50];
                    printf("Enter new email\n");
                    scanf(" %[^\n]",email);
                    
                    if(validate_email(addressBook,email)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                      //checking email is already present
                     for(int j=0;j<addressBook->contactCount;j++)
                    {
                        if((strcmp(email,addressBook->contacts[j].email))==0)
                        {
                           printf("Email is already present\n");
                           return ;
                        }
                    }
                    strcpy(addressBook->contacts[index].email,email);
                    break;
                }
                  

            }
           
            break;
            
        }
        case 2:
        {
            int index=search_phone(addressBook);//calling search phone function
            if(index==-1)
            {
                printf("Contact not found\n");
                return ;
            }
            //choosing editing method
            printf("Choose editing method\n");
            printf("1.Edit by name\n");
            printf("2.Edit by phone\n");
            printf("3.Edit by email\n");
            int choice;
            scanf("%d",&choice);
            switch(choice)
            {
                case 1:
                {    //edit by name
                     char name[30];
                     printf("Enter new name\n");
                     scanf(" %[^\n]", name);
                     if(validate_name(addressBook,name)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                     //to check if name is already present
                      for(int j=0;j<addressBook->contactCount;j++)
                       {
                         if(strcmp(name,addressBook->contacts[j].name)==0)
                         {
                           printf("Name is already present\n");
                           return;
                          }
                        }
                     strcpy(addressBook->contacts[index].name,name);
                      break;
                }
                case 2:
                {
                    //edit by phone
                    char phone[20];
                    printf("Enter new phone number\n");
                    scanf(" %[^\n]",phone);
                    if(validate_phone(addressBook,phone)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                    //Checking if number is already present
                    for(int j=0;j<addressBook->contactCount;j++)
                   {
                      if((strcmp(phone,addressBook->contacts[j].phone))==0)
                     {
                       printf("Phone number is already present\n");
                       return ;
                     }
                   }
                    strcpy(addressBook->contacts[index].phone,phone);
                    break;  
                }
                case 3:
                {
                    //edit by email
                    char email[50];
                    printf("Enter new email\n");
                    scanf(" %[^\n]",email);
                    if(validate_email(addressBook,email)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                    for(int j=0;j<addressBook->contactCount;j++)
                   {
                      if((strcmp(email,addressBook->contacts[j].email))==0)
                     {
                        printf("Email is already present\n");
                        return ;
                     }
                   }
                    strcpy(addressBook->contacts[index].email,email);
                    break;
                }
                  

            }
            break;
           
        }
        case 3:
        {
          int index=search_email(addressBook);//calling search email function 
            if(index==-1)
            {
                printf("Contact not found\n");
                return ;
            }
            //choosing editing method
            printf("Choose editing method\n");
            printf("1.Edit by name\n");
            printf("2.Edit by phone\n");
            printf("3.Edit by email\n");
            int choice;
            scanf("%d",&choice);
            switch(choice)
            {
                case 1:
                {
                    //editing by name
                     char name[30];
                     printf("Enter new name\n");
                     scanf(" %[^\n]", name);
                     if(validate_name(addressBook,name)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                     //to check if name is already present
                     for(int j=0;j<addressBook->contactCount;j++)
                     {
                       if(strcmp(name,addressBook->contacts[j].name)==0)
                       {
                          printf("Name is already present\n");
                          return;
                       }
                      }
                     strcpy(addressBook->contacts[index].name,name);
                      break;
                }
                case 2:
                {
                    //editing by phone
                    char phone[20];
                    printf("Enter new phone number\n");
                    scanf(" %[^\n]",phone);
                   if(validate_phone(addressBook,phone)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                    //Checking if number is already present
                    for(int j=0;j<addressBook->contactCount;j++)
                   {
                      if((strcmp(phone,addressBook->contacts[j].phone))==0)
                     {
                         printf("Phone number is already present\n");
                         return ;
                     }
                    }
                    strcpy(addressBook->contacts[index].phone,phone);
                    break;  
                }
                case 3:
                {
                    //edit by email
                    char email[50];
                    printf("Enter new email\n");
                    scanf(" %[^\n]",email);
                    if(validate_email(addressBook,email)==0)
                      {
                        printf("Invalid Input\n");
                        return;
                      }
                     for(int j=0;j<addressBook->contactCount;j++)
                     {
                       if(strcmp(email,addressBook->contacts[j].email)==0)
                       {
                          printf("Name is already present\n");
                          return;
                       }
                      }
                    strcpy(addressBook->contacts[index].email,email);
                    break;
                }
                  

            }
           
        }
    }
    
}

void deleteContact(AddressBook *addressBook,int dsearch)//calling deletecontact function
{
	/* Define the logic for deletecontact */
    switch(dsearch)
    {
        case 1:
        {  
            //deleting by name
            char uname[30];

            printf("Enter a name: ");
            scanf(" %[^\n]", uname);

            // Validating name
            for(int i = 0; uname[i] != '\0'; i++)
            {
                if(!((uname[i] >= 'A' && uname[i] <= 'Z') ||
                     (uname[i] >= 'a' && uname[i] <= 'z') ||
                     uname[i] == ' '))
                {
                    printf("Invalid Input\n");
                    return;
                }
            }

            int count = 0;
            int matchind[100];
             // Find all matching names
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].name, uname) == 0)
                {
                    printf("%d. %s  %s  %s\n",
                           count + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    matchind[count] = i;
                    count++;
                }
            }

            if(count == 0)
             {
                printf("Contact not found\n");
                return;
            }

            int index;

            if(count == 1)
            {
                index = matchind[0];
            }
            else
            {
                int choice;//declaring integer variable
                  printf("Select which contact needs to be deleted: ");
                scanf("%d", &choice);

                if(choice < 1 || choice > count)
                {
                    printf("Invalid Input\n");
                    return;
                }

                index = matchind[choice - 1];
            }

            // Delete contact
            for(int i = index; i < addressBook->contactCount - 1; i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1];
            }

            addressBook->contactCount--;

            printf("Deleted the contact\n");
            break;
          
        }
        case 2:
        {
            //deleting by phone
            int index=search_phone(addressBook);
           if(index==-1)
           {
             printf("Contact not found\n");
             return ;
           }
           for(int i=index;i<addressBook->contactCount-1;i++)
           {
             addressBook->contacts[i]=addressBook->contacts[i+1];
                
           }
           addressBook->contactCount--;
           printf("Deleted the contact\n");

           break;
        }
        case 3:
        {
            //deleting by email
            int index=search_email(addressBook);
            if(index==-1)
            {
                printf("Contact not found\n");
                return ;
            }
            for(int i=index;i<addressBook->contactCount-1;i++)
           {
             addressBook->contacts[i]=addressBook->contacts[i+1];
                
           }
           addressBook->contactCount--;//decrementing  value of contactcount after deleting the contact
           printf("Deleted the contact\n");

        }
    }

   
}
