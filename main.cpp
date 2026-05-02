#include <iostream>
#include <string>
#include "inventory.h"
#include "InventoryManager.cpp"

void clear_screen() {
    std::cout << "\n----------------------------\n";
}

int main() {
    InventoryManager manager;
    int choice;

    while (true) {
        std::cout << "\n1. Add Item\n2. View Item\n3. Update Item\n4. Delete Item\n5. List All\n6. Exit\n";
        std::cout << "Enter Choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            while (std::cin.get() != '\n');
            continue;
        }

        if (choice == 1) {
            Item item;
            std::cout << "ID: "; std::cin >> item.id;
            if (item.id <= 0) { std::cout << "ID must be positive.\n"; continue; }
            
            std::cout << "Name: "; 
            std::cin.ignore();
            std::cin.getline(item.name, 50);
            if (std::string(item.name).empty()) { std::cout << "Name cannot be empty.\n"; continue; }

            std::cout << "Quantity: "; std::cin >> item.quantity;
            if (item.quantity < 0) { std::cout << "Qty cannot be negative.\n"; continue; }

            std::cout << "Price: "; std::cin >> item.price;
            if (item.price < 0) { std::cout << "Price cannot be negative.\n"; continue; }

            item.is_deleted = 0;
            if (add_item(item)) std::cout << "Item Added.\n";
        }
        else if (choice == 2) {
            int id;
            std::cout << "Enter ID to find: "; std::cin >> id;
            Item item;
            if (get_item(id, &item)) {
                std::cout << "Found: " << item.name << " | Price: $" << item.price << "\n";
            } else {
                std::cout << "Item not found.\n";
            }
        }
        else if (choice == 3) {
            int id;
            std::cout << "Enter ID to update: "; std::cin >> id;
            Item item;
            if (get_item(id, &item)) {
                std::cout << "New Name: "; std::cin.ignore(); std::cin.getline(item.name, 50);
                std::cout << "New Qty: "; std::cin >> item.quantity;
                std::cout << "New Price: "; std::cin >> item.price;
                update_item(id, item);
                std::cout << "Updated.\n";
            } else {
                std::cout << "ID not found.\n";
            }
        }
        else if (choice == 4) {
            int id;
            std::cout << "Enter ID to delete: "; std::cin >> id;
            if (delete_item(id)) std::cout << "Deleted.\n";
            else std::cout << "Not found.\n";
        }
        else if (choice == 5) {
            manager.listAll();
        }
        else if (choice == 6) {
            break;
        }
    }
    return 0;
}
