#include <stdio.h>
#include <string.h>

#define maxbooks 100
#define maxtitlelen 50


int findPreExistingisbnbook(int isbns[], int count, int isbn) {
    for (int i = 0; i < count; i++) {
        if (isbns[i] == isbn) { 
            return i; 
        }
    }
    return -1; 
}


void addNewBook(int isbns[], char titles[][maxtitlelen], float prices[], int quantities[], int *count) {
    if (*count >= maxbooks) { 
        printf("The inventory is full, cannot add more books!\n");
        return;
    }

    int isbn;
    printf("Enter the ISBN of the book you want to add to the inventory:\n");
    scanf("%d", &isbn);

    if (findPreExistingisbnbook(isbns, *count, isbn) != -1) {
        printf("The book with this ISBN number already exists in the system and inventory.\n");
        return;
    }

    isbns[*count] = isbn; // 

    printf("Please enter the title of the book you want to add to the system and inventory:\n");
    scanf(" %[^\n]", titles[*count]); // 

    printf("Please enter the price of the book you want to add to the system and inventory:\n");
    scanf("%f", &prices[*count]);

    printf("Please enter the quantity of the book you want to add to the system and inventory:\n");
    scanf("%d", &quantities[*count]);

    (*count)++; // 

    printf("This book is successfully added to the inventory and system!\n");
}

// Function for processing sales
void processSales(int isbns[], char titles[][maxtitlelen], float prices[], int quantities[], int *count) {
    if (*count == 0) {
        printf("There are no books in the inventory!\n");
        return;
    }

    int isbn, soldnum;
    printf("Enter the ISBN of the book:\n");
    scanf("%d", &isbn);

    int counter = findPreExistingisbnbook(isbns, *count, isbn);

    if (counter == -1) {
        printf("The book with this ISBN was not found in the inventory.\n");
        return;
    }

    printf("The book found is '%s' and its available copies are %d\n", titles[counter], quantities[counter]);
    
    printf("Enter the number of books sold with this ISBN:\n");
    scanf("%d", &soldnum);

    if (soldnum <= 0) {
        printf("Invalid number of books sold.\n");
        return;
    }
    if (soldnum > quantities[counter]) {
        printf("Not enough stock, the available books are %d.\n", quantities[counter]);
        return;
    }

    quantities[counter] -= soldnum; 

    printf("Sale done! New quantity of this particular book is %d\n", quantities[counter]);
}

// Function to generate low stock report
void generatelowstockreport(int isbns[], char titles[][maxtitlelen], float prices[], int quantities[], int count) {
    int found = 0;
    printf("\n===== Low Stock Report (Quantity of book < 5) =====\n");
    printf("%-10s %-40s %-10s %-10s\n", "ISBN", "Title", "Price", "Qty");

    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("%-10d %-40s %-10.2f %-10d\n", isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("All books have sufficient stock.\n");
    }
}

int main() {
    int isbns[maxbooks];
    char titles[maxbooks][maxtitlelen];
    float prices[maxbooks];
    int quantities[maxbooks];
    int bookscount = 0;
    int processchoice;

    while (1) { 
        
        printf("\n---- Welcome to the Liberty Books Command Line Application ----\n");
        printf("Please enter 1 to Add a new Book.\n");
        printf("Please enter 2 to Process a Sale.\n");
        printf("Please enter 3 to Generate a Low Stock Report.\n");
        printf("Please enter 4 to Exit the Command Line Application.\n");

        printf("Now, enter your choice: ");
        if (scanf("%d", &processchoice) != 1) {
            printf("Invalid input! Please enter a number between 1–4.\n");
            while (getchar() != '\n');  
            continue; 
        }

        switch (processchoice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &bookscount);
                break;

            case 2:
                processSales(isbns, titles, prices, quantities, &bookscount);
                break;

            case 3:
                generatelowstockreport(isbns, titles, prices, quantities, bookscount);
                break;

            case 4:
                printf("--- The program is being ended! ---\n");
                return 0; // 

            default:
                printf("--- Invalid process choice entered, try again! ---\n");
                break;
        }
    }
}
