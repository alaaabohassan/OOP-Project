#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include "Product.h"
#include "Invoice.h"

namespace {
    constexpr int ID_COMBO_PRODUCT = 101;
    constexpr int ID_EDIT_QTY      = 102;
    constexpr int ID_BTN_ADD       = 103;
    constexpr int ID_BTN_CLEAR     = 104;
    constexpr int ID_EDIT_INVOICE  = 105;

    Product p1("Milk", 40.0);
    Product p2("Bread", 15.0);
    DiscountedProduct p3("Coffee", 100.0, 20.0);
    DiscountedProduct p4("Cheese", 80.0, 10.0);

    std::vector<Product*> catalog = {&p1, &p2, &p3, &p4};
    Invoice invoice;

    HWND hCombo = nullptr;
    HWND hQty = nullptr;
    HWND hInvoiceBox = nullptr;

    void refreshInvoiceText() {
        std::ostringstream oss;
        oss << "================ INVOICE ================\r\n"
            << "Total Amount: " << std::fixed << std::setprecision(2) << invoice.getTotal() << "\r\n"
            << "-----------------------------------------\r\n"
            << "Use 'Add to Invoice' to add products\r\n"
            << "or 'Clear Invoice' to reset total.\r\n"
            << "=========================================\r\n";
        SetWindowTextA(hInvoiceBox, oss.str().c_str());
    }

    LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_CREATE: {
                CreateWindowA("STATIC", "Product:", WS_VISIBLE | WS_CHILD,
                              20, 22, 70, 22, hwnd, nullptr, nullptr, nullptr);

                hCombo = CreateWindowA("COMBOBOX", nullptr,
                                       WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                                       95, 20, 270, 150, hwnd, (HMENU)ID_COMBO_PRODUCT, nullptr, nullptr);

                for (const auto* prod : catalog) {
                    std::ostringstream label;
                    label << prod->getName() << " ($" << std::fixed << std::setprecision(2)
                          << prod->getFinalPrice() << ")";
                    SendMessageA(hCombo, CB_ADDSTRING, 0, (LPARAM)label.str().c_str());
                }
                SendMessageA(hCombo, CB_SETCURSEL, 0, 0);

                CreateWindowA("STATIC", "Qty:", WS_VISIBLE | WS_CHILD,
                              380, 22, 35, 22, hwnd, nullptr, nullptr, nullptr);

                hQty = CreateWindowA("EDIT", "1",
                                     WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
                                     415, 20, 60, 24, hwnd, (HMENU)ID_EDIT_QTY, nullptr, nullptr);

                CreateWindowA("BUTTON", "Add to Invoice",
                              WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                              20, 58, 140, 32, hwnd, (HMENU)ID_BTN_ADD, nullptr, nullptr);

                CreateWindowA("BUTTON", "Clear Invoice",
                              WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                              175, 58, 140, 32, hwnd, (HMENU)ID_BTN_CLEAR, nullptr, nullptr);

                hInvoiceBox = CreateWindowA("EDIT", "",
                                          WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
                                          20, 105, 455, 190, hwnd, (HMENU)ID_EDIT_INVOICE, nullptr, nullptr);

                refreshInvoiceText();
                break;
            }

            case WM_COMMAND: {
                int id = LOWORD(wParam);
                if (id == ID_BTN_ADD) {
                    int idx = (int)SendMessageA(hCombo, CB_GETCURSEL, 0, 0);
                    char qtyBuf[32] = {0};
                    GetWindowTextA(hQty, qtyBuf, 32);
                    int qty = std::atoi(qtyBuf);

                    if (idx >= 0 && idx < (int)catalog.size() && qty > 0) {
                        invoice.addItem(catalog[idx], qty);
                        refreshInvoiceText();
                    } else {
                        MessageBoxA(hwnd, "Please enter a valid quantity greater than 0.", "Input Error", MB_ICONWARNING);
                    }
                } else if (id == ID_BTN_CLEAR) {
                    invoice.clear();
                    refreshInvoiceText();
                }
                break;
            }

            case WM_DESTROY:
                PostQuitMessage(0);
                break;

            default:
                return DefWindowProcA(hwnd, msg, wParam, lParam);
        }
        return 0;
    }
}

int main() {
    HINSTANCE hInstance = GetModuleHandleA(nullptr);
    const char CLASS_NAME[] = "SimplePOSWindowClass";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "Simple POS System (C++ OOP + GUI)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 515, 355,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) return 0;

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}