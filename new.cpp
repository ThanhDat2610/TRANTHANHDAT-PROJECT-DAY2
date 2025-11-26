#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct{
	char name[50];
	int idItem;
	int qty;
	char unit[50];
	int status;
}Materials;


int inputIntegerNoSpace(char *label) {
    char buffer[50];
    int valid;

    do {
        valid = 1;

        printf("%s", label);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        if (buffer[0] == '\0') {
            printf("Empty input not allowed!\n");
            valid = 0;
            continue;
        }

       
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ' ') {
                printf("Space is not allowed!\n");
                valid = 0;
                break;
            }
        }

        
        for (int i = 0; buffer[i] != '\0' && valid; i++) {
            if (buffer[i] < '0' || buffer[i] > '9') {
                printf("Numbers only!\n");
                valid = 0;
                break;
            }
        }

    } while (!valid);

    return atoi(buffer);
}



void creatNewMaterial(Materials *list, int *count) {
    int newAmount;
    printf("Enter amount of material you want to add: ");
    scanf("%d", &newAmount);
    getchar();

    for (int i = 0; i < newAmount; i++) {
        Materials material;
        material.idItem = *count + i + 1;

        printf("Material no.%d:\n", i + 1);

        do {
            printf("Enter name of material: ");
            fgets(material.name, sizeof(material.name), stdin);
            material.name[strcspn(material.name, "\n")] = 0;
            if (material.name[0] == '\0' || material.name[0] == ' ')
                printf("Please enter again.\n");
        } while (material.name[0] == '\0' || material.name[0] == ' ');

        do {
            printf("Enter unit of material: ");
            fgets(material.unit, sizeof(material.unit), stdin);
            material.unit[strcspn(material.unit, "\n")] = 0;
            if (material.unit[0] == '\0' || material.unit[0] == ' ')
                printf("Please enter again.\n");
        } while (material.unit[0] == '\0' || material.unit[0] == ' ');

        material.qty = inputIntegerNoSpace("Enter numbers of material: ");

        material.status = inputIntegerNoSpace("Enter status(0 or 1): ");

        list[*count + i] = material;
    }

    *count += newAmount;
    printf("Success!\n");
}




void updateExistedMaterial(Materials *list, int *count){
	 int id;
	 int check;
    printf("Enter id of material you want to update: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < *count; i++) {
        if (list[i].idItem == id) {
            Materials temp = list[i];
            
		do{
			printf("Enter new name of material: ");
			fgets(temp.name, sizeof(temp.name), stdin);
			temp.name[strcspn(temp.name, "\n")]=0;
			if(temp.name[0] == '\0' || temp.name[0] == ' '){
				printf("Please enter again.\n");
			}
		} while(temp.name[0] == '\0' || temp.name[0] == ' ');
		
        do{
			printf("Enter new unit of material: ");
			fgets(temp.unit, sizeof(temp.unit), stdin);
			temp.unit[strcspn(temp.unit, "\n")]=0;
			if(temp.unit[0] == '\0' || temp.unit[0] == ' '){
				printf("Please enter again.\n");
			}
		} while(temp.unit[0] == '\0' || temp.unit[0] == ' ');
		
			temp.qty = inputIntegerNoSpace("Enter new quantity of material: ");
            temp.status = inputIntegerNoSpace("Enter new status of material: ");
		

            list[i] = temp;
            printf("Material with id %d updated successfully!\n", id);
            return;
        }
    }
    printf("Can't find material with id %d\n", id);
}

void managementStatus(Materials *list, int *count){
	int idSearch;
	int found=0;
	printf("Enter id you want to update status: ");
	scanf("%d", &idSearch);
	for(int i=0; i<*count;i++){
		if(idSearch == list[i].idItem){
			found =1 ;
			printf("Update your status: ");
			scanf("%d", &list[i].status);
			printf("Update success!");
			break;
		}
		
	}
	if(found==0){
		printf("Can't find id");
	}
}

int searchMaterial(Materials *list, int *count){
    char nameSearch[50];
    int found = 0;
		
    int idSearch;
    printf("Enter id of material: ");
    scanf("%d", &idSearch);
    while (getchar() != '\n'); 

    for (int i = 0; i < *count; i++) {
        int matchId = (list[i].idItem == idSearch);
        if (matchId) {
            printf("|Id:%d|Name:%s|Amount:%d|Unit:%s|Status:%d|\n",
            list[i].idItem,list[i].name,list[i].qty,list[i].unit,list[i].status);
            found = 1;                             


            break;
        }
    }

    if (found==0) {
        printf("Can't find material.\n");
    }

    return found;
}


int printList(Materials *list, int *count){
	
	for(int i = 0; i<*count;i++){
		printf("|Id:%d|Name:%s|Amount:%d|Unit:%s|Status:%d| \n", 
		list[i].idItem, list[i].name, list[i].qty, list[i].unit, list[i].status);
	}	
}

int main(){
	Materials list[100];
    int count = 0;
    int autoId = 1;
    int choice;
    while(1){
    	printf("\n========================");
    	printf("\n||________MENU________||");
    	printf("\n|| 1.Add new material ||");
    	printf("\n|| 2.Update material  ||");
    	printf("\n|| 3.Manage status    ||");
    	printf("\n|| 4.Search material  ||");
    	printf("\n|| 5.List             ||");
    	printf("\n========================");
    	printf("\n Enter your choice: ");
    	scanf("%d", &choice);
    	
    	switch(choice){
    		case 1:
    			creatNewMaterial(list, &count);
    			break;
    		case 2:
    			updateExistedMaterial(list, &count);
    			break;
			case 3:
				managementStatus(list, &count);
    			break;
			case 4:
				searchMaterial(list, &count);
    			break;
			case 5:
				printList(list, &count);
    			break;
			default:
				printf("Please enter again");
				break;					
		}
	}
	
	


	
	return 0;
}