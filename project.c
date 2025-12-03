#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Book {
    int bookId;
    char title[50];
    char author[50];
    int publishYear;
    int quantity;
};

struct Borrow {
    int borrowId;
    int bookId;
    struct Date borrowDate;
    struct Date borrowReturn;
    char borrowerName[50];
    int status;
};

void insertBook();
void updateBook();
void displayBooksPaginated();
void deleteBook();
void searchBooks();
void addBorrow();
void returnBook();
void displayBorrowsPaginated();
	int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}
		int isValidDate(int day, int month, int year) {
    if (year < 1 || month < 1 || month > 12 || day < 1) return 0;

    int daysInMonth[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    if (month == 2 && isLeapYear(year))
        daysInMonth[2] = 29;

    if (day > daysInMonth[month]) return 0;

    return 1;
}

int main() {
    struct Book books[1000] = {
        {1, "Sach 1", "Tac gia 1", 2001, 10},
        {2, "Sach 2", "Tac gia 2", 2005, 3},
        {3, "Sach 3", "Tac gia 3", 2010, 5},
        {4, "Sach 4", "Tac gia 4", 2003, 7},
        {5, "Sach 5", "Tac gia 5", 2015, 9},
        {6, "Sach 6", "Tac gia 6", 2008, 2},
        {7, "Sach 7", "Tac gia 7", 2011, 4},
        {8, "Sach 8", "Tac gia 8", 2018, 6},
        {9, "Sach 9", "Tac gia 9", 2020, 8},
        {10, "Sach 10", "Tac gia 10", 2017, 12},
        {11, "Sach 11", "Tac gia 11", 2016, 5},
        {12, "Sach 12", "Tac gia 12", 2014, 3},
        {13, "Sach 13", "Tac gia 13", 2019, 11},
        {14, "Sach 14", "Tac gia 14", 2013, 1},
        {15, "Sach 15", "Tac gia 15", 2012, 4},
        {16, "Sach 16", "Tac gia 16", 2007, 9},
        {17, "Sach 17", "Tac gia 17", 2004, 6},
        {18, "Sach 18", "Tac gia 18", 2021, 2},
        {19, "Sach 19", "Tac gia 19", 2009, 10},
        {20, "Sach 20", "Tac gia 20", 2022, 7}
    };

    int count = 20;
    int nextId = 21;

    struct Borrow borrows[1000] = {
        {1, 1, {1, 1, 2024}, {0, 0, 0}, "Nguyen Van A", 1},
        {2, 3, {5, 1, 2024}, {0, 0, 0}, "Le Thi B", 1},
        {3, 2, {10, 2, 2024}, {0, 0, 0}, "Tran Van C", 1},
        {4, 7, {20, 2, 2024}, {0, 0, 0}, "Pham Thi D", 1},
        {5, 4, {3, 3, 2024}, {0, 0, 0}, "Nguyen Van E", 1},
        {6, 9, {12, 3, 2024}, {0, 0, 0}, "Le Thi F", 1},
        {7, 6, {18, 4, 2024}, {0, 0, 0}, "Tran Van G", 1},
        {8, 8, {25, 4, 2024}, {0, 0, 0}, "Pham Thi H", 1},
        {9, 10, {1, 5, 2024}, {0, 0, 0}, "Nguyen Van I", 1},
        {10, 5, {7, 5, 2024}, {0, 0, 0}, "Le Thi K", 1}
    };

    int borrowCount = 10;
    int nextBorrowId = 11;

    while (1) {
        printf("\n----------------------MENU----------------------\n");
        printf("1. Them moi sach.\n");
        printf("2. Cap nhap thong tin sach.\n");
        printf("3. Hien thi danh sach.\n");
        printf("4. Xoa thong tin sach.\n");
        printf("5. Tim kiem sach.\n");
        printf("6. Them moi phieu muon.\n");
        printf("7. Tra sach.\n");
        printf("8. Hien thi danh sach phieu muon.\n");
        printf("9. Thoat chuong trinh.\n");
        printf("---------------------------------------------------\n");

        char input[100];
        int choice;

        while (1) {
            printf("Moi ban nhap lua chon: ");
            if (!fgets(input, sizeof(input), stdin)) continue;

            input[strcspn(input, "\n")] = 0;

            int valid = 1;
            for (int i = 0; input[i]; i++) {
                if (!isdigit(input[i])) {
                    valid = 0;
                    break;
                }
            }

            if (!valid || strlen(input) == 0) {
                printf("Lua chon khong hop le. Vui long nhap lai!\n");
                continue;
            }

            choice = atoi(input);
            if (choice < 1 || choice > 9) {
                printf("Lua chon phai tu 1 den 9. Nhap lai!\n");
                continue;
            }

            break;
        }

        switch(choice) {
            case 1:
                insertBook(books, &count, &nextId);
                break;
            case 2:
                updateBook(books, count);
                break;
            case 3:
                displayBooksPaginated(books, count);
                break;
            case 4:
                deleteBook(books, &count, borrows, borrowCount);
                break;
            case 5:
                searchBooks(books, count);
                break;
            case 6:
                addBorrow(borrows, &borrowCount, &nextBorrowId, books, count);
                break;
            case 7:
                returnBook(borrows, &borrowCount, books, count);
                break;
            case 8:
                displayBorrowsPaginated(borrows, borrowCount, books, count);
                break;
            case 9:
            printf("Thoat chuong trinh. Tam biet!\n");
            exit(0);
            break;
            default:{
				  	printf("Lua chon khong hop le.");
				  	}
        }
    }

    return 0;
}

		
		// chuc nang 1: them moi sach
		void insertBook(struct Book books[], int *count, int *nextId) {
    int n;
    printf("Nhap so sach can them: ");
    scanf("%d", &n);

    if (*count + n > 1000) {
        printf("Mang da day, khong the nhap them!\n");
        return;
    }

    getchar();
    for (int i = 0; i < n; i++) {

        struct Book insertBooks;

        insertBooks.bookId = (*nextId)++;
        printf("ID sach: %d\n", insertBooks.bookId);

        
        while (1) {
            printf("Nhap ten sach: ");
            fgets(insertBooks.title, sizeof(insertBooks.title), stdin);
            insertBooks.title[strcspn(insertBooks.title, "\n")] = 0;

            if (strlen(insertBooks.title) == 0) {
                printf("Loi: ten sach khong duoc rong! Nhap lai!\n");
                continue;
            }

           
            int duplicate = 0;
            for (int j = 0; j < *count; j++) {
                if (strcmp(books[j].title, insertBooks.title) == 0) {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate) {
                printf("Loi: ten sach da ton tai! Nhap ten khac!\n");
                continue;
            }

            break; 
        }

        
        while (1) {
            printf("Nhap tac gia: ");
            fgets(insertBooks.author, sizeof(insertBooks.author), stdin);
            insertBooks.author[strcspn(insertBooks.author, "\n")] = 0;

            if (strlen(insertBooks.author) == 0) {
                printf("Loi: tac gia khong duoc rong! Nhap lai!\n");
            } else {
                break;
            }
        }

                 int validYear = 0;
                 while (!validYear) {
                 printf("Nhap nam xuat ban (>1900): ");
                 if (scanf("%d", &insertBooks.publishYear) != 1) {
                 printf("Loi: vui long nhap so!\n");
                 while (getchar() != '\n'); 
                } else if (insertBooks.publishYear <= 1900 || insertBooks.publishYear > 2025) {
                printf("Nam xuat ban phai >1900 va <=2025!\n");
                while (getchar() != '\n');
                } else {
                validYear = 1;
                while (getchar() != '\n'); 
    }
} 
                int validQty = 0;
                while (!validQty) {
                printf("Nhap so luong (>=0): ");
                if (scanf("%d", &insertBooks.quantity) != 1) {
                printf("Loi: vui long nhap so!\n");
                while (getchar() != '\n');
               } else if (insertBooks.quantity < 0) {
               printf("So luong phai >=0!\n");
               while (getchar() != '\n');
               } else {
               validQty = 1;
               //while (getchar() != '\n');
               
    }
}

      
       
        getchar();

        
        books[*count] = insertBooks;
        (*count)++;

        printf("Da chen thanh cong sach thu %d!\n", i + 1);
    }
}

         // chuc nang 2: cap nhap thong tin sach
      void updateBook(struct Book books[], int count) {
    if (count == 0) {
        printf("Danh sach sach trong!\n");
        return;
    }

    int id;
    printf("Nhap ID sach can cap nhap: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (books[i].bookId == id) {
            found = 1;
            printf("\n--- Cap nhap thong tin cho sach ID %d ---\n", id);

            getchar(); 

           //tao bien tam de tranh ghi de truc tiep 
            char tempTitle[50];
            do {
                printf("Nhap tieu de moi: ");
                fgets(tempTitle, sizeof(tempTitle), stdin);
                tempTitle[strcspn(tempTitle, "\n")] = 0;
            // kiem tra trung tieu de voi sach khac
                int duplicate = 0;
                for (int j = 0; j < count; j++) {
                    if (j != i && strcmp(books[j].title, tempTitle) == 0) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate) {
                    printf("Tieu de da ton tai! Nhap lai.\n");
                } else if (strlen(tempTitle) == 0) {
                    printf("Tieu de khong duoc de trong!\n");
                } else {
                    strcpy(books[i].title, tempTitle);
                    break;
                }
            } while (1);

            
            do {
                printf("Nhap tac gia moi: ");
                fgets(books[i].author, sizeof(books[i].author), stdin);
                books[i].author[strcspn(books[i].author, "\n")] = 0;
                if (strlen(books[i].author) == 0) {
                    printf("Tac gia khong duoc de trong!\n");
                } else {
                    break;
                }
            } while (1);

            
            do {
                printf("Nhap nam xuat ban moi (>1900,so nguyen): ");
                scanf("%d", &books[i].publishYear);
            } while (books[i].publishYear <= 1900);

            
            do {
                printf("Nhap so luong moi (>=0): ");
                scanf("%d", &books[i].quantity);
            } while (books[i].quantity < 0);

            printf("\nCap nhap thanh cong!\n");
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay sach voi ID %d\n", id);
    }
} 
    // chuc nang 4 : xoa sach
      void deleteBook(struct Book books[], int *count, struct Borrow borrows[], int borrowCount){
        if (*count == 0) {
        	printf("Danh sach sach trong!\n");
        	return;
        }
        int id; 
        printf("Nhap ID sach can xoa: ");
        scanf("%d", &id);
          int foundIndex = -1;
          for ( int i = 0; i < *count; i++) {
          	if( books[i].bookId ==id) {
          		foundIndex = i;
          		break;
          	}
        }
        if (foundIndex == -1) {
        	printf("Khong tim thay sach voi ID %d\n",id);
        	return;
        	}
        	for ( int i = 0; i < borrowCount;i++) {
        		if ( borrows[i].bookId == id && borrows[i].status == 1) {
        			printf("Khong the xoa sach vi co nguoi dang muon!\n");
		            return;
		            }
		        }
		    for ( int i = foundIndex; i < *count - 1; i++) {
		    	books[i] = books[i + 1];
		    	}
		    	(*count)--;
		    	printf("Xoa sach ID %d thanh cong!\n",id);
		    	}
		    		//chuc nang 3: hien thi danh sach co phan trang
		    	void displayBooksPaginated(struct Book books[], int count) {
		    		if(count == 0) {
		    			printf("Danh sach sach trong!\n");
		    			return;
		    			}
		    			int booksPerPage = 10;
		    			int totalPages = (count + booksPerPage - 1) / booksPerPage;
		    			int currentPage = 1;
		    			char input[100];
		    			int choicePage;
		    			while (1) {
		    				system("cls");
		    				printf("=============DANH SACH SACH - TRANG %d/%d=============\n",currentPage, totalPages);
		    				int start = (currentPage - 1) * booksPerPage;
		    				int end = start + booksPerPage;
		    				if(end > count) end = count;
		    				printf("%-5s %-25s %-20s %-10s %-5s\n",
                            "ID", "Ten sach", "Tac gia", "Nam XB", "SL");
                            printf("--------------------------------------------------------------------\n");
                            for (int i = start; i < end; i++) {
                            	printf("%-5d %-25s %-20s %-10d %-5d\n",
                                books[i].bookId,
                                books[i].title,
                                books[i].author,
                                books[i].publishYear,
                                books[i].quantity);
                             }

                                printf("\n===== MENU PHAN TRANG =====\n");
                                printf("1. Trang truoc %s\n", (currentPage > 1) ? "" : "(khong kha dung)");
                                printf("2. Thoat ve MENU\n");
                                printf("3. Trang tiep theo %s\n", (currentPage < totalPages) ? "" : "(khong kha dung)");
                            while (1) {
                            	printf("Nhap lua chon(1->3): ");
                            	if(!fgets(input,sizeof(input), stdin))
                            	 continue; 
                            	 input[strcspn(input,"\n")] = 0;
								 if (strlen(input) == 0) {
								 printf("Khong hop le! Nhap lai.\n");
								 continue;
								 }
								 int ok = 1;
								 for (int i = 0; input[i]; i++) {
								 if (!isdigit(input[i]))  {
								 ok = 0;
								 break;
								 }
								}
								if (!ok) {
								printf("Khong hop le! Chi nhap so 1 -> 3.\n");
								continue;
								}
								choicePage = atoi(input);
								if (choicePage < 1 || choicePage > 3) {
								printf("Lua chon phai tu 1 den 3!\n");
								continue;
								}
								break;
								}
								if (choicePage == 1) {
								 if (currentPage > 1)
								  currentPage--;
								  }
								  else if (choicePage == 3) {
								    if (currentPage < totalPages) 
									currentPage++;
									}
									else if (choicePage == 2) {
									return;
									}
								}
							}
							// chuc nang 5: tim kiem sach	
                    void searchBooks(struct Book books[], int count) {
            if (count == 0) {
        printf("Danh sach sach trong!\n");
        return;
    }

    char keyword[50];
    printf("Nhap ten sach can tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    char keyLower[50];
    strcpy(keyLower, keyword);
    for (int k = 0; keyLower[k]; k++) {
        keyLower[k] = tolower(keyLower[k]);
    }

    int found = 0;

    printf("\n==== KET QUA TIM KIEM ====\n");
    printf("%-5s %-25s %-20s %-10s %-5s\n", "ID", "Ten sach", "Tac gia", "Nam XB", "SL");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        char titleLower[50];
        strcpy(titleLower, books[i].title);
        for (int j = 0; titleLower[j]; j++)
            titleLower[j] = tolower(titleLower[j]);

        if (strstr(titleLower, keyLower) != NULL) {
            found = 1;
            printf("%-5d %-25s %-20s %-10d %-5d\n",
                   books[i].bookId,
                   books[i].title,
                   books[i].author,
                   books[i].publishYear,
                   books[i].quantity);
        }
    }

    if (!found) {
        printf("Khong tim thay sach nao phu hop!\n");
    }
}

                		// chuc nang 6: them moi phieu muon
		void addBorrow(struct Borrow borrows[], int *borrowCount, int *nextBorrowId,
               struct Book books[], int bookCount)
{
    if (bookCount == 0) {
        printf("Danh sach sach trong. Khong the tao phieu muon!\n");
        return;
    }

    struct Borrow newBorrow;
    newBorrow.borrowId = (*nextBorrowId)++;
    newBorrow.status = 1;

   
    int validBook = 0;
    do {
        printf("Nhap ma sach muon: ");
        if (scanf("%d", &newBorrow.bookId) != 1) {
            printf("Loi: vui long nhap so nguyen!\n");
            while (getchar() != '\n');
            continue;
        }

        int exists = 0;
        for (int i = 0; i < bookCount; i++) {
            if (books[i].bookId == newBorrow.bookId) {
                exists = 1;
                break;
            }
        }

        if (!exists)
            printf("Khong tim thay sach voi ID nay. Nhap lai.\n");
        else
            validBook = 1;

    } while (!validBook);

    while (getchar() != '\n');
    
    do {
        printf("Nhap ten nguoi muon: ");
        fgets(newBorrow.borrowerName, sizeof(newBorrow.borrowerName), stdin);
        newBorrow.borrowerName[strcspn(newBorrow.borrowerName, "\n")] = 0;

        if (strlen(newBorrow.borrowerName) == 0)
            printf("Ten khong duoc de trong! Nhap lai.\n");
        else
            break;

    } while (1);

  
    do {
        printf("Nhap ngay muon (dd mm yyyy): ");
        if (scanf("%d %d %d",
                  &newBorrow.borrowDate.day,
                  &newBorrow.borrowDate.month,
                  &newBorrow.borrowDate.year) != 3)
        {
            printf("Nhap sai dinh dang. Vui long nhap lai!\n");
            while (getchar() != '\n');
            continue;
        }

        if (!isValidDate(newBorrow.borrowDate.day,
                         newBorrow.borrowDate.month,
                         newBorrow.borrowDate.year))
        {
            printf("Ngay thang nam khong hop le. Nhap lai!\n");
            continue;
        }

        break;
    } while (1);

  
    borrows[*borrowCount] = newBorrow;
    (*borrowCount)++;

    printf("Them moi phieu muon thanh cong! ID phieu muon: %d\n",
           newBorrow.borrowId);
}

   // chuc nang 7: tra sach

	
		void returnBook(struct Borrow borrows[], int *borrowCount) {
    if (*borrowCount == 0) {
        printf("Khong co phieu muon!\n");
        return;
    }

    int id;
    printf("Nhap ID phieu muon can tra: ");
    if (scanf("%d", &id) != 1) {
        printf("Nhap sai!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < *borrowCount; i++) {
        if (borrows[i].borrowId == id) {

            if (borrows[i].status == 0) {
                printf("Phieu da duoc tra roi.\n");
                return;
            }

            while (1) {
                printf("Nhap ngay tra (dd mm yyyy): ");
                if (scanf("%d %d %d", 
                    &borrows[i].borrowReturn.day, 
                    &borrows[i].borrowReturn.month, 
                    &borrows[i].borrowReturn.year) != 3) 
                {
                    printf("Nhap sai dinh dang. Nhap lai.\n");
                    while (getchar() != '\n');
                    continue;
                }

                
                if (!isValidDate(borrows[i].borrowReturn.day,
                                 borrows[i].borrowReturn.month,
                                 borrows[i].borrowReturn.year)) 
                {
                    printf("Ngay thang khong hop le! Nhap lai.\n");
                    continue;
                }

                break;
            }

            borrows[i].status = 0;
            printf("Tra sach thanh cong cho phieu ID %d\n", id);
            return;
        }
    }

    printf("Khong tim thay phieu muon voi ID %d\n", id);
}
						
// chuc nang 8 : phan trang sach cho muon
                     void displayBorrowsPaginated(struct Borrow borrows[], int borrowCount, struct Book books[], int bookCount) {
    if (borrowCount == 0) {
        printf("Danh sach phieu muon trong!\n");
        return;
    }

    int perPage = 10;
    int totalPages = (borrowCount + perPage - 1) / perPage;
    int currentPage = 1;
    char input[100];
    int choose;

    while (1) {
        int start = (currentPage - 1) * perPage;
        int end = start + perPage;
        if (end > borrowCount) end = borrowCount;

        printf("\n===== DANH SACH PHIEU MUON - TRANG %d/%d =====\n", currentPage, totalPages);
        printf("%-5s %-7s %-12s %-12s %-20s %-12s\n",
               "ID", "BookID", "BorrowDate", "ReturnDate", "Borrower", "Status");

        for (int i = start; i < end; i++) {
            char bd[12], rd[12];

            snprintf(bd, sizeof(bd), "%02d/%02d/%04d",
                     borrows[i].borrowDate.day,
                     borrows[i].borrowDate.month,
                     borrows[i].borrowDate.year);

            if (borrows[i].borrowReturn.year == 0)
                strcpy(rd, "--/--/----");
            else
                snprintf(rd, sizeof(rd), "%02d/%02d/%04d",
                         borrows[i].borrowReturn.day,
                         borrows[i].borrowReturn.month,
                         borrows[i].borrowReturn.year);

            printf("%-5d %-7d %-12s %-12s %-20s %-12s\n",
                   borrows[i].borrowId,
                   borrows[i].bookId,
                   bd,
                   rd,
                   borrows[i].borrowerName,
                   borrows[i].status == 1 ? "dang muon" : "da tra");
        }

        printf("\n1 - Xem trang truoc");
        printf("\n2 - Quay lai menu");
        printf("\n3 - Xem trang ke tiep\n");

        while (1) {
            printf("choose: ");
            if (!fgets(input, sizeof(input), stdin))
                continue;

            input[strcspn(input, "\n")] = 0;

            int valid = 1;
            for (int i = 0; input[i]; i++) {
                if (!isdigit(input[i])) {
                    valid = 0;
                    break;
                }
            }

            if (!valid) {
                printf("Loi: vui long nhap so nguyen!\n");
                continue;
            }

            choose = atoi(input);

            if (choose < 1 || choose > 3) {
                printf("Loi: chi duoc nhap 1, 2 hoac 3!\n");
                continue;
            }

            break;
        }

        if (choose == 1) {
            if (currentPage > 1) currentPage--;
            else printf("Khong co trang truoc!\n");
        }
        else if (choose == 2) {
            return;
        }
        else if (choose == 3) {
            if (currentPage < totalPages) currentPage++;
            else printf("Khong co trang ke tiep!\n");
        }
    }
}

