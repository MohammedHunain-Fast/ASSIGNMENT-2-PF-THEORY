// Task#05
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define LIMIT 256
void typemessage(char message[],int *pEmpchecker) {
    printf("-----------\n");
    printf("Enter your message: ");
    scanf(" %[^\n]",message);
    while(getchar()!='\n');
    *pEmpchecker=1;

}
void encodemessage(char message[],int *pEmpchecker) {
    printf("-----------\n");
    if(*pEmpchecker==0) {
        printf("Your message is empty.\n");
    }
    else {
    char reverser;
    int mask=(1<<1)|(1<<4);
    int s=strlen(message);
    for(int i=0,j=s-1;i<s/2;i++,j--) {
    reverser=message[i];
    message[i]=message[j];
    message[j]=reverser;
    }
    for(int i=0;i<s;i++)
    message[i]^=mask;


    printf("Encoded: %s\n",message);
  }
}
void decodemessage(char message[],int *pEmpchecker) {
     if(*pEmpchecker==0) {
        printf("Your message is empty.\n");
    }
    else {
    printf("-----------\n");
    int s=strlen(message);
    int mask=(1<<1)|(1<<4);
    char reverser;
    for(int i=0;i<s;i++)
    message[i]^=mask;
    for(int i=0,j=s-1;i<s/2;i++,j--) {
        reverser=message[i];
        message[i]=message[j];
        message[j]=reverser;
    }
    printf("Decoded:%s\n",message);
  }
}
void exitnow(int *pExit) {
        *pExit=1;
}


void mainmenu(char message[],int n,int *pExit,int *pEmpchecker) {
    int option;
    printf("------Main Menu----\n");
    printf("Choose an option\n1.Type a message\n2.Encode a message\n3.Decode a message\n4.Exit\nSelect: ");
    while(scanf("%d",&option)!=1 || option<1 || option>4) {
        printf("Invalid input.\n");
        printf("Enter again: ");
        while(getchar()!='\n');
    }
    switch(option) {

        case 1:
        typemessage(message,pEmpchecker);
        break;
        case 2:
        encodemessage(message,pEmpchecker);
        break;
        case 3:
        decodemessage(message,pEmpchecker);
        break;
        case 4:
        printf("Please wait...\n");
        exitnow(pExit);
        break;
    }

}

int main() {
    int n,exit=0,empchecker=0;
    int *pEmpchecker=&empchecker;
    int *pExit=&exit;
    char message[LIMIT];
    do{
    mainmenu(message,LIMIT,pExit,pEmpchecker);
    }while(!exit);
    return 0;
}