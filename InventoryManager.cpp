#include "inventory.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <iomanip>

class InventoryManager {
public:
    void listAll() {
        Item buffer[500];
        int count = list_items(buffer, 500);

        // Requirement: Use std::vector to hold items temporarily
        std::vector<Item> items;
        for(int i = 0; i < count; ++i) {
            items.push_back(buffer[i]);
        }

        // Requirement: Use std::sort to sort by ID
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return a.id < b.id;
        });

        if (items.empty()) {
            std::cout << "\nNo items to display.\n";
            return;
        }

        std::cout << "\n" << std::setw(5) << "ID" << " | " 
                  << std::setw(20) << "Name" << " | " 
                  << std::setw(10) << "Qty" << " | " 
                  << std::setw(10) << "Price" << "\n";
        std::cout << "---------------------------------------------------------\n";
        for (const auto& item : items) {
            std::cout << std::setw(5) << item.id << " | " 
                      << std::setw(20) << item.name << " | " 
                      << std::setw(10) << item.quantity << " | " 
                      << std::setw(10) << std::fixed << std::setprecision(2) << item.price << "\n";
        }
    }
};
