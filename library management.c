#include <stdio.h>
#include <string.h>
#define MAX 50

struct Book { int id, available, memberId; char title[50], author[50]; };
struct Member { int id; char name[50]; };
union Search { int id; char title[50]; };

struct Book b[MAX];
struct Member m[MAX];
int nb=0, nm=0;

int findBook(int id)
{
    for(int i=0;i<nb;i++)
        if(b[i].id==id) return i;
    return -1;
}
int findMember(int id)
{
    for(int i=0;i<nm;i++)
        if(m[i].id==id) return i;
    return -1;
}
void addBook() {
    printf("Book ID: ");
    scanf("%d",&b[nb].id);
    if(nb==MAX || findBook(b[nb].id)!=-1) { printf("Invalid ID\n"); return; }
    printf("Title: "); scanf(" %49[^\n]",b[nb].title);
    printf("Author: "); scanf(" %49[^\n]",b[nb].author);
    b[nb].available=1; b[nb].memberId=0; nb++;
    printf("Book added!\n");
}
void showBooks() {
    for(int i=0;i<nb;i++)
        printf("%d %s %s %s\n",b[i].id,b[i].title,b[i].author,b[i].available?"Available":"Issued");
}
void searchBook() {
    union Search s; int ch                      ,p=-1;
    printf("1.ID  2.Title: "); scanf("%d",&ch);
    if(ch==1) { scanf("%d",&s.id); p=findBook(s.id); }
    else if(ch==2) {
        scanf(" %49[^\n]",s.title);
        for(int i=0;i<nb;i++) if(strcmp(b[i].title,s.title)==0) p=i;
    }
    if(p!=-1) printf("%s by %s\n",b[p].title,b[p].author);
    else printf("Book not found\n");
}
void addMember() {
    printf("Member ID: "); scanf("%d",&m[nm].id);
    if(nm==MAX || findMember(m[nm].id)!=-1) { printf("Invalid ID\n"); return; }
    printf("Name: "); scanf(" %49[^\n]",m[nm].name);
    nm++; printf("Member added!\n");
}
void showMembers() {
    for(int i=0;i<nm;i++) printf("%d %s\n",m[i].id,m[i].name);
}
void issueBook() {
    int id,mid,p,q;
    printf("Book ID: "); scanf("%d",&id); p=findBook(id);
    if(p==-1 || !b[p].available) { printf("Book unavailable\n"); return; }
    printf("Member ID: "); scanf("%d",&mid); q=findMember(mid);
    if(q==-1) { printf("Member not found\n");
        printf("Please add the member to the records first, then issue the book.\n");return; }
    b[p].available=0; b[p].memberId=mid;
    printf("Book issued to %s\n",m[q].name);
}
void returnBook() {
    int id,p;
    printf("Book ID: "); scanf("%d",&id); p=findBook(id);
    if(p==-1 || b[p].available) { printf("Invalid return\n"); return; }
    b[p].available=1; b[p].memberId=0;
    printf("Book returned!\n");
}
void showIssued() {
    int count =0;
    for(int i=0;i<nb;i++){
        if(!b[i].available) {
        int q=findMember(b[i].memberId);
        printf("%s issued to %s\n",b[i].title,m[q].name);
        count++;
    }
}
if (count==0){
    printf("No books are currently issued.\n");
}
}
void countBooks() {
    int a=0;
    for(int i=0;i<nb;i++) if(b[i].available) a++;
    printf("Total: %d Available: %d Issued: %d\n",nb,a,nb-a);
}
int main() {
    int ch;
    do {
        printf("\n--- LIBRARY MANAGEMENT ---\n");
        printf("1.Add Book  2.Display Books  3.Search Book\n");
        printf("4.Add Member  5.Display Members  6.Issue Book\n");
        printf("7.Return Book  8.Show Issued  9.Book Count  10.Exit\n");
        printf("Enter choice: "); scanf("%d",&ch);
        switch(ch) {
            case 1:addBook(); break;
            case 2:showBooks(); break;
            case 3:searchBook(); break;
            case 4:addMember(); break;
            case 5:showMembers(); break;
            case 6:issueBook(); break;
            case 7:returnBook(); break;
            case 8:showIssued(); break;
            case 9:countBooks(); break;
            case 10:printf("Thank you!\n"); break;
            default:printf("Invalid choice\n");
        }
    } while(ch!=10);
    return 0;
}
