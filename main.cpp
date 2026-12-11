#include <iostream>
#include <vector>
#include <limits>
#include "Product.h"
#include "Invoice.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    // منتجات جاهزة للاختبار (عادي ومخصوم)
    Product p1("Milk", 40.0);
    Product p2("Bread", 15.0);
    DiscountedProduct p3("Coffee", 100.0, 20.0);
    DiscountedProduct p4("Cheese", 80.0, 10.0);

    std::vector<Product*> catalog = {&p1, &p2, &p3, &p4};
    Invoice invoice;

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n========== SIMPLE POS SYSTEM ==========\n";
        for (size_t i = 0; i < catalog.size(); ++i) {
            std::cout << (i + 1) << ". ";
            catalog[i]->printInfo();
            std::cout << "\n";
        }
        std::cout << "5. View Invoice\n";
        std::cout << "6. Clear Invoice\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose option: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input! Please enter a number.\n";
            clearInput();
            continue;
        }

        if (choice >= 1 && choice <= static_cast<int>(catalog.size())) {
            int qty = 0;
            std::cout << "Enter quantity: ";
            if (!(std::cin >> qty) || qty <= 0) {
                std::cout << "Invalid quantity! Must be > 0.\n";
                clearInput();
                continue;
            }
            invoice.addItem(catalog[choice - 1], qty);
            std::cout << "Added to invoice!\n";
        } else if (choice == 5) {
            invoice.printInvoice();
        } else if (choice == 6) {
            invoice.clear();
            std::cout << "Invoice cleared.\n";
        } else if (choice == 0) {
            invoice.printInvoice();
            std::cout << "Thank you! Exiting...\n";
        } else {
            std::cout << "Invalid choice!\n";
        }
    }

    return 0;
}