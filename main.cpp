#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Product {
public:
    int id;
    string name;
    double price;
    int stock;

    Product(int id, string name, double price, int stock) {
        this->id = id;
        this->name = name;
        this->price = price;
        this->stock = stock;
    }

    void display() {
        cout << id << "\t" << name << "\tRs." << price << "\tStock: " << stock << endl;
    }
};

class Cart {
private:
    vector<Product> items;

public:
    void addToCart(Product p) {
        items.push_back(p);
        cout << "Item added to cart successfully!\n";
    }

    void viewCart() {
        if (items.empty()) {
            cout << "Cart is empty!\n";
            return;
        }

        cout << "\n--- CART ITEMS ---\n";
        for (auto &item : items) {
            cout << item.name << " - Rs." << item.price << endl;
        }
    }

    double calculateTotal() {
        double total = 0;
        for (auto &item : items)
            total += item.price;
        return total;
    }

    bool isEmpty() {
        return items.empty();
    }
};

class ECommerceSystem {
private:
    vector<Product> productList;
    Cart cart;
    string adminPassword = "admin123";

public:
    bool verifyAdmin() {
    string input;
    int attempts = 3;

    while (attempts--) {
        cout << "Enter Admin Password: ";
        cin >> input;

        if (input == adminPassword) {
            cout << "Access Granted!\n";
            return true;
        } else {
            cout << "Wrong password! Attempts left: " << attempts << endl;
        }
    }

    cout << "Access Denied!\n";
    return false;
    }

    void adminMenu() {
        int choice;
        do {
            cout << "\n--- ADMIN MENU ---\n";
            cout << "1. Add Product\n";
            cout << "2. View Products\n";
            cout << "3. Exit Admin Mode\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) addProduct();
            else if (choice == 2) showProducts();

        } while (choice != 3);
    }

    void userMenu() {
        int choice;
        do {
            cout << "\n--- USER MENU ---\n";
            cout << "1. View Products\n";
            cout << "2. Add to Cart\n";
            cout << "3. View Cart\n";
            cout << "4. Checkout\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) showProducts();
            else if (choice == 2) addToCart();
            else if (choice == 3) cart.viewCart();
            else if (choice == 4) checkout();

        } while (choice != 5);
    }

    void addProduct() {
        int id, stock;
        string name;
        double price;

        cout << "Enter product ID: ";
        cin >> id;
        cout << "Enter product name: ";
        cin >> name;
        cout << "Enter price: ";
        cin >> price;
        cout << "Enter stock: ";
        cin >> stock;

        productList.push_back(Product(id, name, price, stock));
        cout << "Product added successfully!\n";
    }

    void showProducts() {
        if (productList.empty()) {
            cout << "No products available!\n";
            return;
        }

        cout << "\nID\tName\tPrice\tStock\n";
        for (auto &p : productList)
            p.display();
    }

    void addToCart() {
        int id;
        cout << "Enter Product ID to add to cart: ";
        cin >> id;

        for (auto &p : productList) {
            if (p.id == id && p.stock > 0) {
                cart.addToCart(p);
                p.stock--;
                return;
            }
        }
        cout << "Invalid Product ID or Out of Stock!\n";
    }

    void checkout() {
        if (cart.isEmpty()) {
            cout << "Cart is empty. Cannot checkout!\n";
            return;
        }

        double total = cart.calculateTotal();
        double gst = total * 0.18;
        double finalAmount = total + gst;

        cout << "\n----- BILL -----\n";
        cout << "Subtotal: Rs." << total << endl;
        cout << "GST (18%): Rs." << gst << endl;
        cout << "Total Payable: Rs." << finalAmount << endl;
        cout << "Thank you for shopping!\n";
    }
};

int main() {
    ECommerceSystem system;
    int choice;

    do {
        cout << "\n=== MINI E-COMMERCE SYSTEM ===\n";
        cout << "1. Admin Mode\n";
        cout << "2. User Mode\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            if (system.verifyAdmin()) {
            system.adminMenu();
            }
        }

        else if (choice == 2) system.userMenu();

    } while (choice != 3);

    return 0;
}
