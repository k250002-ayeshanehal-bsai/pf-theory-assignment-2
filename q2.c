#include <stdio.h>
#include <string.h>

#define maxnamelen 50
#define maxcnicnum 40
#define maxproductnum 4
#define maxcartitems 20

// function for taking customer information
void inputcustomerinformation(char name[], char cnic[]) {
    printf("Please enter your name:\n");
    scanf(" %[^\n]", name);

    printf("Please enter your CNIC number:\n");
    scanf(" %[^\n]", cnic);

    printf("Your info has been successfully taken!\n");
}

// function for displaying inventory
void displayinventory(int productcode[], int quantityinstock[], float priceperproduct[], int len) {
    printf("\n%-10s %-15s %-15s\n", "Code", "Quantity", "Price");
    for (int i = 0; i < len; i++) {
        printf("%-10d %-15d %-15.2f\n", productcode[i], quantityinstock[i], priceperproduct[i]);
    }
}

// finding the index of the product by its code
int findingproductindex(int productcode[], int len, int code) {
    for (int i = 0; i < len; i++) {
        if (productcode[i] == code) {
            return i;
        }
    }
    return -1; // product not found
}

// adding item to cart and updating inventory
void additemtocart(int productcode[], int quantityinstock[], float priceperproduct[],
                   int codeofcart[], int quantityofcart[], int *cartcounter, int len) {

    int code, quantity;
    printf("Enter the product code:\n");
    scanf("%d", &code);

    int indexgenerated = findingproductindex(productcode, len, code);
    if (indexgenerated == -1) {
        printf("The product is not found via its code.\n");
        return;
    }

    printf("Enter the quantity to purchase:\n");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Invalid quantity.\n");
        return;
    }

    if (quantity > quantityinstock[indexgenerated]) {
        printf("Not enough stock! Available: %d\n", quantityinstock[indexgenerated]);
        return;
    }

    codeofcart[*cartcounter] = code;
    quantityofcart[*cartcounter] = quantity;
    (*cartcounter)++;

    quantityinstock[indexgenerated] -= quantity;

    printf("Your item has been successfully added to the cart!\n");
}

// function for displaying total bill and applying discount
void displaytotalbill(int codeofcart[], int quantityofcart[], float priceperproduct[], int cartcounter,
                      int productcode[], char promocode[]) {
    float totalamount = 0.0;

    for (int i = 0; i < cartcounter; i++) {
        int indexgenerated = findingproductindex(productcode, maxproductnum, codeofcart[i]);
        totalamount += priceperproduct[indexgenerated] * quantityofcart[i];
    }

    printf("Do you have a promocode?\n");
    printf("Enter Eid2025 for a 25 percent discount on your bill.\n");
    scanf("%s", promocode);

    if (strcmp(promocode, "Eid2025") == 0) {
        float promodiscount = totalamount * 0.25;
        totalamount -= promodiscount;
        printf("Promocode applied! You saved %.2f\n", promodiscount);
    } else {
        printf("No discount applied.\n");
    }

    printf("The total bill is: %.2f\n", totalamount);
}

// function for showing the invoice
void showinvoice(char name[], char cnic[], int codeofcart[], int quantityofcart[],
                 float priceperproduct[], int cartcounter, int productcode[], char promocode[]) {

    float total = 0.0, discount = 0.0;

    printf("\n--------- INVOICE DETAILS ----------\n");
    printf("Customer Name : %s\n", name);
    printf("Customer CNIC : %s\n", cnic);
    printf("------------------------------------\n");
    printf("%-15s %-15s %-15s\n", "Code", "Quantity", "Subtotal");

    for (int i = 0; i < cartcounter; i++) {
        int indexgenerated = findingproductindex(productcode, maxproductnum, codeofcart[i]);
        float subtotal = priceperproduct[indexgenerated] * quantityofcart[i];
        total += subtotal;
        printf("%-15d %-15d %-15.2f\n", codeofcart[i], quantityofcart[i], subtotal);
    }

    if (strcmp(promocode, "Eid2025") == 0) {
        discount = 0.25 * total;
        total -= discount;
        printf("\nDiscount applied: 25%% (%.2f)\n", discount);
    }

    printf("Final Total: %.2f\n", total);
    printf("------------------------------------\n");
}

int main() {
    char name[maxnamelen];
    char cnic[maxcnicnum];

    int productcode[maxproductnum] = {1, 2, 3, 4};
    int quantityinstock[maxproductnum] = {50, 10, 20, 8};
    float priceperproduct[maxproductnum] = {100.0, 200.0, 300.0, 150.0};

    int codeofcart[maxcartitems];
    int quantityofcart[maxcartitems];
    int cartcounter = 0;

    char promocode[30] = "";
    int userchoice;

    while (1) {
        printf("\n--------- Welcome to the Supermarket Billing System ---------\n");
        printf("Enter 1 for taking your customer information.\n");
        printf("Enter 2 for displaying product inventory.\n");
        printf("Enter 3 for adding item to cart (and updating inventory).\n");
        printf("Enter 4 for displaying total bill.\n");
        printf("Enter 5 for displaying final invoice.\n");
        printf("Enter 6 for exiting the system.\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &userchoice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (userchoice) {
            case 1:
                inputcustomerinformation(name, cnic);
                break;
            case 2:
                displayinventory(productcode, quantityinstock, priceperproduct, maxproductnum);
                break;
            case 3:
                additemtocart(productcode, quantityinstock, priceperproduct, codeofcart, quantityofcart, &cartcounter, maxproductnum);
                break;
            case 4:
                displaytotalbill(codeofcart, quantityofcart, priceperproduct, cartcounter, productcode, promocode);
                break;
            case 5:
                showinvoice(name, cnic, codeofcart, quantityofcart, priceperproduct, cartcounter, productcode, promocode);
                break;
            case 6:
                printf("--- Exiting the system. Thank you! ---\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

