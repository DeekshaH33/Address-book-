#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "validation.h"
//create contact
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[100];
    char phone[50];
    char email[50];
    int res=0;
   do
    {
        printf("Enter the name:");
        scanf(" %[^\n]",name);
        if(!isvalid_name(name))
        {
            printf("\033[0;31mInvalid name:name should contain only alphabets\n\033[0m");
           
        }
        else
        {
            printf("\033[0;32mName saved successfully\n\033[0m");
            break;
        }
    } while(1);
    //phone loop
   do
{
    printf("Enter the phone number: ");
    scanf(" %[^\n]", phone);

    // Validate phone format
    if (!isvalid_phone(phone)) {
        printf("\033[0;31mInvalid number: number should have exactly 10 digits\n\033[0m");
        continue;
    }

    // Check for uniqueness
    if (!is_unique_number(addressBook, phone)) {
        printf("\033[0;31mThis number already exists! Enter a different number.\n\033[0m");
        continue;
    }
    printf("\033[0;32mPhone number saved successfully\n\033[0m");

    break; // valid + unique

} while (1);
// Read email ID and check for validation
do {
    printf("Enter email: ");
    scanf(" %[^\n]", email);

    // Validate email format
    res = isvalid_email(email);
    if (res == 0) {
        continue;  
    }

    // Check for duplicate email
    if (!is_unique_email(addressBook, email)) {
        printf("\033[0;31mEmail already exists! Enter a different email.\033[0m\n");
        res = 0;  
    }
    break;

} while (1);
// Adding contact to the address book
strcpy(addressBook->contacts[addressBook->contactCount].name, name);
strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
strcpy(addressBook->contacts[addressBook->contactCount].email, email);
addressBook->contactCount++;
printf("\033[0;32mContact added successfully!\n\033[0m");
}
//search contacts
void searchContact(AddressBook *addressBook) 
{
    char name[100];                     
    char phone[50];                     
    char email[50];                     
    int option;                       
    do
    {
        // Display search menu option
        printf("\033[1;35m\n----------- Search Contact Menu----------\n\033[0m\n");
        printf("1. Search by Name\n");      
        printf("2. Search by Phone Number\n");  
        printf("3. Search by Email\n"); 
        printf("4. Exit Search\n");        
        printf("Enter your choice: ");      
        scanf("%d", &option);               
        getchar(); 

        if(option == 4) 
        {
            printf("Exiting search...\n");          
            break;                                 
        }   

        int match[100];         
        int count = 0;          

        // Switch case for search option
        switch(option)                      
        {
            case 1: // Search by name
                printf("Enter name to search: ");  
                scanf(" %[^\n]", name);      
                getchar();                  
                for(int i = 0; i < addressBook->contactCount; i++) 
                {
                    if(strcmp(addressBook->contacts[i].name, name) == 0)  
                        match[count++] = i; // Storing matching index
                }
                break;   

            case 2: // Search by phone number
                printf("Enter phone number to search: "); 
                scanf(" %[^\n]", phone);     
                getchar();                 
                for(int i = 0; i < addressBook->contactCount; i++) 
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0) 
                        match[count++] = i; 
                }
                break;                      

            case 3: // Search by email
                printf("Enter email to search: "); 
                scanf(" %[^\n]", email);                      
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, email) == 0) 
                        match[count++] = i; 
                }
                break;                      

            default:                        
                printf("\033[0;31mInvalid option!\n\033[0m"); 
                continue; // Restart menu                      
        }

        // If no contact found
        if(count == 0)
        {
            printf("\033[0;31mContact not found!\n\033[0m"); 
            continue;
        }

        // displaying if only one match found
        if(count == 1)
        {
            int i = match[0];
            printf("\n\033[0;32mContact Found:\n\033[0m");           
            printf("Name : %s\n", addressBook->contacts[i].name);   
            printf("Phone: %s\n", addressBook->contacts[i].phone);  
            printf("Email: %s\n", addressBook->contacts[i].email);  
            continue;
        }

        // Multiple matches
        // Table Header
        printf("\033[1;35m\n------------ Matching Contacts With Same Name \"%s\" ------------\033[0m\n",name );
        printf("+-----+----------------------+--------------+---------------------------+\n");
        printf("| %-3s | %-20s | %-12s | %-25s |\n", "SL.NO", "Name", "Phone", "Email");
        printf("+-----+----------------------+--------------+---------------------------+\n");
        // Table Rows
        for (int i = 0; i < count; i++)
        {
            int idx = match[i];
            printf("| %-3d | %-20s | %-12s | %-25s |\n",i + 1,addressBook->contacts[idx].name,
                addressBook->contacts[idx].phone,
                addressBook->contacts[idx].email);
        }
        // Bottom Border
        printf("+-----+----------------------+--------------+---------------------------+\n");

        
        int select;
        printf("\033[1;35m\nEnter the SL.NO of the contact you want (1-%d):\n\033[0m ", count);
        scanf("%d", &select);
        getchar(); 
        if(select < 1 || select > count) 
        {
            printf("\033[0;31mInvalid selection!\n\033[0m"); // Invalid choice
            continue; 
        }

        int i = match[select - 1]; //to  get index of selected contact

        // Print selected contact details
        printf("\n\033[0;32mSelected Contact:\n\033[0m");
        printf("Name : %s\n", addressBook->contacts[i].name);   
        printf("Phone: %s\n", addressBook->contacts[i].phone);  
        printf("Email: %s\n", addressBook->contacts[i].email);  

    } while(1); 
}
// edit contacts
void editContact(AddressBook *addressBook) 
{
    int choice;
    char edit[50];
    int found;

    do 
    {
        printf("\033[1;35m-----------Edit Contact Menu----------\n\033[0m");
        printf("1. Edit By Name\n2. Edit By Phone number\n3. Edit By Email ID\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 4)
            break;

        switch (choice)
        {
            case 1:
                printf("Enter name to edit: ");
                break;
            case 2:
                printf("Enter phone number to edit: ");
                break;
            case 3:
                printf("Enter email to edit: ");
                break;
            default:
                printf("Invalid choice.\n");
                continue;
        }

        scanf(" %[^\n]", edit);
        found = 0;

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            switch (choice)
            {
                // Edit Name
                case 1:
                {
                    int count = 0;
                    int index[100];
                    printf("\033[1;35m\n------------Matching Contacts With Same Name \"%s------------\":\033[0m\n", edit);
                    printf("\n+-----+----------------------+--------------+---------------------------+\n");
                    printf("| %-3s | %-20s | %-12s | %-25s |\n","SL.NO", "Name", "Phone", "Email");
                    printf("+-----+----------------------+--------------+---------------------------+\n");
                    for (int j = 0; j < addressBook->contactCount; j++)
                    {
                        if (strcmp(addressBook->contacts[j].name, edit) == 0)
                        {
                             printf("| %-3d | %-20s | %-12s | %-25s |\n",count + 1,addressBook->contacts[j].name,
                                     addressBook->contacts[j].phone,addressBook->contacts[j].email);
                            index[count] = j;
                            count++;
                        }
                    }
                    printf("+-----+----------------------+--------------+---------------------------+\n");
                    if (count == 0)
                    {
                        printf("\033[0;31mNo contact found!\n\033[0m");
                        found = 1;
                        break;
                    }
                    int selectedIndex;
                    if (count > 1)
                    {
                        int option;
                        printf("\033[1;35m\nEnter the corresponding SL.NO of the contact to edit (1 to %d): \033[0m", count);
                        scanf("%d", &option);
                        if (option < 1 || option > count)
                        {
                            printf("\033[0;31mInvalid choice!\n\033[0m");
                            found = 1;
                            break;
                         }
        selectedIndex = index[option - 1];
    }
    else
    {
        selectedIndex = index[0];
    }

    int valid = 0;
    do
    {
        printf("Enter new name: ");
        scanf(" %[^\n]", addressBook->contacts[selectedIndex].name);

        if (isvalid_name(addressBook->contacts[selectedIndex].name))
        {
            printf("\033[0;32m\nContact updated successfully!\n\033[0m");
            valid = 1;

            return;   
        }
        else
        {
            printf("\033[0;31mInvalid name! Only alphabets allowed.\n\033[0m");
        }
    }
    while (!valid);

    found = 1;
    return;  
}
// Edit Phone
case 2:
{
    if (strcmp(addressBook->contacts[i].phone, edit) == 0)
    {
        char newphone[50];
        printf("Enter new phone number: ");
        scanf(" %[^\n]", newphone);

        if (!isvalid_phone(newphone))
        {
            printf("\033[0;31mInvalid phone number!\n\033[0m");
            found = 1;
            break;
        }

        
        if (is_unique_number_edit(addressBook, newphone, i))
        {
            strcpy(addressBook->contacts[i].phone, newphone);
            printf("\033[0;32mContact updated!\n\033[0m");
        }
        else
        {
            printf("\033[0;31mUpdate cancelled.\n\033[0m");
        }

        found = 1;
        break;
    }
    break;
}
// Edit Email
 case 3:
{
    if (strcmp(addressBook->contacts[i].email, edit) == 0)
    {
        char newemail[50];
        printf("Enter new email: ");
        scanf(" %[^\n]", newemail);

        if (!isvalid_email(newemail))
        {
            printf("\033[0;31mInvalid email!\n\033[0m");
            found = 1;
            break;
        }
        if (is_unique_email_edit(addressBook, newemail, i))
        {
            strcpy(addressBook->contacts[i].email, newemail);
            printf("\033[0;32mContact updated!\n\033[0m");
        }
        else
        {
            printf("\033[0;31mUpdate cancelled.email Id already present\n\033[0m");
        }

        found = 1;
        break;
    }
    break;
}
} 
} 
 if (!found)
 printf("\033[0;31mContact not found!\n\033[0m");
} while (1);
}
//delete contact
void deleteContact(AddressBook *addressBook)
{
    // Checking if there are any contacts to delete
    if (addressBook->contactCount == 0) 
    {
        printf("\033[0;31mNo contacts available to delete.\n\033[0m");
        return;
    }

    int choice;            
    char delete[50];        
    int found;              

    do {
        // Display delete menu
        printf("\033[1;35m-----------Delete Contact Menu----------\033[0m\n");
        printf("1. Delete by Name\n");
        printf("2. Delete by Phone number\n");
        printf("3. Delete by Email ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 4) 
            break; 
       
        if (choice == 1) 
            printf("Enter name to delete: ");
        else if (choice == 2) 
            printf("Enter phone number to delete: ");
        else if (choice == 3) 
            printf("Enter email to delete: ");
        else {
            printf("\033[0;31mInvalid choice.\n\033[0m");
            continue; 
        }

        scanf(" %[^\n]", delete);  
      
        found = 0;
        int matchCount = 0;
        int match[addressBook->contactCount]; // Array to store matching names

        // Search for matching contacts
        for (int i = 0; i < addressBook->contactCount; i++) {
            if ((choice == 1 && strcmp(addressBook->contacts[i].name, delete) == 0) ||
                (choice == 2 && strcmp(addressBook->contacts[i].phone, delete) == 0) ||
                (choice == 3 && strcmp(addressBook->contacts[i].email, delete) == 0)) 
            {
                match[matchCount++] = i; 
                found = 1;               
            }
        }

        if (!found) {
            printf("\033[0;31mContact not found.\n\033[0m");
            continue; 
        }

        int select = 0; // Index of the contact to delete

        // If multiple contacts match, ask user to select one
        if (matchCount > 1)   
        {
            printf("\033[1;35m\n------------ Multiple Matching Contacts Found ------------\033[0m\n");
            printf("+-------+----------------------+----------------+-------------------------------+\n");
            printf("| %-5s | %-20s | %-14s | %-29s |\n", "SL.No", "Name", "Phone", "Email");
            printf("+-------+----------------------+----------------+-------------------------------+\n");
            for (int i = 0; i < matchCount; i++)
            {
                int idx = match[i];
                printf("| %-5d | %-20s | %-14s | %-29s |\n",i + 1,addressBook->contacts[idx].name,
                    addressBook->contacts[idx].phone,addressBook->contacts[idx].email);
            }
            printf("+-------+----------------------+----------------+-------------------------------+\n");

            printf("\033[1;35mPlease enter the SL.NO corresponding to the exact contact you want to delete: \033[0m");
            scanf("%d", &select);
            getchar();
            if (select < 1 || select > matchCount)
            {
                printf("\033[0;31mInvalid selection. Delete cancelled.\n\033[0m");
                continue; 
            }
            select = match[select - 1]; 
        } 
        else 
        {
            select = match[0]; 
        }

        // Confirm deletion with the user
        char confirm;
        printf("\033[1;35mAre you sure you want to delete this contact? (y/n): \033[0m");
        scanf(" %c", &confirm);
        if (confirm != 'y' && confirm != 'Y') {
            printf("\033[0;31mDelete cancelled.\n\033[0m");
            continue; // Skip deletion if not confirmed
        }

        // Delete the selected contact by shifting remaining contacts
        for (int i = select; i < addressBook->contactCount - 1; i++) 
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--; 
        printf("\033[0;32mContact deleted successfully!\n\033[0m");
    } while(1); 
}
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sorting contacts based on the chosen criteria
    if(addressBook->contactCount==0)
    {
        printf("\033[0;31mNo contacts saved !!!\n\033[0m");
        return;
    }
  
    // Print table header
     printf("\033[1;35m\n-------------List Of Contacts\"------------\033[0m\n");
char *strline = "----------------------------------------------------------------------------------------";
printf("%s\n", strline);
printf("| %-5s | %-25s | %-15s | %-30s |\n", "SL.No", "Name", "Mobile Number", "Email ID");
printf("%s\n", strline);

// Print table rows
for (int i = 0; i < addressBook->contactCount; i++)
{
    printf("| %-5d | %-25s | %-15s | %-30s |\n",i + 1, addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
}
// Print bottom line
printf("%s\n\n", strline);
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    // Load contacts from file
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
