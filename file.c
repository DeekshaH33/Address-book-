#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fp = fopen("contact.txt", "w");
    if (!fp)
    {
        printf("Could not open file for saving.\n");
        return;
    }

    fprintf(fp, "#%d\n", addressBook->contactCount);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        Contact *c = &addressBook->contacts[i];
        fprintf(fp, "%s,%s,%s\n", c->name, c->phone, c->email);  // no extra spaces
    }

    fclose(fp);

    printf("\033[0;32mContacts saved successfully!\n\033[0m");
  
}

void loadContactsFromFile(AddressBook *addressBook) 
{
      addressBook->contactCount = 0;
    FILE *fp = fopen("contact.txt", "r");
    if (fp == NULL)
    {
        printf("\033[0;31mCould not open file for loading.\n\033[0m");
        return;
    }

    // Read number of contacts
    fscanf(fp, "#%d\n", &addressBook->contactCount);

    // Read each contact entry
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        Contact *contact = &addressBook->contacts[i];

        fscanf(fp, "%[^,], %[^,], %[^\n]\n",contact->name,contact->phone,contact->email);
    }

    fclose(fp);

    printf("\033[1;35mLoaded %d contacts from contact.txt successfully\n\033[0m",addressBook->contactCount);
    
}
