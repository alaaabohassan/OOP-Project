#include <iostream>
#include "Product.h"
#include "Invoice.h"

int main() {
    Product milk("Milk", 40.0);
    DiscountedProduct coffee("Coffee", 100.0, 20.0); // سعرها بعد الخصم 80.0

    Invoice inv;
    inv.addItem(&milk, 2);   // 2 * 40 = 80
    inv.addItem(&coffee, 1); // 1 * 80 = 80

    inv.printInvoice();
    // الإجمالي المتوقع: 160.00

    return 0;
}
