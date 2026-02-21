#ifndef VALIDATION_H
#define VALIDATION_H
#include "contact.h"
int isvalid_name(const char *name);
int isvalid_phone(const char *phone);
int isvalid_email(const char *email);
int is_unique_number(AddressBook *addressBook, const char *phone);
int is_unique_email(AddressBook *addressBook, const char *email);
int is_unique_number_edit(AddressBook *addressbook, const char *phone, int index);
int is_unique_email_edit(AddressBook *addressbook, const char *email, int index);

#endif

