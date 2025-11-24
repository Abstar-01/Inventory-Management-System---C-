#include <iostream>
#include
using namespace std;

// Add Stock quatity(Increasing Number of items in stock)
// Key to Focus
    // Adding Stock (adding New Stock)- items already in stock
    // Removing Stock(Decreasing Number of Stock items)
    // Update Stock
    // Request Stock
    // Checking on Stock Status
    // Canceling Stock (Delete Stock)
    // Diplaying Stock Quantity
        // Displaying All Stock items
        // Displaying Stock items per their Category
        // Displaying Stock items per their Item
struct Stock {
    Categories::Item *ItemID= nullptr;
    int StockQuantity;
    Stock *nextStock = nullptr;
    Stock *prevStock = nullptr;
    Stock(Categories::Item *ItemID, int StockQuantity){
        this->ItemID = ItemID;
        this->StockQuantity = StockQuantity;
    }
    
}; Stock *head = nullptr;

// Stock CreateStock(Categories::Item *item, int quantity) {
//     Stock *newStock = new Stock(item, quantity);
//     if (head == nullptr) {
//         head = newStock;
//     } else {
//         newStock->nextStock = head;
//         head->prevStock = newStock;
//         head = newStock;
//     }
// }
void AddStock(Categories::Item *item, int quantity) {
    Stock *current = head;
    while (current != nullptr) {
        if (current->ItemID == item) {
            current->StockQuantity += quantity;
            return;
        }
        current = current->nextStock;
    }
    // If an item is not found, create a new Stock node and add it to the list
    Stock *newStock = new Stock(item, quantity);
    if (head == nullptr) {
        head = newStock;
    } else {
        newStock->nextStock = head;
        head->prevStock = newStock;
        head = newStock;
    }
}
void RemoveStock(Categories::Item *item) {
    Stock *current = head;
    while (current != nullptr) {
        if (current->ItemID == item) {
            // Case 1: Removing the head node
            if (current == head) {
                head = current->nextStock;
                if (head != nullptr) {
                    head->prevStock = nullptr;
                }
            }
            // Case 2: Removing a middle node
            else if (current->prevStock && current->nextStock != nullptr) {
                current->prevStock->nextStock = current->nextStock;
                current->nextStock->prevStock = current->prevStock;
            }
            // Case 3: Removing the tail node
            else if (current->nextStock == nullptr) {
                current->prevStock->nextStock = nullptr;
            }
            delete current;
            cout << "Stock removed successfully." << endl;
            return;
        }
        current = current->nextStock;
    }
}
// Updating Stock (Updating the quantity of items in stock)
void UpdateStock(Categories::Item *item, int quantity) {
    Stock *current = head;
    while (current != nullptr) {
        if (current->ItemID == item) {
            current->StockQuantity = quantity;
            return;
        }
        current = current->nextStock;
    }
    cout << "Item not found in stock." << endl;
    system("cls");
}
// Requesting Stock (Decreasing the quantity of items in stock)
void RequestStock(Categories::Item *item, int quantity) {
    Stock *current = head;
    while (current != nullptr) {
        if (current->ItemID == item) {
            if (current->StockQuantity >= quantity) {
                current->StockQuantity -= quantity;
                cout << "Stock requested successfully." << endl;
            } else {
                cout << "Not enough stock available." << endl;
            }
            return;
        }
        current = current->nextStock;
    }
    cout << "Item not found in stock." << endl;
}
//Displaying All Stock items
void DisplayStock() {
    Stock *current = head;
    while (current != nullptr) {
        cout << "Item ID: " << current->ItemID->ID << ", Quantity: " << current->StockQuantity << endl;
        current = current->nextStock;
    }
}
// Displaying Stock items per their Category
void DisplayStockByCategory(Categories *CategoriesHead) {
    if (head == nullptr) {
        cout << "No stock available." << endl;
        return;
    }
    Categories *temp = CategoriesHead;
    do {
        cout << "Category: " << temp->CategoryName << endl;
        Stock *current = head;
        while (current != nullptr) {
            if (current->ItemID->CategoryName == temp->CategoryName) {
                cout << "Item ID: " << current->ItemID->ID << ", Quantity: " << current->StockQuantity << endl;
            }
            current = current->nextStock;
        }
        temp = temp->nextCategory;
    } while (temp != CategoriesHead);
}
// Displaying Stock items per their Item
void DisplayStockByItem(Categories *CategoriesHead) {
    if (head == nullptr) {
        cout << "No stock available." << endl;
        return;
    }
    Categories *temp = CategoriesHead;
    do {
        Stock *current = head;
        while (current != nullptr) {
            if (current->ItemID->CategoryName == temp->CategoryName) {
                cout << "Item ID: " << current->ItemID->ID << ", Quantity: " << current->StockQuantity << endl;
            }
            current = current->nextStock;
        }
        temp = temp->nextCategory;
    } while (temp != CategoriesHead);
}
// Canceling Stock (Delete the whole Stock)
void CancelStock() {
    Stock *current = head;
    while (current != nullptr) {
        Stock *temp = current;
        current = current->nextStock;
        delete temp;
    }
    head = nullptr;
    cout << "All stock canceled successfully." << endl;
}
