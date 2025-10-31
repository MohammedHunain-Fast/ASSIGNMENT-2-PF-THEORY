// Name   :Mohammed Hunain
// Roll no:25k-0068
// Task#01:Book Management
#include <stdio.h>
#include <ctype.h>
#define LIMIT 100

void addnewbook(int isbns[],int limit1,int quantities[],int limit2,char titles[][50],int limit3,float prices[],int limit4,int *pCounter) {
    int exit=0,duplicate=0,newisbn=0;
    char option;
        for(int i=*pCounter;i<LIMIT;i++) {
            printf("Enter the title of the book: ");
            scanf(" %[^\n]",titles[i]);
            printf("Enter ISBN of the book: ");
            do{ 
                duplicate=0;
                scanf("%d",&newisbn);
                for(int j=0;j<*pCounter;j++) {
                    if(isbns[j]==newisbn) {
                        printf("ISBN already exists.Please enter a new ISBN: ");
                        duplicate=1;
                        break;
                    }
                }
            }while(duplicate==1);
            isbns[i]=newisbn;
            printf("Enter the quantity of the book: ");
            scanf("%d",&quantities[i]);
            printf("Enter the price of the book: ");
            scanf("%f",&prices[i]);
            (*pCounter)++;
            printf("Do you want to enter more books: ");
            scanf(" %c",&option);
            option=toupper(option);
            if(option=='Y') {
                continue;
            }
            else if(option=='N') {
                break;
            }
        }

}
void processasale(int isbns[],int limit1,int quantities[],int limit2,char titles[][50],int limit3,float prices[],int limit4) {
    int isbn=0,qtysold=0;
    printf("Enter ISBN number of the book you want to purchase: ");
    scanf("%d",&isbn);
    printf("How many books do you want to purchase:");
    scanf("%d",&qtysold);
    
    for(int i=0;i<LIMIT;i++) {
        if(isbn==isbns[i]) {
            printf("\t-----Details----\t\n");
            printf("Title:%s\n",titles[i]);
            printf("Price:PKR%.2f\n",prices[i]);
            if(quantities[i]==0) {
                printf("Out of stock.\n");
            }
            else if(qtysold>quantities[i]) {
                printf("Only %d books are left in the stock.\n",quantities[i]);
            }
            else {
                quantities[i]-=qtysold;
            }
        }
    }

}
void generatelowstockreport(int isbns[],int limit1,int quantities[],int limit2,char titles[][50],int limit3,int *pCounter) {
    for(int i=0;i<*pCounter;i++) {
        if(quantities[i]<5) {
            printf("Title:%s\n",titles[i]);
            printf("ISBN:%d\n",isbns[i]);
            printf("Quantity:%d\n",quantities[i]);
            printf("--------------\n");
        }
    }
}
void mainmenu(int isbns[],int limit1,int quantities[],int limit2,char titles[][50],int limit3,float prices[],int limit4,int *pCounter) {
    int option;
    printf("\t---MAIN MENU---\t\n");
    printf("1.Add New Book\n2.Process a Sale\n3.Generate Low-Stock Report\n");
    printf("Choose an option: ");
    while(scanf("%d",&option)!=1 || option<1 || option>3) {
        printf("Invalid input.\n");
        printf("Choose an option again: ");
        while(getchar()!='\n');
    }
    switch(option) {
        case 1:
        addnewbook(isbns,LIMIT,quantities,LIMIT,titles,LIMIT,prices,LIMIT,pCounter);
        break;
        case 2:
        processasale(isbns,LIMIT,quantities,LIMIT,titles,LIMIT,prices,LIMIT);
        break;
        case 3:
        generatelowstockreport(isbns,LIMIT,quantities,LIMIT,titles,LIMIT,pCounter);
        break;
    }
}


int main() {
    int isbns[LIMIT]={0},quantities[LIMIT]={0},flag=0,counter=0;
    char titles[LIMIT][50];
    float prices[LIMIT]={0};
    int *pCounter=&counter;
    while(flag==0) {
    mainmenu(isbns,LIMIT,quantities,LIMIT,titles,LIMIT,prices,LIMIT,pCounter);
    printf("Do you want to continue using(0.YES,1.NO): ");
    scanf("%d",&flag);
    }

    return 0;
}