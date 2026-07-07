#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;

class Product {
private:
    int id;
    string name;
    double price;
    int quantity;
    int soldCount;

public:
    Product() : id(0), name(""), price(0.0), quantity(0), soldCount(0) {}

    Product(int i, string n, double p, int q) {
        id = i;
        name = n;
        price = p;
        quantity = q;
        soldCount = 0;
    }

    void displayProduct() {
        cout << "\n============================\n";
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Price: " << fixed << setprecision(2) << price << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Sold Count: " << soldCount << endl;
        cout << "============================\n";
    }

    int getID() { return id; }
    string getName() { return name; }
    double getPrice() { return price; }
    int getQuantity() { return quantity; }
    int getSoldCount() { return soldCount; }

    void setQuantity(int q) { quantity = q; }
    void increaseSoldCount() { soldCount++; }

    bool sellProduct() {
        if (quantity > 0) {
            quantity--;
            soldCount++;
            return true;
        }
        return false;
    }

    void updateStock(int q) {
        quantity += q;
        cout << "Stock updated successfully!\n";
    }
};

class Inventory {
private:
    vector<Product> products;

public:
    void addProduct() {
        int id, qty;
        string name;
        double price;

        cout << "Enter Product ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Product Name: ";
        getline(cin, name);
        cout << "Enter Price: ";
        cin >> price;
        cout << "Enter Quantity: ";
        cin >> qty;

        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getID() == id) {
                cout << "Product ID already exists!\n";
                return;
            }
        }

        Product newProduct(id, name, price, qty);
        products.push_back(newProduct);
        cout << "Product added successfully!\n";
    }

    Product* findProduct(int id) {
        for (size_t i = 0; i < products.size(); i++) {
            if (products[i].getID() == id) {
                return &products[i];
            }
        }
        return NULL;
    }

    void updateStock() {
        int id, qty;
        cout << "Enter Product ID: ";
        cin >> id;
        cout << "Enter quantity to add: ";
        cin >> qty;

        Product* prod = findProduct(id);
        if (prod) {
            prod->updateStock(qty);
        } else {
            cout << "Product not found!\n";
        }
    }

    void sellProduct() {
        int id, qty;
        cout << "Enter Product ID: ";
        cin >> id;
        cout << "Enter quantity to sell: ";
        cin >> qty;

        Product* prod = findProduct(id);
        if (prod) {
            int sold = 0;
            for (int i = 0; i < qty; i++) {
                if (prod->sellProduct()) {
                    sold++;
                } else {
                    break;
                }
            }
            if (sold > 0) {
                cout << "Sold " << sold << " units of " << prod->getName() << endl;
                cout << "Total bill: " << fixed << setprecision(2) << sold * prod->getPrice() << endl;
            } else {
                cout << "Insufficient stock!\n";
            }
        } else {
            cout << "Product not found!\n";
        }
    }

    void generateBill() {
        int id, qty;
        double total = 0;
        vector<pair<int, int>> items;

        cout << "===== CUSTOMER BILL =====\n";

        while (true) {
            cout << "Enter Product ID (0 to finish): ";
            cin >> id;
            if (id == 0) break;

            Product* prod = findProduct(id);
            if (!prod) {
                cout << "Product not found!\n";
                continue;
            }

            cout << "Enter quantity: ";
            cin >> qty;

            if (qty <= prod->getQuantity()) {
                items.push_back(make_pair(id, qty));
                total += qty * prod->getPrice();
                cout << "Added to bill!\n";
            } else {
                cout << "Insufficient stock! Available: " << prod->getQuantity() << endl;
            }
        }

        if (items.empty()) {
            cout << "No items in bill!\n";
            return;
        }

        cout << "\n========= BILL =========\n";
        for (size_t i = 0; i < items.size(); i++) {
            Product* prod = findProduct(items[i].first);
            cout << prod->getName() << " x " << items[i].second
                 << " = " << fixed << setprecision(2) << items[i].second * prod->getPrice() << endl;

            for (int j = 0; j < items[i].second; j++) {
                prod->sellProduct();
            }
        }
        cout << "Total Amount: " << fixed << setprecision(2) << total << endl;
        cout << "========================\n";
    }

    void calculateTotalSales() {
        double total = 0;
        for (size_t i = 0; i < products.size(); i++) {
            total += products[i].getSoldCount() * products[i].getPrice();
        }
        cout << "Total Sales: " << fixed << setprecision(2) << total << endl;
    }

    void findBestSellingProduct() {
        if (products.empty()) {
            cout << "No products in inventory!\n";
            return;
        }

        int bestIndex = 0;
        for (size_t i = 1; i < products.size(); i++) {
            if (products[i].getSoldCount() > products[bestIndex].getSoldCount()) {
                bestIndex = i;
            }
        }

        if (products[bestIndex].getSoldCount() == 0) {
            cout << "No products sold yet!\n";
            return;
        }

        cout << "\n===== BEST SELLING PRODUCT =====\n";
        products[bestIndex].displayProduct();
    }

    void displayAllProducts() {
        if (products.empty()) {
            cout << "No products in inventory!\n";
            return;
        }

        cout << "\n========= ALL PRODUCTS =========\n";
        for (size_t i = 0; i < products.size(); i++) {
            products[i].displayProduct();
        }
    }
};

int main() {
    Inventory inventory;
    int choice;

    do {
        cout << "\n===== INVENTORY AND BILLING SYSTEM =====\n";
        cout << "1. Add Product\n";
        cout << "2. Update Stock\n";
        cout << "3. Sell Product\n";
        cout << "4. Generate Customer Bill\n";
        cout << "5. Calculate Total Sales\n";
        cout << "6. Find Best Selling Product\n";
        cout << "7. Display All Products\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                inventory.addProduct();
                break;
            case 2:
                inventory.updateStock();
                break;
            case 3:
                inventory.sellProduct();
                break;
            case 4:
                inventory.generateBill();
                break;
            case 5:
                inventory.calculateTotalSales();
                break;
            case 6:
                inventory.findBestSellingProduct();
                break;
            case 7:
                inventory.displayAllProducts();
                break;
            case 8:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 8);

    return 0;
}