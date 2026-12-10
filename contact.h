#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook,int search);
void editContact(AddressBook *addressBook,int esearch);
void deleteContact(AddressBook *addressBook,int dsearch);
void listContacts(AddressBook *addressBook,int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);
int search_name(AddressBook *addressBook);
int search_phone(AddressBook *addressBook);
int search_email(AddressBook *addressBook);
int validate_name(AddressBook *addressBook,char *name);
int validate_phone(AddressBook *addressBook,char *phone);
int validate_email(AddressBook *addressBook,char *email);

#endif
