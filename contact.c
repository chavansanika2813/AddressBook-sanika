#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    for(int i=0 ; i<100 ; i++ )
    {
        printf("=");
    }
    printf("\n");
    printf("%50s %-30s","CONTACT","LIST");
    printf("\n");
    for(int i=0 ; i<100 ; i++ )
    {
        printf("=");
    }
    printf("\n%-15s","Sr.No");
    printf("%-30s","Contact Name");
    printf("%-30s","Contact Number");
    printf("%-30s","Email Id");
    printf("\n");
    for(int i=0 ; i<100 ; i++ )
    {
        printf("=");
    }
    printf("\n");
    for(int i=0; i < addressBook->contactCount ;i++)
    {
        printf("%-15d",i+1);
        printf("%-30s",addressBook->contacts[i].name);
        printf("%-30s",addressBook->contacts[i].phone);
        printf("%-30s",addressBook->contacts[i].email);
        printf("\n");
    }  
    for(int i=0 ; i<100 ; i++ )
    {
        printf("=");
    }
    printf("\n");
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
    char temp_phone[20];
    int i=0;
    printf("Name: ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    do
    {
        i=0;
        printf("Number: ");
        scanf(" %[^\n]",temp_phone);
        if(temp_phone[0] <= '5')
       {
            printf("Invalid number\n");
            continue ;
       }
       while(temp_phone[i] != '\0')
       {
          if(temp_phone[i] >='0'  && temp_phone[i]<='9')
          i++ ;
          else
          break ;
       }
       if(i!= 10)
       printf("Enter 10 digits number\n");
       
    }
    while(i != 10);
    for(int i=0 ; i < addressBook->contactCount ;i++ )
    {
        int res = strcmp(addressBook->contacts[i].phone ,temp_phone);
        if(res==0)
       { printf("Phone number Already Exists\n");
        return ; }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].phone ,temp_phone);
    int valid_mail=0;
    char temp_mail[30];
    do
    {
        int len = 0 ;
        printf("Email: ");
        scanf(" %[^\n]",temp_mail);
        while(temp_mail[len] != '\0')
        {
            len++;
        }
        char *res = strstr(temp_mail,".com");
        if(temp_mail[0] == '@')
        {
            printf("@ should not be first character\n");
            continue;
        }
        if(res==NULL)
        {
            printf(".com Ext is not present\n");
            continue;
        }
        if(res - temp_mail !=  len-4 )
        {
           printf(".com must be present at end\n");
           continue;
        }
        char *ptr = strstr(temp_mail,"@");
        if(ptr==NULL)
        {    printf("@ is not prsent\n");
            continue;
        }
        if(ptr+1 >= res ) //(ptr - temp_mail < len-5)
        {
            printf("Invalid mail\n");
            continue; 
        }
        valid_mail=1;

    } while (valid_mail != 1);
    for(int i=0 ; i < addressBook->contactCount ;i++ )
    {
        int res = strcmp(addressBook->contacts[i].email ,temp_mail);
        if(res==0)
       { printf("Email already exists\n");
        return ; }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].email ,temp_mail);
   
    (addressBook->contactCount)++;
    
}

void searchContact(AddressBook *addressBook) 
{
    int choice ;
    char temp_phone[20];
    do{
    printf("Enter Your Choice to Search Contact:\n");
    printf("1.Name\n2.Phone no\n3.Email id\n");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
            char temp_name[30];
            printf("Enter the Contact Name: \n");
            scanf("%s",temp_name);
            int flag1=0;
            for(int i=0 ; i< addressBook->contactCount ;i++  )
            {
                if(strstr(addressBook->contacts[i].name,temp_name) != NULL)
                {
                    flag1 = 1;
                    printf("Name: %s\n",addressBook->contacts[i].name);
                    printf("Phone: %s\n",addressBook->contacts[i].phone);
                    printf("Email: %s\n",addressBook->contacts[i].email);
                    printf("\n");
                }
                if(flag1 == 0)
                {
                    printf("Contact doesn't Exist.\n");
                }
            }
            break;

        case 2:
            int i=0;
            do
            {
                i=0;
                printf("Enter the Phone Number:\n");
                scanf("%s",temp_phone);
                if(temp_phone[0] <= '5')
            {
                    printf("Invalid number\n");
                    continue ;
            }
            while(temp_phone[i] != '\0')
            {
                if(temp_phone[i] >='0'  && temp_phone[i]<='9')
                i++ ;
                else
                break ;
            }
            if(i!= 10)
            printf("Enter 10 digits number\n");
            }
            while(i != 10);
            int flag2 = 0;
            for(int i=0 ; i < addressBook->contactCount ;i++ )
            {
                int res = strcmp(addressBook->contacts[i].phone ,temp_phone);
                if(res==0)
                {
                    flag2 = 1;
                    printf("Contact Details:\n");
                    printf("Name: %s\n",addressBook->contacts[i].name);
                    printf("Phone: %s\n",addressBook->contacts[i].phone);
                    printf("Email: %s\n",addressBook->contacts[i].email);
                    printf("\n");
                }
                if(flag2 == 0)
                   printf("The Contact doesn't Exist.\n");
            }
            break;
        
        case 3:
            int valid_mail=0;
            char temp_mail[30];
            do
            {
                int len = 0 ;
                printf("Enter the Email id: \n");
                scanf("%s",temp_mail);
                while(temp_mail[len] != '\0')
                {
                    len++;
                }
                char *res = strstr(temp_mail,".com");
                if(temp_mail[0] == '@')
                {
                    printf("@ should not be first character\n");
                    continue;
                }
                if(res==NULL)
                {
                    printf(".com Ext is not present\n");
                    continue;
                }
                if(res - temp_mail !=  len-4 )
                {
                    printf(".com must be present at end\n");
                    continue;
                }
                char *ptr = strstr(temp_mail,"@");
                if(ptr==NULL)
                {    
                    printf("@ is not prsent\n");
                    continue;
                }
                if(ptr+1 >= res ) //(ptr - temp_mail < len-5)
                {
                    printf("Invalid mail\n");
                    continue; 
                }
                valid_mail=1;

            } while (valid_mail != 1);
            int flag3=0;
            for(int i=0 ; i < addressBook->contactCount ;i++ )
            {
                    int res = strcmp(addressBook->contacts[i].email ,temp_mail);
                    if(res==0)
                    {
                        flag3 = 1;
                        printf("Contact Details:\n");
                        printf("Name: %s\n",addressBook->contacts[i].name);
                        printf("Phone: %s\n",addressBook->contacts[i].phone);
                        printf("Email: %s\n",addressBook->contacts[i].email);
                        printf("\n");
                    }
                    if(flag3 == 0)
                        printf("The Contact doesn't Exist.\n");
            }
            break;
        
        default:
          printf("Enter valid choice.\n");
          break;
    }
    }while(choice > 3);
    
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   
}
