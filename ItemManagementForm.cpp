#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Categories{
    string CategoryName;
    Categories *nextCategory = nullptr;
    Categories *prevCategory = nullptr;
    // Item Structure
    struct Item{
        int ID;
        string ItemName, CategoryName;
        string DateOfManufacture, ExpiryDate;
        Item *nextItem = nullptr;
        Item *prevItem = nullptr;
        Categories *CategoriesHead;
        Item(){}
        Item(string ItemName, string CategoryName, string DateOfManufacture, string ExpiryDate){
        }
    };
    Item *itemsHead = nullptr;
    Categories(){}
    Categories(string name) : CategoryName(name), itemsHead(nullptr), nextCategory(nullptr), prevCategory(nullptr) {}
};

bool SearchForCategory(Categories *CategoriesHead, string CategoriesName){
    if(CategoriesHead == nullptr){
        return false;
    }
    Categories *temp = CategoriesHead;
    do{
        if(temp -> CategoryName == CategoriesName){
            return true;
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);
    return false;
}

Categories* AddCategory(Categories *CategoriesHead, string name){
    if(SearchForCategory(CategoriesHead, name)){
        cout << "Category Already Exists" << endl;
        return CategoriesHead;
    }
    
    Categories* newCategory = new Categories(name);
    if(CategoriesHead == nullptr){
        newCategory->nextCategory = newCategory;
        newCategory->prevCategory = newCategory;
        return newCategory;
    }
    
    Categories *temp = CategoriesHead;
    while(temp->nextCategory != CategoriesHead){
        temp = temp->nextCategory;
    }
    
    temp->nextCategory = newCategory;
    newCategory->prevCategory = temp;
    newCategory->nextCategory = CategoriesHead;
    CategoriesHead->prevCategory = newCategory;
    return CategoriesHead;
}

Categories* RemoveCategory(Categories *CategoriesHead, string name){
    if(CategoriesHead == nullptr){
        cout << "Catergory List is Empty" << endl;
        return nullptr;
    }
    Categories *temp = CategoriesHead;
    bool CategoryFound = false;
    do{
        if(temp -> CategoryName == name){
            CategoryFound = true;
            break;
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);

    if(CategoryFound){
        if(temp->nextCategory == temp){
            delete temp;
            return nullptr;
        }
        temp->nextCategory->prevCategory = temp->prevCategory;
        temp->prevCategory->nextCategory = temp->nextCategory;
        if(temp == CategoriesHead){
            CategoriesHead = temp->nextCategory;
        }
        delete temp;
    }else{
        cout << "Category Not Found" << endl;
    }
    return CategoriesHead;
}

void DisplayCategories(Categories *CategoriesHead){
    if(CategoriesHead == nullptr){
        cout << "No categories available." << endl;
        return;
    }
    
    Categories *temp = CategoriesHead;
    int count = 1;
    do{
        cout << "Category " << count << ": " << temp->CategoryName << endl;
        temp = temp->nextCategory;
        count++;
    }while(temp != CategoriesHead);
}

void ModifyCategory(Categories *CategoriesHead, string name){
    if(CategoriesHead == nullptr){
        cout << "Category List is Empty" << endl;
    }

    Categories *temp = CategoriesHead;
    bool CategoryNotFound = true;
    do{
        if(temp->CategoryName == name){
            string newName;
            cout << "Enter in the new name of the category :";
            getline(cin, newName);
            temp->CategoryName = newName;
            CategoryNotFound = false;
            break;
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);
    
    if(CategoryNotFound){
        cout << "Category Name Is Not Found" << endl;
    }
}

Categories::Item* AddItemDetails(Categories *&CategoriesHead){
    string ItemName, CategoryName, DateOfManufacture, ExpiryDate;
    cout << "\n\nAdding Item Detals\n" << endl;
    cout << "Enter in the ItemName: ";
    getline(cin, ItemName);
    system("cls");
    
    do{
        cout << "\n\nAdding Item Detals\n" << endl;
        DisplayCategories(CategoriesHead);
        cout << endl;
        cout << "Enter in the Item CategoryName: ";
        getline(cin, CategoryName);
        if(SearchForCategory(CategoriesHead, CategoryName)){
            system("cls");
            break;
        }else{
            cout << "ERROR !! Category Has Not Been Found" << endl;
        }
        system("cls");
    }while(true);

    cout << "\n\nAdding Item Detals\n" << endl;
    cout << "Enter the Date of Item Manufacturing: ";
    getline(cin, DateOfManufacture);
    cout << "\nEnter the Items ExpiryDate: ";
    getline(cin, ExpiryDate);
    system("cls");

    Categories::Item *item = new Categories::Item();

    cout << "\n\nAdding Item Detals\n" << endl;
    cout << "Item Name : " << ItemName << endl;
    item->ItemName = ItemName;

    cout << "Category Name : " << CategoryName << endl;
    item->CategoryName = CategoryName;
    
    cout << "Date of Manufacturing : " << DateOfManufacture << endl;
    item->DateOfManufacture = DateOfManufacture;
    
    cout << "Expiry Date : " << ExpiryDate << endl;
    item->ExpiryDate = ExpiryDate;

    return item;
}

void AddingItem(Categories *&CategoriesHead){
    if(CategoriesHead == nullptr){
        cout << "There no Existing Categories In Store, Please Create a New Category" << endl;
        cout << "Enter in a Category Name: ";
        string CategoryName;
        getline(cin,CategoryName);
        CategoriesHead = AddCategory(CategoriesHead, CategoryName);
    }
    Categories::Item *item = AddItemDetails(CategoriesHead);
    Categories *temp = CategoriesHead;
    do{
        if(temp->CategoryName == item->CategoryName){
            break;
        }
        temp = temp->nextCategory;
    }while(temp != CategoriesHead);
    
    if(temp->itemsHead == nullptr){
        temp->itemsHead = item;
        item->CategoriesHead = temp;
        item->nextItem = item->prevItem  = item;
    }else{
        item->prevItem = temp->itemsHead->prevItem;
        item->nextItem = temp->itemsHead;
        temp->itemsHead->prevItem->nextItem = item;
        temp->itemsHead->prevItem = item; 
    }
}

void DisplayCategoryItems(Categories  *CategoriesHead, string CategoryName){
    Categories *temp = CategoriesHead;
    do{
      if(CategoryName == temp->CategoryName){
        cout << "--- " << CategoryName << " ---\n" << endl;
        if(temp->itemsHead == nullptr){cout << "Catory Has No Items In Store;" << endl;}
        else{
            Categories::Item *t = temp->itemsHead;
            int count = 1;
            do{
                cout << "Item " << count << ": " << t->ItemName << endl;
                t= t->nextItem;
                count++; 
            }while(t != temp->itemsHead);
        }
        return;
      }
      temp = temp->nextCategory;
    }while(temp == CategoriesHead);
    cout << "Category Not Found" << endl;
}

void DisplayAllItems(Categories *CategoriesHead){
    if(CategoriesHead == nullptr){
        cout << "The Invetory for Items Is Empty" << endl;
        return;
    }

    Categories *temp = CategoriesHead;
    int count = 1;
    do{
        Categories::Item *t = temp->itemsHead;
        if(t != nullptr){
            do{
                cout << "Item " << count << ": " << t->ItemName << endl;
                count++;
                t= t ->nextItem;
            }while(t != temp->itemsHead);
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);
    
    if(count == 1){
        cout << "No Items Exist in the Invetory System" << endl;
    }
}

void DisplayAllItemsAndCategories(Categories *CategoriesHead){
    if(CategoriesHead == nullptr){
        cout << "The Invetory for Items Is Empty" << endl;
        return;
    }

    Categories *temp = CategoriesHead;
    do{
        Categories::Item *t = temp->itemsHead;
        cout << "Category : " << temp->CategoryName << endl;
        cout << "---------------------------------------" << endl;
        int count = 1;
        if(t != nullptr){
            do{
                cout << "Item " << count << ": " << t->ItemName << endl;
                count++;
                t= t ->nextItem;
            }while(t != temp->itemsHead);
        }else{
            cout << "No Items" << endl;
        }
        cout << endl;
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);
}

bool SearchForItem(Categories *CategoriesHead, string ItemName){
    if(CategoriesHead == nullptr){
        cout << "Invetory is Empty" << endl;
        return false;
    }
    Categories::Item *item;
    Categories *temp = CategoriesHead;
    bool itemFound = false;
    int count;
    do{
        if(temp -> itemsHead != nullptr){
            item = temp -> itemsHead;
            count = 1;
            do{
                if(item->ItemName == ItemName){
                    itemFound = true;
                    break;
                }
                count++;
                item = item -> nextItem;
            }while(item != temp-> itemsHead);
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);

    if(itemFound){
        cout << "\n\nItem Found" << endl;
        cout << "------------------------\n" << endl;
        cout << "Item Number: " << count << endl;
        cout << "Item Name: " << item->ItemName << endl;
        cout << "Category Name: " << item->CategoryName << endl;
        cout << "Manufactur Date: " << item->DateOfManufacture << endl;
        cout << "Expiry Date: " << item->ExpiryDate <<endl;
        return true;
    }else{
        cout << "\n\n   Item Has Not Been Found :-(" << endl;
        return false;
    }
}

void DeleteItem(Categories *CategoriesHead, string ItemName){
    if(CategoriesHead == nullptr){
        cout << "Invetory is Empty" << endl;
        return;
    }
    Categories::Item *item;
    Categories *temp = CategoriesHead;
    bool itemFound = false;
    int count;
    do{
        if(temp -> itemsHead != nullptr){
            item = temp -> itemsHead;
            count = 1;
            do{
                if(item->ItemName == ItemName){
                    itemFound = true;
                    break;
                }
                count++;
                item = item -> nextItem;
            }while(item != temp-> itemsHead);
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);

    if(itemFound){
        if(item == temp -> itemsHead && item->nextItem == item){
            temp->itemsHead == nullptr;
        }else{
            if(item == temp -> itemsHead){
                temp->itemsHead = item->nextItem;
                item->nextItem->CategoriesHead = temp;
            }
            item->nextItem->prevItem = item->prevItem;
            item->prevItem->nextItem = item-> nextItem;
        }
        delete item;
    }else{
        cout << "Item Was Not Found In The System" << endl;
    }
}

void UpdateItemInformation(Categories *CategoriesHead, string ItemName){
    if(CategoriesHead == nullptr){
        cout << "The Invetory List is Empty" << endl;
        return;
    }

    bool ItemFound = false;
    Categories *temp = CategoriesHead;
    Categories::Item *item;
    int count;
    do{
        if(temp->itemsHead != nullptr){
            item = temp->itemsHead;
            count = 1;
            do{
                if(item->ItemName == ItemName){
                    ItemFound = true;
                    break;
                }
                count++;
                item = item->nextItem;
            }while(item != temp->itemsHead);
        }
        temp = temp -> nextCategory;
    }while(temp != CategoriesHead);
    
    if(!ItemFound){
        cout << "Item Does Not Exist" << endl;
        return;
    }

    cout << "Item Found" << endl;
    cout << "------------------------\n" << endl;
    cout << "Item Number: " << count << endl;
    cout << "1. Item Name: " << item->ItemName << endl;
    cout << "2. Category Name: " << item->CategoryName << endl;
    cout << "3. Manufactur Date: " << item->DateOfManufacture << endl;
    cout << "4. Expiry Date: " << item->ExpiryDate <<endl;
    cout << "Select the Update Option: ";
    string choice;
    getline(cin, choice);

    if(choice == "1"){
        string NewItemName;
        cout << "\n\nEnter in the Items New name: ";
        getline(cin,NewItemName);
        item->ItemName = NewItemName;
    }else if(choice == "2"){
        bool CategoryFound = false;
        DisplayCategories(CategoriesHead);
        cout << "Enter in the New Categoyr Name: ";
        string NewCatgoryName;
        getline(cin, NewCatgoryName);
            
        temp = CategoriesHead;
        Categories *newCatgoryLocation;
        do{
            if(temp->CategoryName == NewCatgoryName){
                CategoryFound = true;
                newCatgoryLocation = temp;
                break;
            }
            temp = temp -> nextCategory;
        }while(temp != CategoriesHead);
            
        if(!CategoryFound){cout << "Catogory Not Found" << endl;}
        else{
            Categories::Item *newItem = new Categories::Item(item->ItemName, NewCatgoryName, item->DateOfManufacture, item->ExpiryDate);
            DeleteItem(CategoriesHead, item->ItemName);
            if(newCatgoryLocation->itemsHead == nullptr){
                newCatgoryLocation->itemsHead = newItem;
                newItem -> CategoriesHead = newCatgoryLocation;
                newItem -> nextItem = newItem;
                newItem -> prevItem = newItem;
            }else{
                newItem -> nextItem = newCatgoryLocation->itemsHead;
                newItem ->prevItem = newCatgoryLocation ->itemsHead->prevItem;
            }
        }
    }else if(choice == "3"){

    }else if(choice == "4"){

    }else{
        cout << "Invalid Choice" << endl;
    }
    
}

void ItemControl(Categories *&CategoriesHead){
    string choice;
    do{
        system("cls");
        cout << "\n--- Item Control ---\n" << endl;
        cout << "1. Add Item"<< endl;
        cout << "2. Delete Item" << endl;
        cout << "3. Update Item Information" << endl;
        cout << "4. Search for Item" << endl;
        cout << "5. Return to Main Menu" << endl;
        cout << "Select : ";
        getline(cin,choice);

        system("cls");
        if(choice == "1"){
            AddingItem(CategoriesHead);
        }else if(choice == "2"){
            cout << "\n\nDeleting Item" << endl;
            cout << "--------------------------\n" << endl;
            cout << "Enter in the item name: ";
            string itemName;
            getline(cin, itemName);
            DeleteItem(CategoriesHead, itemName);
        }else if(choice == "3"){
            
        }else if(choice == "4"){
            string CategoryName;
            cout << "Enter in the Name of the item: ";
            getline(cin, CategoryName);
            system("cls");
            SearchForItem(CategoriesHead,CategoryName);
        }else if(choice == "5"){
            break;
        }else{
            cout << "Invalid Choice" << endl;
        }
        cout << "Continue.......";
        cin.get();
    }while(true);
}

void CategoryControl(Categories *&CategoriesHead){
    do{
        system("cls");
        cout << "\nItem Management Form" << endl;
        cout << "Select an Operation " << endl;
        cout << "1. Add Category" << endl;
        cout << "2. Remove Category" << endl;
        cout << "3. Update Category" << endl;
        cout << "4. Display Categories" << endl;
        cout << "5. Exit" << endl;
        cout << "Select a choice : ";
        string choice;
        getline(cin, choice);
        
        string CategoryName;

        if(choice == "1"){
            cout << "Enter the name of category : ";
            getline(cin, CategoryName);
            CategoriesHead = AddCategory(CategoriesHead, CategoryName);
        }else if(choice == "2"){
            system("cls");
            cout << "\n" << endl;
            DisplayCategories(CategoriesHead);
            cout << "Enter the name of the category that you wish to delete: ";
            getline(cin, CategoryName);
            CategoriesHead = RemoveCategory(CategoriesHead, CategoryName);
        }else if(choice == "3"){
            system("cls");
            cout << "\n" << endl;
            DisplayCategories(CategoriesHead);
            cout << "Enter the name of the category that you wish to update: ";
            getline(cin, CategoryName);
            ModifyCategory(CategoriesHead, CategoryName);
        }else if(choice == "4"){
            system("cls");
            cout << "\n" << endl;
            cout << "CATEGORIES" << '\n' << "-------------------------------" << endl;
            DisplayCategories(CategoriesHead);
        }else if(choice == "5"){
            break;
        }else{
            cout << "Invalid Input" << endl;
        }

        cout << "\nPress Enter to Continue ....";
        cin.get();
    }while(true);
}

void Display(Categories *& CategoriesHead){
    string choice;

    do{
        system("cls");
        cout << "\n--- Display Options ---\n" << endl;
        cout << "1. Display All Categories" << endl;
        cout << "2. Display All Items" << endl;
        cout << "3. Display All Items Per Their Category" << endl;
        cout << "4. Display Statistical Values" << endl;
        cout << "5. Retrun to Main Menu" << endl;
        cout << "Select an Option : ";
        getline(cin, choice);
        
        system("cls");
        if(choice == "1"){
            cout << "Category List  " << endl;
            cout << "----------------------------------\n" << endl;
            DisplayCategories(CategoriesHead);
        }else if(choice == "2"){
            cout << "Item List  " << endl;
            cout << "----------------------------------\n" << endl;
            DisplayAllItems(CategoriesHead);
        }else if(choice == "3"){
            cout << "Invetory List  " << endl;
            cout << "----------------------------------\n" << endl;
            DisplayAllItemsAndCategories(CategoriesHead);
        }else if(choice == "4"){
            
        }else if(choice == "5"){
            break;
        }else{
            cout << "Invalid Input Entered" << endl;
        }

        cout << "Press Enter to Continue.....";
        cin.get();
    }while(true);
}

int main(){
    Categories *categories=NULL;
    string choice;
    do{
        system("cls");
        cout << "\n--- Invetory Management System ---\n" << endl;
        cout << "1. Manage Category" << endl;
        cout << "2. Manage Item" << endl;
        cout << "3. Display" << endl;
        cout << "4. Exit System" << endl;
        cout << "Select an Option: ";
        getline(cin, choice);

        system("cls");
        if(choice == "1"){
            CategoryControl(categories);
        }else if(choice == "2"){
            ItemControl(categories);
        }else if(choice == "3"){
            Display(categories);
        }else if(choice == "4"){
            break;
        }else{
            cout << "Invalid Input " << endl;
        }

    }while(true);
    return 0;
}