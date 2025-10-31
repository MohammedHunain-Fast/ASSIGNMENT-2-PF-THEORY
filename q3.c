// Task#03:Grid system
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
enum {
    R=3,C=3
}position;
typedef int flag;
 enum {
    POWER=1<<0,OVERLOAD=1<<1,MAINTENANCE=1<<2 //1=YES,0=NO
}flags;

void updatesectorstatus(flag grid[][C],int R) {
    for(int i=0;i<R;i++) {
        for(int j=0;j<C;j++) {
            printf("Enter the status of grid(%d,%d): ",i+1,j+1);
            while(scanf("%d",&grid[i][j])!=1 || grid[i][j]<0 || grid[i][j]>7) {
                    printf("Invalid input.\n");
                    printf("Enter Again: ");
                    while(getchar()!='\n');
            }

        }
    }
}
void displaygrid(flag grid[][C],int R) {
    printf("----Grid---\n");
    for(int i=0;i<R;i++) {
        for(int j=0;j<C;j++) {
            printf("%-4d",grid[i][j]);
        }
        printf("\n");
    }
}
void querystatus(flag grid[][C],int R) {
    int r,c,ison=0,isoverloaded=0,needmaintenance=0;
    printf("Enter the Coordinates of the grid\n");
    printf("Row: ");
     while(scanf(" %d",&r)!=1 || r<1 || r>R ){
    printf("Enter Again: ");
    while(getchar()!='\n');
    }
    printf("Column: ");
     while(scanf(" %d",&c)!=1 || c<1 || c>C ){
    printf("Enter Again: ");
    while(getchar()!='\n');
    }
    ison=(grid[r-1][c-1]&POWER)!=0;
    isoverloaded=(grid[r-1][c-1]&OVERLOAD)!=0;
    needmaintenance=(grid[r-1][c-1]&MAINTENANCE)!=0;
    printf("Status:%s | %s | %s\n",ison==1?"Power ON":"Power OFF",
        isoverloaded==1?"Overloaded":"Not Overloaded",
        needmaintenance==1?"Maintenance":"NO Maintenance");
}
void maintenancereport(flag grid[][C],int R) {
    int needmaintenance,isoverloaded,counter=0;
    for(int i=0;i<R;i++) {
        for(int j=0;j<C;j++) {
            isoverloaded=(grid[i][j]&OVERLOAD)!=0;
            needmaintenance=(grid[i][j]&MAINTENANCE)!=0;
            if(isoverloaded==1 || needmaintenance==1)
            counter++;
        }  
    } 
    printf("----RESULTS---\n");
    printf("Total number of Sectors needing attention(Maintenance or overloaded):%d\n",counter);
}
void runsystemdiagnostic(flag grid[][C],int R) {
    int ison,isoverloaded,needmaintenance;
    
    for(int i=0;i<R;i++) {
        for(int j=0;j<C;j++) {
            
    ison=(grid[i][j]&POWER)!=0;
    isoverloaded=(grid[i][j]&OVERLOAD)!=0;
    needmaintenance=(grid[i][j]&MAINTENANCE)!=0;
        printf("(%d,%d)Status:%s | %s | %s\n",i+1,j+1,ison==1?"Power ON":"Power OFF",
        isoverloaded==1?"Overloaded":"Not Overloaded",
        needmaintenance==1?"Maintenance":"NO Maintenance");

        }
    }
}
void generaterandomly(int grid[][C],int R) {
        srand(time(0));
        for(int i=0;i<R;i++) {
            for(int j=0;j<C;j++) {
                grid[i][j]=rand() %7+0;
            } 
        }

}
void mainmenu(flag grid[][C],int R) {
    unsigned int option=0;
    printf("-----Main Menu-----\n");
    printf("Choose an option\n1.Update Grid Status\n2.Display Grids\n3.Check for Grid Status\n4.Maintenance and Overload Counter\n5.Run Full System Diagnostics\n6.Generate Randomly\n");
    while(scanf("%d",&option)!=1 || option<1 || option>6){
    printf("Enter Again: ");
    while(getchar()!='\n');
    }
    switch(option)  {
        case 1:
        updatesectorstatus(grid,R);
        break;
        case 2:
        displaygrid(grid,R);
        break;
        case 3:
        querystatus(grid,R);
        break;
        case 4:
        maintenancereport(grid,R);
        break;
        case 5:
        runsystemdiagnostic(grid,R);
        break;
        case 6:
        generaterandomly(grid,R);
        break;
        
    }
}

int main(void) {
    int grid[R][C]={0},again=1;
    do{
    mainmenu(grid,R);
    printf("Return to main menu\n(1.YES,0.Exit): ");
    while(scanf("%d",&again)!=1 || (again!=0 && again!=1)) {
        printf("Invalid input.\n");
        printf("Enter again: ");
        while(getchar()!='\n');
    }
    }while(again);
return 0;
}