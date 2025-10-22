//Sara Afaneh 8955232

#include <stdio.h>          // standard input and output operations 
#include <stdlib.h>         // standard library (for rand fucntion)


#define Min_WaterBottle 2
#define Min_Chips 2          // defining the minimum amounts of products in the vending machine 
#define Min_Chocolate 2


int option;   // for admin mode, stores the admin menu choice

float price_WaterBottle = 2.00, price_Chips = 3.50, price_Chocolate = 4.50; // product prices, float because of the decimal values

int qty_WaterBottle = 10, qty_Chips = 10, qty_Chocolate = 10; // product quantities, starting with 10 each

float total_amount = 0.0;     // total sales amount from the vending machine
int admin_password = 0101;   //  admin password (used to access admin mode menu)

void buy_a_product();   // function declerations (to inform the compiler that these functions exist)
void admin_mode();


int main() //main fucntion, where the code starts
{

    int choice; // stores the choice that the user chooses from the main menu 
    while(1){
    printf("===== Welcome to the Vending Machine =====\n"); //prints statements to display the main menu 
    printf("Select A Service\n");
    printf("1. Buy A Product\n2. Admin Mode\n3. Exit\n");
    printf("Please Enter Your Choice:\n");   
    scanf("%d", &choice);        // reads the choice inserted by the user

    if (choice==1)        // if the user selects 1 -> goes to buy_a_product function
        buy_a_product();
    else if (choice==2)   // if the user selects 2 -> goes to admin_mode function
        admin_mode();
    else if (choice==3)
        printf("Goodbye!\n"); // if user selects 3 -> exits code
    else
        printf("Invalid Choice\n"); // if the user types anything else -> invalid choice
    
    if (choice == 3) break;
}
}


void buy_a_product() {   // buy_a_product function 
    int type;           // stores the type of product the user chooses to buy
    float price;        // stores the price of the item
    float paid = 0;    // stores the amount paid by the user
    float coin;       // stores each coin inserted by the user 
    
    printf("==== Products Available ====\n");    // displays the products available in the machine and their prices
    printf("1. Water Bottle | 2.00 AED\n2. Chips | 3.50 AED\n3. Chocolate Bar | 4.50 AED\n");
    printf("Enter Your Choice:\n");
    scanf("%d",&type);  // reads choice entered by the user 

    if (type==1) {                                    //checking which item is chosen by the user and setting its price 
        printf("You Have Chosen Watter Bottle.\n");
        price = price_WaterBottle;
       
        if (qty_WaterBottle <= 0) { printf("Sorry, Water Bottle is out of stock. Please choose different item.\n"); return; } //stops sale if item is out of stock
    }

    else if (type==2) {
        printf("You Have Chosen Chips\n");
        price = price_Chips;
        if (qty_Chips <= 0) { printf("Sorry, Chips is out of stock. Please choose different item.\n"); return; }
    }

    else if(type==3) {
        printf("You Have Chosen Chocolate Bar\n");
        price = price_Chocolate;
        if (qty_Chocolate <= 0) { printf("Sorry, Chocolate Bar is out of stock. Please choose different item.\n"); return; }
    }

    else {
        printf("Invalid Choice \n");  //if the user chooses anything  else -> invalid choice 
        return;     // stops the function
    }


    while (paid < price) {   // while loop that keeps looping until the full amount of coins is inserted by the user
            
        printf("Insert coin. Coins accepted: 0.25AED, 0.50 AED, 1.00 AED\n"); // displaying the coins accepted to the user
        scanf("%f", &coin);   //reads coin inserted by the user
        if (coin == 0.25 || coin == 0.5 || coin == 1) { // of the user inserts either 0.25, 0.5, or 1 dirhams, it executes the below code
            paid += coin;    // adds the new coin inserted to the total amount paid by the user
            printf("Amount remaining: %.2f AED\n", price - paid); // displays the amount remaining for the user to pay after each coin they insert(which is the price of the item - the amount they paid)
        } else { // if they insert any other coin than whats accepted -> invalid 
            printf("Invalid Coin\n");
            printf("Do you want to cancel the purchase? Enter 1 to cancel, 0 to continue: "); //asks the user if they want to cancel the purchase 
            int cancel; //stores cancel choice 
            scanf("%d", &cancel); // reads cancel choice 
            if (cancel == 1) { // if the user chooses 1 -> the transaction gets canceled
                printf("Transaction cancelled. Your change: %.2f AED\n", paid); // gives user their money back 
                return; // ends function
            }
        }
        
    }
    printf("Payment successful! You have bought the product for %.2f AED\n", price);  //displays the product bought by the user with its price 

    total_amount += price; //updates total sales amount amount after each purchase

    if (type == 1)         // reduces the quantity of the product purachased by 1
        qty_WaterBottle--;
    else if (type == 2)
        qty_Chips--;
    else if (type == 3)
        qty_Chocolate--;

    // to stop negative inventory
    if (qty_WaterBottle < 0) qty_WaterBottle = 0;
    if (qty_Chips < 0) qty_Chips = 0;
    if (qty_Chocolate < 0) qty_Chocolate = 0;

    if (qty_WaterBottle <= Min_WaterBottle) {              //checks if the stock is getting low for each product and prints a warning message if it is
        printf("Warning: Water Bottle quantity is low\n");
    }
    if (qty_Chips <= Min_Chips) {
        printf("Warning: Chips quantity is low\n");
    }
    if (qty_Chocolate <= Min_Chocolate) {
        printf("Warning: Chocolate Bar quantity is low\n");
    }

    printf("Thank you for your purchase!\n"); //final message
}

void admin_mode() {       //admin mode function
    int entered_password; //stores password entered by the user
    printf("Enter Admin Password: "); 
    scanf("%i", &entered_password);   //reads password enetered by the user

    if (entered_password != admin_password) { // if the enetered password doesn't match the correct password
        printf("Incorrect Password\n"); //displays: incorrect password
        return; // exits 
        
    } else {  // otherwise if entered password is correct, displays admin mode menu
        
        printf("=====Welcome to Admin Mode=====\n");
        printf("Select an option: \n1. Replenish Products\n2. Change Product Prices\n3. Display The Total Sale Amount\n4. Display The Number of Items of Each Product in the Machine\n0. Exit Admin Mode\n");

        printf("Enter Your Choice:");
        scanf("%d", &option); // reads admin menu option selected by user 
    }

    if(option==1) {         // if the user chooses 1 -> replenish products (adds random quantity from 1-20)
        qty_WaterBottle += (rand()%20 )+1;
        qty_Chips += (rand()%20)+1;
        qty_Chocolate += (rand()%20)+1;
        printf("Quantities Replenished Successfully \n"); //inform the user that the products have been replenished 
    }
    else if(option==2) {     //if user chooses 2 -> asks user to change product prices
        printf("Enter New Water Bottle Price \n");
        scanf("%f", &price_WaterBottle);  // reads new price for watter bottle
        printf("Enter New Chips Price\n");
        scanf("%f", &price_Chips);  // reads new price for chips
        printf("Enter New Chocolate Bar Price \n");
        scanf("%f", &price_Chocolate); //reads new price for chocolate bar
    }
    else if(option==3) {    //if user chooses 3 -> displays the total sales amount 
        printf("The Total Sales Amount is: %.2f AED\n", total_amount);
        int reset;  //stores reset choice 
        printf("Would you like to reset total sales to zero? (yes=1 , no=0)\n");
        scanf("%d", &reset); //reads reset choice 
        if(reset==1){  //resets total sales amount to zero 
            total_amount = 0;
            printf("Total Amount Set to Zero\n");
        }
        else{  // 
            printf("Sales Not Reset\n");
        }
    }
    else if(option==4) { // if user chooses 4 -> displays the vending machine inventory 
        printf("Inventory: Water=%d, Chips=%d, Chocolate=%d\n", qty_WaterBottle, qty_Chips, qty_Chocolate);
    }
}
