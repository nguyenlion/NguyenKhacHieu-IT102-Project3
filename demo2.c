#include<stdio.h>
#include<string.h>

#define MAX 100

typedef struct{
	char accountId[20];
	char fullName[50];
	char phone[15];
	double balance;
	int status;
		
}Account;

Account accounts[MAX];
int accCount = 0;

//xoa ky tu \n cua fgets
void trimNewline(char *s){
	s[strcspn(s,"\n")]='\0';
}

int findAccountIndex(char id[]){
	for (int i=0;i<accCount;i++){
		if(strcmp(accounts[i].accountId, id)==0)
		return i;
	}
	return -1;
	
}
                                                                    
void addAccount() {
	int isDuplicate;
    if (accCount >= MAX) {
        printf("Danh sach tai khoan da day!\n");
        return;
    }

    Account acc;

    do{
    	printf("Nhap Account ID: ");
    	fgets(acc.accountId, sizeof(acc.accountId), stdin);
    	trimNewline(acc.accountId);

    	if (strlen(acc.accountId) == 0) {
        	printf("Account ID khong duoc de trong!\n");
        	continue;
        
        }
        isDuplicate = 0;
        for(int i=0;i<accCount;i++){
        	if(strcmp(accounts[i].accountId,acc.accountId)==0){
        		isDuplicate = 1;
        		break;
			}
		}
         if (isDuplicate == 1) {
        	printf("ID da ton tai !!!\n");
        	continue;
		}
    }while (isDuplicate ==1|| strlen(acc.accountId) == 0);
    
    do{
    	printf("Nhap Full Name: ");
	    fgets(acc.fullName, sizeof(acc.fullName), stdin);
	    trimNewline(acc.fullName);
	    if(strlen(acc.fullName)==0) {
			printf("Full Name khong duoc de trong!!\n ");
		}
	}while (strlen(acc.fullName)==0);
	
	do{
		printf("Nhap Phone: ");
	    fgets(acc.phone, sizeof(acc.phone), stdin);
	    trimNewline(acc.phone);
	    if(strlen(acc.phone)==0){
			printf("Phone khong duoc de trong!!\n");
		}
	}while (strlen(acc.phone)==0);
    
    
    acc.balance = 0;   
    acc.status = 1;    

    accounts[accCount++] = acc;

    printf("Them tai khoan thanh cong!\n");
}
void updateAccount() {
    char id[20];
    int index;
    do {
    	printf("Nhap Account ID muon cap nhat: ");
	    fgets(id, sizeof(id), stdin);
	    trimNewline(id);
		if (strlen(id) == 0) {
            printf("Account ID khong duoc rong!\n");
            continue;
        }
        
	    index = findAccountIndex(id);
	    if (index == -1) {
	        printf("Khong tim thay tai khoan!\n");
	        continue;
	    }
	}while(strlen(id) == 0||index == -1);
	
    
	char tempName[50];
    printf("Nhap Full Name moi: ");
    fgets(tempName, sizeof(tempName), stdin);
    trimNewline(tempName);
    if(strcmp(tempName,"") == 0) {
    	printf("Ho va ten khong thay doi\n");
	} else {
		strcpy(accounts[index].fullName,tempName);
	}
	
	int isDuplicate;
	do{
    	printf("Nhap Phone: ");
    	fgets(accounts[index].phone, sizeof(accounts[index].phone), stdin);
    	trimNewline(accounts[index].phone);

    	if (strlen(accounts[index].phone) == 0) {
        	printf("Phone khong duoc de trong!\n");
        	continue;
        
        }
        isDuplicate = 0;
        for(int i=0;i<accCount;i++){
        	if (i == index) continue;
        	if(strcmp(accounts[i].phone,accounts[index].phone)==0){
        		isDuplicate = 1;
        		break;
			}
		}
         if (isDuplicate == 1) {
        	printf("phone da ton tai !!!\n");
        	continue;
		}
    }while (isDuplicate ==1|| strlen(accounts[index].phone) == 0);
    
    printf("Cap nhat thanh cong!\n");
}


void lockAccount() {
    char id[20];
    int index;

    do {
        printf("Nhap id tai khoan can khoa : ");
        fflush(stdin);
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0'; // xoa newline

        index = findAccountIndex(id); // KHÔNG khai báo l?i

        if (index == -1) {
            printf("Loi: Khong tim thay tai khoan!!\n");
        }

    } while (index == -1);  // yêu c?u nh?p l?i cho d?n khi tìm th?y ID

    // --- Hien thi thong tin tai khoan ---
    printf("\n--- Thong tin tai khoan ---\n");
    printf("ID: %s\n", accounts[index].accountId);
    printf("Ten: %s\n", accounts[index].fullName);
    printf("SDT: %s\n", accounts[index].phone);
    printf("So du: %.2lf\n", accounts[index].balance);
    printf("Trang thai: %s\n", accounts[index].status == 1 ? "Hoat dong" : "Da khoa");

    // Xac nhan khoa
    char confirm;
    printf("\nBan co chac muon khoa tai khoan nay? (Y/N): ");
    scanf(" %c", &confirm);

    if (confirm == 'N' || confirm == 'n') {
        printf("Da huy thao tac khoa tai khoan.\n");
        return;
    }

    if (confirm == 'Y' || confirm == 'y') {
        accounts[index].status = 0;   // khoa tai khoan
        printf("Khoa tai khoan thanh cong!\n");
    } else {
        printf("Lua chon khong hop le. Huy thao tac.\n");
    }
}


void searchAccount() {
    int choice;
    printf("\n===== TIM KIEM TAI KHOAN =====\n");
    printf("1. Tim theo ID (chinh xac)\n");
    printf("2. Tim theo ten (gan dung)\n");
    printf("Chon: ");
    scanf("%d", &choice);
    getchar(); // clear '\n'

    if (choice == 1) {
        char id[20];
        printf("Nhap Account ID: ");
        fgets(id, sizeof(id), stdin);
        trimNewline(id);

        int index = findAccountIndex(id);
        if (index == -1) {
            printf("Khong tim thay tai khoan!\n");
        } else {
            printf("\n=== Ket qua tim theo ID ===\n");
            printf("ID: %s\n", accounts[index].accountId);
            printf("Full Name: %s\n", accounts[index].fullName);
            printf("Phone: %s\n", accounts[index].phone);
            printf("Balance: %.2lf\n", accounts[index].balance);
            printf("Status: %d\n", accounts[index].status);
        }

    } else if (choice == 2) {
        char name[50];
        printf("Nhap ten can tim: ");
        fgets(name, sizeof(name), stdin);
        trimNewline(name);

        printf("\n=== Ket qua tim kiem theo ten ===\n");
        int found = 0;

        for (int i = 0; i < accCount; i++) {
            if (strstr(accounts[i].fullName, name) != NULL) {
                found = 1;
                printf("-----------------------------\n");
                printf("ID: %s\n", accounts[i].accountId);
                printf("Full Name: %s\n", accounts[i].fullName);
                printf("Phone: %s\n", accounts[i].phone);
                printf("Balance: %.2lf\n", accounts[i].balance);
                printf("Status: %d\n", accounts[i].status);
            }
        }

        if (!found) {
            printf("Khong tim thay tai khoan phu hop!\n");
        }

    } else {
        printf("Lua chon khong hop le!\n");
    }
}
void menu(){
	printf("\n----MINI BANKING SYSTEM----\n");
	printf("1.Them tai khoan moi\n");
	printf("2.Cap nhat thong tin\n");
	printf("3.Quan ly trang thai \n");
	printf("4.Tra cuu\n");
	printf("5.Danh sach\n");
	printf("6.Sap xep danh sach\n");
	printf("7.Giao dich chuyen khoan\n");
	printf("8.Lich su giao dich\n");
	printf("9.Thoat\n");
	printf("Moi ban nhap lua chon:");
	
}


int main(){
	int choice;
	do{
		menu();
		scanf("%d",&choice);
		getchar();
		
		switch (choice){
			case 1:
				addAccount();
				break;
			case 2:
				updateAccount();
				break;
			case 3:
				lockAccount();
				break;
			case 4:
				searchAccount();
				break;
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
				printf("Thoat chuong trinh...\n");
				break;
			default:
				printf("Lua chon khong hop le!\n");
			
		}
		
	}while (choice!=9);
	
	
	
	return 0;
}
