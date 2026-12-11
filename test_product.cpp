#include <iostream>
#include "Product.h"

int main() {
    Product p1("Milk", 40.0);
    DiscountedProduct p2("Coffee", 100.0, 20.0);

    Product* items[2];
    items[0] = &p1;
    items[1] = &p2;

    for (int i = 0; i < 2; ++i) {
        items[i]->printInfo();
        std::cout << "\n";
    }

    return 0;
}