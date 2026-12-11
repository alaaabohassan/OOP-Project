#ifndef INVOICE_H
#define INVOICE_H

#include <vector>
#include <iostream>
#include <iomanip>
#include "Product.h"

struct InvoiceItem {
    Product* product;
    int quantity;

    double getSubtotal() const {
        if (!product || quantity <= 0) return 0.0;
        return product->getFinalPrice() * quantity;
    }
};

class Invoice {
private:
    std::vector<InvoiceItem> items;

public:
    void addItem(Product* product, int quantity) {
        if (!product || quantity <= 0) return;
        items.push_back({product, quantity});
    }

    void clear() {
        items.clear();
    }

    bool isEmpty() const {
        return items.empty();
    }

    double getTotal() const {
        double total = 0.0;
        for (const auto& item : items) {
            total += item.getSubtotal();
        }
        return total;
    }

    void printInvoice() const {
        std::cout << "================ INVOICE ================\n";
        if (items.empty()) {
            std::cout << "Invoice is empty.\n";
        } else {
            for (size_t i = 0; i < items.size(); ++i) {
                const auto& item = items[i];
                std::cout << (i + 1) << ". "
                          << std::left << std::setw(18) << item.product->getName()
                          << " x" << item.quantity
                          << " @ " << std::fixed << std::setprecision(2) << item.product->getFinalPrice()
                          << " = " << item.getSubtotal() << "\n";
            }
        }
        std::cout << "-----------------------------------------\n";
        std::cout << "TOTAL: " << std::fixed << std::setprecision(2) << getTotal() << "\n";
        std::cout << "=========================================\n";
    }
};

#endif