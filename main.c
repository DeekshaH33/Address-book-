/*


********Address Book Management System********

1. Project Overview

        The Address Book Management System is a C-terminal-based application designed to manage a collection of contact details.
        Key features include adding, viewing, searching, editing, and deleting contacts.

        It allows users to:

        1. Add new contacts
        2. View existing contacts in a tabular format
        3. Search for specific contacts
        4. Edit or delete contacts
        5. Save contacts to a file and reload
        6. Save and exit

3. Features

    1. Add Contacts

        Create a new contact by entering:

        Name: Alphabets and spaces only.
        Mobile Number: Must be exactly 10 digits.
        Email ID: Must follow the format name@domain.com.
        Validates inputs and ensures:
        No duplicate mobile numbers.
        No duplicate email IDs.

    2. List Contacts

        Displays all stored contacts in a tabular, sorted format (sorted by Name).

    3. Search Contacts

        Allows searching by:

        Name
        Mobile Number
        Email ID
        Displays details of matching contacts and allows the user to choose the contact they want.

    4. Edit Contacts

        Enables editing By:

        Name
        Mobile Number
        Email ID
        Displays details of matching contacts with same name and allows the user to choose the contact they want to edit.
        Ensures updated details remain unique and valid.


    5. Delete Contacts

        Deletion works similar to search:User searches by name / phone / email
        If multiple contacts match, the user selects which one to delete
        After deletion, the records are shifted and stored properly

    6. Save & Load

        Contacts are saved to a text file (contact.txt).
        When the program starts, it automatically reads the saved file and loads all the contacts into the application.

    7. Save and Exit

        Saves all contacts to the file and exits the program gracefully.
    

4. Usage Instructions
    
    1. Compile the program using a C compiler (e.g., gcc).
    2. Run the compiled executable.
    3. Follow on-screen prompts to navigate the menu and perform actions.
    4. Enter valid inputs as per the specified formats.
    5. To exit, choose the "Save and Exit" option from the menu.

5.User Interface

    Magenta: Section headers.
    Green: Success messages.
    Red: Error messages.

6. Error Handling

    The program includes robust error handling to manage invalid inputs, duplicate entries, and file I/O issues.
    User-friendly messages guide users to correct errors.

7. Code Structure 
 
    Project is cleanly organized into separate modules:
    contact.c / contact.h handles:Add,Search,Edit,Delete,List
    validation.c / validation.h contains:Name validation,Phone validation,Email validation,Duplicate checking
    file.c / file.h handles:Saving contacts to file,Loading contacts from file
    main.c controls the main menu and overall program flow.

8. Future Enhancements

    1. Implement a graphical user interface (GUI) for better user experience.
    2. Add functionality to import/export contacts in various formats (CSV, vCard).
    3. Add more fields to contacts (address, birthday, notes, etc.).
    4. Enhance search functionality with partial matches and filters.
*/
#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    int sortChoice=0;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
       printf("\033[1;35m\n------------Address Book Menu:------------\033[0m\n");
       printf("1. Create contact\n");
       printf("2. Search contact\n");
       printf("3. Edit contact\n");
       printf("4. Delete contact\n");
       printf("5. List all contacts\n");
       printf("6. Save contacts\n");		
       printf("7. Exit\n");
       printf("Enter your choice: ");
       scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf("\033[0;32mSaving and Exiting...\n\033[0m");
                saveContactsToFile(&addressBook);
                break;
            case 7:
                printf("\033[0;32m-----------Exit successful !!!-----------\n\033[0m");
                break;
            default:
                printf("\033[0;31mInvalid choice. Please try again.\n\033[0m");
        }
    } while (choice != 7);
    
       return 0;
}
