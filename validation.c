#include<stdio.h>
#include<string.h>
#include "validation.h"

/*Logic of isvalid_name

Traverse the string character by character until the null character '\0'.

For each character, check whether it is:

an uppercase letter (A–Z) or

a lowercase letter (a–z)

If any character is not an alphabet, return 0 (invalid name).

If all characters are alphabets, return 1 (valid name).*/
int isvalid_name(const char *name)
{
    for(int i=0;name[i]!='\0';i++)
    {
        if(!((name[i]>='A'&& name[i]<='Z')||(name[i]>='a'&& name[i]<='z')))
        {
            return 0;//if entered name is invalid
        }
    }
    return 1;//if entered name is valid
}
/*Find the length of the phone number using strlen.

Check whether the length is exactly 10 digits.

If not, return 0 (invalid phone number).

Traverse each character of the phone string.

Check whether every character is a digit (0–9).

If any non-digit character is found, return 0.*/
int isvalid_phone(const char *phone)
{
    int length=strlen(phone);
    if(length!=10)
    {
        return 0;
    }
    for(int i=0;i<length;i++)
    {
        if(!(phone[i]>'0'|| phone[i]<'9'))
        {
            return 0;
        }
    }
    return 1;
}
// check is unique number or not
/*Logic:

Loop through all saved contacts

Compare each stored phone number with the given phone

If a match is found → return 0 (not unique)

If no match is found after the loop → return 1 (unique)*/
int is_unique_number(AddressBook *addressbook, const char *phone)
{
    for (int i = 0; i < addressbook->contactCount; i++)
    {
        if (strcmp(addressbook->contacts[i].phone, phone) == 0)//We use strcmp == 0 because strcmp returns zero when the two strings are equal.
        {
            return 0;   // NOT unique
        }
    }
    return 1; // unique
}
//check is unique number or not for edit
/*Logic of is_unique_number_edit

Traverse all contacts in the address book.

Skip the contact at the given index (the one currently being edited).

Compare the given phone number with every other contact’s phone number using strcmp.

If a match is found, the number is not unique → return 0.

If no match is found after checking all contacts, the number is unique → return 1.*/
int is_unique_number_edit(AddressBook *addressbook, const char *phone, int index)
{
    for (int i = 0; i < addressbook->contactCount; i++)
    {
        if (i == index)
            continue;//Skip the contact being edited

        if (strcmp(addressbook->contacts[i].phone, phone) == 0)
            return 0;  // duplicate
    }
    return 1;
}
//validation for email
/*Logic of isvalid_email

Check whether the first character is a lowercase alphabet.

If not, the email is invalid.

Traverse the email string character by character.

Before @, allow only:

lowercase alphabets (a–z)

digits (0–9)

underscore (_)

When @ is encountered:

Check whether the remaining string is exactly "@gmail.com".

If yes, return 1 (valid email).

If not, return 0 (invalid email).

If @ is not present in the email, mark it as invalid.

Return 1 only if all conditions are satisfied; otherwise return 0.*/
int isvalid_email(const char *email)
{
    int flag=0;
    if((email[0]>='a' && email[0]<='z'))
    {
        for(int i=1;email[i]!='\0';i++)
        {
        
            if((email[i]>='a' && email[i]<='z')|| (email[i]>='0' && email[i]<='9')||(email[i]=='_') )
            {
                flag=1;
                strcmp(strstr(email,"@gmail.com"),"@gmail.com");
            }
            else if(email[i]=='@')
            {
                if(strcmp(strstr(email+i,"@gmail.com"),"@gmail.com") == 0)
                {
                    
                    return 1;
                }

                 else
                 {
                    printf("\033[0;31mInvalid email:Enter valid email in the format x@gmail.com\n\033[0m");
                    return 0;
                 }
            }
            else
            {
                printf("\033[0;31mInvalid email:Enter valid email\n\033[0m");
                break;
            }
        }
        char *ptr=strstr(email,"@");
        if(ptr==NULL)
        {
           flag=0;
        }
        return flag;
    }
    else
    {
        printf("\033[0;31mInvalid email:before @gmail.com atleast one alphabet should be present\n\033[0m"); 
        return 0;
    }
}
//check is unique email or not 
int is_unique_email(AddressBook *addressbook, const char *email)
{
    for (int i = 0; i < addressbook->contactCount; i++)
    {
        if (strcmp(addressbook->contacts[i].email, email) == 0)
            return 0;  // duplicate
    }
    return 1;          // unique
}
//check is unique email or not for edit
int is_unique_email_edit(AddressBook *addressbook, const char *email, int index)
{
    for (int i = 0; i < addressbook->contactCount; i++)   
    {
        if (i == index)                                   
            continue;

        if (strcmp(addressbook->contacts[i].email, email) == 0)   // check for duplicate email
        {
            return 0;   // NOT unique (duplicate found)
        }
    }
    return 1; // unique email (no duplicates found)
}
