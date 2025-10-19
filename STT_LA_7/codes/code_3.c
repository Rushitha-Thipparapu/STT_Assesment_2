#include <stdio.h>
#include <string.h>

#define max_books 50
#define max_members 20
#define max_title 50
#define max_name 30

int main() {
    char book_titles[max_books][max_title];
    int book_ids[max_books];
    int book_copies[max_books];
    int total_books = 0;

    char member_names[max_members][max_name];
    int member_ids[max_members];
    int borrowed_books[max_members];
    int total_members = 0;

    int choice;
    int i, j;
    int temp_id;
    char temp_title[max_title];
    char temp_name[max_name];

    while(1) {
        printf("\n=== library management menu ===\n");
        printf("1. add book\n");
        printf("2. show all books\n");
        printf("3. add member\n");
        printf("4. show all members\n");
        printf("5. borrow book\n");
        printf("6. return book\n");
        printf("7. search book\n");
        printf("8. search member\n");
        printf("9. sort books by copies\n");
        printf("10. sort members by id\n");
        printf("11. exit\n");
        printf("enter choice: ");
        scanf("%d", &choice);

        if(choice == 1) {
            if(total_books >= max_books) {
                printf("book limit reached\n");
                continue;
            }
            printf("enter book id: ");
            scanf("%d", &temp_id);
            int exists = 0;
            for(i = 0; i < total_books; i++) {
                if(book_ids[i] == temp_id) {
                    exists = 1;
                    break;
                }
            }
            if(exists) {
                printf("book already exists\n");
                continue;
            }
            printf("enter book title: ");
            scanf(" %[^\n]s", temp_title);
            printf("enter copies: ");
            scanf("%d", &book_copies[total_books]);
            book_ids[total_books] = temp_id;
            strcpy(book_titles[total_books], temp_title);
            total_books++;
            printf("book added\n");
        }
        else if(choice == 2) {
            if(total_books == 0) {
                printf("no books\n");
                continue;
            }
            printf("id\ttitle\tcopies\n");
            for(i = 0; i < total_books; i++) {
                printf("%d\t%s\t%d\n", book_ids[i], book_titles[i], book_copies[i]);
            }
        }
        else if(choice == 3) {
            if(total_members >= max_members) {
                printf("member limit reached\n");
                continue;
            }
            printf("enter member id: ");
            scanf("%d", &temp_id);
            int exists = 0;
            for(i = 0; i < total_members; i++) {
                if(member_ids[i] == temp_id) {
                    exists = 1;
                    break;
                }
            }
            if(exists) {
                printf("member already exists\n");
                continue;
            }
            printf("enter member name: ");
            scanf(" %[^\n]s", temp_name);
            member_ids[total_members] = temp_id;
            strcpy(member_names[total_members], temp_name);
            borrowed_books[total_members] = 0;
            total_members++;
            printf("member added\n");
        }
        else if(choice == 4) {
            if(total_members == 0) {
                printf("no members\n");
                continue;
            }
            printf("id\tname\tborrowed\n");
            for(i = 0; i < total_members; i++) {
                printf("%d\t%s\t%d\n", member_ids[i], member_names[i], borrowed_books[i]);
            }
        }
        else if(choice == 5) {
            if(total_books == 0 || total_members == 0) {
                printf("no books or members\n");
                continue;
            }
            int m_id, b_id;
            int member_index = -1;
            int book_index = -1;
            printf("enter member id: ");
            scanf("%d", &m_id);
            printf("enter book id: ");
            scanf("%d", &b_id);
            for(i = 0; i < total_members; i++) {
                if(member_ids[i] == m_id) {
                    member_index = i;
                    break;
                }
            }
            for(i = 0; i < total_books; i++) {
                if(book_ids[i] == b_id) {
                    book_index = i;
                    break;
                }
            }
            if(member_index == -1 || book_index == -1) {
                printf("member or book not found\n");
                continue;
            }
            if(book_copies[book_index] <= 0) {
                printf("no copies available\n");
                continue;
            }
            borrowed_books[member_index]++;
            book_copies[book_index]--;
            printf("book borrowed\n");
        }
        else if(choice == 6) {
            if(total_books == 0 || total_members == 0) {
                printf("no books or members\n");
                continue;
            }
            int m_id, b_id;
            int member_index = -1;
            int book_index = -1;
            printf("enter member id: ");
            scanf("%d", &m_id);
            printf("enter book id: ");
            scanf("%d", &b_id);
            for(i = 0; i < total_members; i++) {
                if(member_ids[i] == m_id) {
                    member_index = i;
                    break;
                }
            }
            for(i = 0; i < total_books; i++) {
                if(book_ids[i] == b_id) {
                    book_index = i;
                    break;
                }
            }
            if(member_index == -1 || book_index == -1) {
                printf("member or book not found\n");
                continue;
            }
            if(borrowed_books[member_index] <= 0) {
                printf("member has no borrowed books\n");
                continue;
            }
            borrowed_books[member_index]--;
            book_copies[book_index]++;
            printf("book returned\n");
        }
        else if(choice == 7) {
            int b_id;
            int found = 0;
            printf("enter book id to search: ");
            scanf("%d", &b_id);
            for(i = 0; i < total_books; i++) {
                if(book_ids[i] == b_id) {
                    printf("found: %s, copies: %d\n", book_titles[i], book_copies[i]);
                    found = 1;
                    break;
                }
            }
            if(!found) printf("book not found\n");
        }
        else if(choice == 8) {
            int m_id;
            int found = 0;
            printf("enter member id to search: ");
            scanf("%d", &m_id);
            for(i = 0; i < total_members; i++) {
                if(member_ids[i] == m_id) {
                    printf("found: %s, borrowed: %d\n", member_names[i], borrowed_books[i]);
                    found = 1;
                    break;
                }
            }
            if(!found) printf("member not found\n");
        }
        else if(choice == 9) {
            for(i = 0; i < total_books-1; i++) {
                for(j = 0; j < total_books-i-1; j++) {
                    if(book_copies[j] < book_copies[j+1]) {
                        int temp = book_copies[j];
                        book_copies[j] = book_copies[j+1];
                        book_copies[j+1] = temp;

                        int temp_id = book_ids[j];
                        book_ids[j] = book_ids[j+1];
                        book_ids[j+1] = temp_id;

                        char temp_title[max_title];
                        strcpy(temp_title, book_titles[j]);
                        strcpy(book_titles[j], book_titles[j+1]);
                        strcpy(book_titles[j+1], temp_title);
                    }
                }
            }
            printf("books sorted by copies\n");
        }
        else if(choice == 10) {
            for(i = 0; i < total_members-1; i++) {
                for(j = 0; j < total_members-i-1; j++) {
                    if(member_ids[j] > member_ids[j+1]) {
                        int temp = member_ids[j];
                        member_ids[j] = member_ids[j+1];
                        member_ids[j+1] = temp;

                        char temp_name[max_name];
                        strcpy(temp_name, member_names[j]);
                        strcpy(member_names[j], member_names[j+1]);
                        strcpy(member_names[j+1], temp_name);

                        int temp_borrowed = borrowed_books[j];
                        borrowed_books[j] = borrowed_books[j+1];
                        borrowed_books[j+1] = temp_borrowed;
                    }
                }
            }
            printf("members sorted by id\n");
        }
        else if(choice == 11) {
            printf("exiting program\n");
            break;
        }
        else {
            printf("invalid choice\n");
        }
    }

    return 0;
}
