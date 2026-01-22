#include <stdio.h>
#include <stdlib.h>
#define h(x) for(temp=0;temp<x;temp++) printf("-")
void cs() {
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
}
int check(int a[3][3]) {
	int i,j,n1,n2;
	for(i=0;i<3;i++) {
		n1=0;n2=0;
		for(j=0;j<3;j++) {
			if(a[i][j] == 1) n1++;
			if(a[i][j] == 2) n2++;
		}
		if((n1==3)||(n2==3)) return 1;
	}
	for(i=0;i<3;i++) {
		n1=0;n2=0;
		for(j=0;j<3;j++) {
			if(a[j][i] == 1) n1++;
			if(a[j][i] == 2) n2++;
		}
		if((n1==3)||(n2==3)) return 1;
	}
	n1=0;n2=0;
	for(i=0;i<3;i++) {
		for(j=0;j<3;j++) {
			if(i==j) {
				if(a[i][i] == 1) n1++;
				if(a[i][i] == 2) n2++;
			}
		}
	}
	if((n1==3)||(n2==3)) return 1;
	n1=0;n2=0;
	for(i=0;i<3;i++) {
		for(j=0;j<3;j++) {
			if((i+j)==2) {
				if(a[i][j] == 1) n1++;
				if(a[i][j] == 2) n2++;
			}
		}
	}
	if((n1==3)||(n2==3)) return 1;
	n1=0;
	for(i=0;i<3;i++) {
		for(j=0;j<3;j++) {
			if(a[i][j] != 0) n1++;
		}
	}
	if(n1==9) return 2;
	else return 0;
}
int main() {
	int temp,i,j,k,option,table[3][3],play,chance,win;
	char name1[20],name2[20];
	printf("-----{ Welcome to Tic-Tac-Toe }-----");
	do{
		printf("\n---< Menu >---\n1. Player vs. Player\n2. Exit\nEnter Option : ");
		do{
			scanf("%d",&option);
			if((option < 1)||(option > 2)) printf("-< Incorrect Option >-\nOption : ");
		}while((option < 1)||(option > 2));
		switch(option) {
			case 1:
				cs();
				printf("-----< Enter Names >-----\n\nEnter Player-1 Name [ will be 'X' ] : ");
				scanf("%s",name1);
				printf("Enter Player-2 Name [ will be 'O' ] : ");
				scanf("%s",name2);
				play = 1;
				chance = 1;
				for(i=0;i<3;i++) {
					for(j=0;j<3;j++) table[i][j] = 0;
				}
				do{
					cs();
					printf("---[Table]---\n\n");
					for(i=0;i<3;i++) {
						h(13);
						printf("\n|");
						for(j=0;j<3;j++) {
							if(table[i][j] == 0) printf("   |");
							else if(table[i][j] == 1) printf(" X |");
							else printf(" O |");
						}
						printf("\n");
					}
					h(13);
					k=1;
					printf("\n\n---[ Enter Desired Number from below ]---\n\n");
					for(i=0;i<3;i++) {
						h(13);
						printf("\n|");
						for(j=0;j<3;j++) {
							printf(" %d |",k);
							k++;
						}
						printf("\n");
					}
					h(13);
					if(chance ==  1) printf("\n\n--> %s's chance : [ X ] Number : ",name1);
					else if(chance ==  0) printf("\n\n--> %s's chance : [ O ] Number : ",name2);
					do{
						scanf("%d",&option);
						temp = 1;
						if((option < 1)||(option > 9)) printf("Out of Range, Number : ");
						else  {
							k = 1;
							temp = 1;
							for(i=0;i<3;i++) {
								for(j=0;j<3;j++) {
									if((k == option)&&(table[i][j] != 0)) temp=0;
									k++;
								}
							}
						}
						if(temp==0) printf("Number already Taken, Number : ");
					}while((option < 1)||(option > 9)||(temp==0));
					k=1;
					for(i=0;i<3;i++) {
						for(j=0;j<3;j++) {
							if((k == option)) {
								if(chance == 1) table[i][j] = 1;
								else table[i][j] = 2;
							}
							k++;
						}
					}
					win = check(table);
					if((win == 1)||(win == 2)) {
						cs();
						printf("---[Table]---\n\n");
						for(i=0;i<3;i++) {
							h(13);
							printf("\n|");
							for(j=0;j<3;j++) {
								if(table[i][j] == 0) printf("   |");
								else if(table[i][j] == 1) printf(" X |");
								else printf(" O |");
							}
							printf("\n");
						}
						h(13);
						if(win==1) {
							if(chance == 1) printf("\n\n-----> Player %s WON <-----",name1);
							else printf("\n\n-----> Player %s WON <-----",name2);
						}
						else printf("\n\n-----> TIE <-----");
						printf("\n\nEnter any Number to EXIT : ");
						scanf("%d",&i);
						i=1;
						cs();
						break;
					}
					if(chance ==  1) chance=0;
					else if(chance ==  0) chance=1;
				}while(play == 1);
				break;
		}
	}while(option != 2);
	return 0;
}
/*
In table -> {0 - Nothing} : {1 - X} : {2 - O}
*/