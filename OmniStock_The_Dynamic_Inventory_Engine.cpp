#include <iostream>
#include <cmath>

enum Category{ELECTRONICS, CLOTHING, HOME, NONE};
enum Actions{ADD, REMOVE, VIEW, SEARCH, SORT, PROJECTION, EXIT};

class Person{
    public:
        std::string name;
        int id;
        bool isAdmin;
        std::string password;


        Person(){}
        Person(std::string name, int id, bool isAdmin, std::string password){
            this->name = name;
            this->id = id;
            this->isAdmin = isAdmin;
            this->password = password;
        }
};

class Product{
    private:
        int id;
        std::string name;
        double price;
        Category category;
        int stock;

    public:
        int getID(){
            return id;
        }
        std::string getName(){
            return name;
        }
        double getPrice(){
            return price;
        }
        Category getCategory(){
            return category;
        }
        int getStock(){
            return stock;
        }
        void setId(int id){
            this->id = id;
        }
        void setName(std::string name){
            this->name = name;
        }
        void setPrice(double price){
            this->price = price;
        }
        void setCategory(Category category){
            this->category = category;
        }
        void setStock(int stock){
            this->stock = stock;
        }

        Product(){}
        Product(int id, std::string name, double price, Category category, int stock){
            this->id = id;
            this->name = name;
            this->price = price;
            this->category = category;
            this->stock = stock;
        }
};

Person users[3] = {
    {"Bob", 856, true, "myPassword"},
    {"Jack", 143, false, "nope"},
    {"Reacher", 185, false, "hellothere"},
};

bool authenticate(std::string username, std::string password){
    for (int i = 0; i < sizeof(users)/sizeof(users[0]); i++){
        if ((users[i].name == username) && (users[i].password == password)){
            return true;
        }
    }
    return false;
}

bool getIsAdmin(std::string name){
    for (int i = 0; i < sizeof(users)/sizeof(users[0]); i++){
        if (name == users[i].name){
            return users[i].isAdmin;
        }
    }
    return false;
}

bool isActionAllowed(bool isAdmin, Actions action){
    switch (action){
        case ADD:
        case REMOVE:
        case PROJECTION:
            return isAdmin;

        case VIEW:
        case SEARCH:
        case SORT:
        case EXIT:
            return true;
            
        default:
            return false;
    }
}

void addItem(Product*& inventory, int& currentSize, int& currentCapacity){
    int id;
    std::string name;
    double price;
    Category category;
    int stock;

    std::cout << "\n---------------- ADD NEW PRODUCT ----------------\n";
    std::cout << " >> Enter product ID       : ";
    std::cin >> id;

    std::cout << " >> Enter product Name     : ";
    std::getline(std::cin >> std::ws, name);

    std::cout << " >> Enter product Price    : $";
    std::cin >> price;

    std::string tempCategory;
    std::cout << " >> Enter category (ELECTRONICS, CLOTHING, HOME): ";
    std::cin >> tempCategory;

    if (tempCategory == "ELECTRONICS") {
        category = ELECTRONICS;
    } else if (tempCategory == "CLOTHING") {
        category = CLOTHING;
    } else if (tempCategory == "HOME") {
        category = HOME;
    } else {
        std::cout << "\n [!] Invalid category entered. Setting to NONE.\n";
        category = NONE;
    }

    std::cout << " >> Enter product Stock    : ";
    std::cin >> stock;

    Product product(id, name, price, category, stock);

    if (currentSize == currentCapacity){
        int newCapacity = (currentCapacity == 0) ? 1 : currentCapacity * 2;

        Product* newInventory = new Product[newCapacity];

        for (int i = 0; i < currentSize; i++){
            newInventory[i] = inventory[i];
        }

        delete[] inventory;
        inventory = newInventory;
        currentCapacity = newCapacity;

    }
    
    inventory[currentSize] = product;
    currentSize++;
    std::cout << " [SUCCESS] Product added to inventory.\n";
    std::cout << "-------------------------------------------------\n";
}

void removeItem(Product*& inventory, int& currentSize, int& currentCapacity){
    int index = -1;
    int productID;

    std::cout << "\n--------------- REMOVE PRODUCT ------------------\n";
    std::cout << " >> Enter the product ID to remove: ";
    std::cin >> productID;

    for (int i = 0; i < currentSize; i++){
        if(inventory[i].getID() == productID){
            index = i;
            break;
        }
    }
    
    if (!(index == -1)){
        for (int i = index; i < currentSize - 1; i++){
            inventory[i] = inventory[i + 1];
        }
        currentSize--;
        std::cout << " [-] Product successfully removed from inventory.\n";
    }
    else {
        std::cout << " [!] ERROR: Item not found.\n";
    }
    std::cout << "-------------------------------------------------\n";
}

void viewInventory(Product*& inventory, const int& currentSize){
    std::cout << "\n================ CURRENT INVENTORY ================\n";
    if (currentSize == 0){
        std::cout << "\n          (Inventory is currently empty)          \n";
    }
    else {
        // Adjusted Header to align with the tab stops below
        std::cout << " ID\t| Price  \t| Stock\t| Cat\t| Name \n";
        std::cout << "-------+---------------+-------+-------+----------------\n";
        
        for (int i = 0; i < currentSize; i++){
            std::cout << " " << inventory[i].getID() << "\t"
                      << "| $" << inventory[i].getPrice() << "\t\t" // Added extra \t here to push Stock to the right
                      << "| " << inventory[i].getStock() << "\t"
                      << "| " << inventory[i].getCategory() << "\t"
                      << "| " << inventory[i].getName() << "\n";
        }
    }
    std::cout << "===================================================\n";
}

void searchItem(Product*& inventory, int& currentSize){
    int index = -1;
    std::string productName;

    std::cout << "\n----------------- SEARCH PRODUCT ----------------\n";
    std::cout << " >> Enter item name to search: ";
    std::getline(std::cin >> std::ws, productName);

    for (int i = 0; i < currentSize; i++){
        if(inventory[i].getName() == productName){
            index = i;
            break;
        }
    }

    if (!(index == -1)){
        std::cout << "\n [MATCH FOUND]\n";
        std::cout << " ***********************************\n";
        std::cout << " * ID       : " << inventory[index].getID() << '\n';
        std::cout << " * Name     : " << inventory[index].getName() << '\n';
        std::cout << " * Price    : $" << inventory[index].getPrice() << '\n';
        std::cout << " * Category : " << inventory[index].getCategory() << '\n';
        std::cout << " * Stock    : " << inventory[index].getStock() << '\n';
        std::cout << " ***********************************\n";
    }
    else {
        std::cout << "\n [!] ERROR: Item not found in database. \n";
    }
    std::cout << "-------------------------------------------------\n";
}

void sortInventory(Product*& inventory, int& currentSize){

    for (int i = 0; i < currentSize - 1; i++){
        for (int j = 0; j < currentSize - i - 1; j++){
            if (inventory[j].getPrice() > inventory[j + 1].getPrice()){
                Product temp(inventory[j].getID(), inventory[j].getName(), inventory[j].getPrice(), inventory[j].getCategory(), inventory[j].getStock());
                inventory[j] = inventory[j + 1]; 
                inventory[j + 1] = temp; 
            }
        }
    }
    std::cout << "\n [SUCCESS] Inventory sorted by price (Low -> High).\n";
}

double ratio(int n){
    if(n >= 1){
        return 0.9 * ratio(n - 1);
    }
    else {
        return 1;
    }
}

void restockProjection(Product*& inventory, int& currentSize){
    int productID;
    int days;

    std::cout << "\n--------------- STOCK PROJECTION ----------------\n";
    std::cout << " >> Enter the product ID: ";
    std::cin >> productID;

    std::cout << " >> Enter days to project : ";
    std::cin >> days;

    bool found = false;
    for (int i = 0; i < currentSize; i++){
        if(inventory[i].getID() == productID){
            std::cout << "\n >>> Projection Result:\n";
            std::cout << "     Remaining stock after " << days << " days of sale\n";
            std::cout << "     will be approx: " << std::ceil(inventory[i].getStock() * ratio(days)) << " items.\n";
            found = true;
            break;
        }
    }
    if(!found) {
        std::cout << "\n [!] Product ID not found.\n";
    }
    std::cout << "-------------------------------------------------\n";
}

int main(){
    Product* inventory = nullptr;
    int currentSize = 0;
    int currentCapacity = 0;

    std::string enteredPassword;
    std::string name;

    std::cout << "=================================================\n";
    std::cout << "            SYSTEM AUTHENTICATION                \n";
    std::cout << "=================================================\n";

    do{
        std::cout << " Username : ";
        std::getline(std::cin >> std::ws, name);

        std::cout << " Password : ";
        std::getline(std::cin >> std::ws, enteredPassword);

        if (!(authenticate(name, enteredPassword))) {
            std::cout << "\n [!] Incorrect username or password. Please try again.\n";
            std::cout << "     -------------------------------------------------\n";
        }

    }while(!authenticate(name, enteredPassword));

    bool isAdmin = getIsAdmin(name);
    std::cout << "\n [SUCCESS] Login Verified. Welcome, " << name << ".\n";

    int choice;
    do{
        std::cout << "\n\n";
        std::cout << "#################################################\n";
        std::cout << "#              INVENTORY MANAGEMENT             #\n";
        std::cout << "#################################################\n";
        std::cout << "#  1. Add Product                               #\n";
        std::cout << "#  2. Remove Product                            #\n";
        std::cout << "#  3. View Inventory                            #\n";
        std::cout << "#  4. Search Product                            #\n";
        std::cout << "#  5. Sort by Price                             #\n";
        std::cout << "#  6. Run Stock Projection                      #\n";
        std::cout << "#  7. Exit                                      #\n";
        std::cout << "#################################################\n";
        std::cout << "\n Select an option (1-7): ";
        std::cin >> choice;

        switch (choice){
        case 1:
            if(isActionAllowed(isAdmin, ADD)){
                addItem(inventory, currentSize, currentCapacity);
            } else { std::cout << " [!] Access Denied: Admin only.\n"; }
            break;
        case 2:
            if(isActionAllowed(isAdmin, REMOVE)){
                removeItem(inventory, currentSize, currentCapacity);
            } else { std::cout << " [!] Access Denied: Admin only.\n"; }
            break;
        case 3:
            if(isActionAllowed(isAdmin, VIEW)){
                viewInventory(inventory, currentSize);
            }
                break;
        case 4:
            if(isActionAllowed(isAdmin, SEARCH)){
                searchItem(inventory, currentSize);
            }
            break;
        case 5:
            if(isActionAllowed(isAdmin, SORT)){
                sortInventory(inventory, currentSize);
            }
            break;
        case 6:
            if(isActionAllowed(isAdmin, PROJECTION)){
                restockProjection(inventory, currentSize);
            } else { std::cout << " [!] Access Denied: Admin only.\n"; }
            break;
        default:
            if (choice != 7) std::cout << " [!] Invalid Option selected.\n";
            break;
        }

    }while(!(choice == 7));

    std::cout << "\n\n";
    std::cout << "=================================================\n";
    std::cout << "           Session Ended. Thank You.             \n";
    std::cout << "=================================================\n";

    delete[] inventory;

    return 0;
}