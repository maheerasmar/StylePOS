
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

// ==========================================
// STRUCTURES
// ==========================================

struct Product
{
    int id;
    string name;
    string code;
    string category;
    string size;
    string color;
    int stock;
    double purchasePrice;
    double sellingPrice;
    bool active;
};

struct Customer
{
    int id;
    string name;
    string phone;
};

struct Sale
{
    int id;
    int customerId;
    string date;
    double subtotal;
    double discount;
    double total;
};

struct SaleItem
{
    int id;
    int saleId;
    int productId;
    int quantity;
    double sellingPrice;
    double purchasePrice;
};

struct ReturnRecord
{
    int id;
    int saleItemId;
    int quantity;
    double refund;
    double purchasePrice;
    string reason;
    string date;
};

struct CartItem
{
    int productId;
    int quantity;
    double sellingPrice;
    double purchasePrice;
};

// ==========================================
// FILE NAMES
// ==========================================

const string PRODUCT_FILE = "products.txt";
const string CUSTOMER_FILE = "customers.txt";
const string SALE_FILE = "sales.txt";
const string SALE_ITEM_FILE = "sale_items.txt";
const string RETURN_FILE = "returns.txt";

// ==========================================
// INPUT FUNCTIONS
// ==========================================

int readInt(string message)
{
    string line;
    int value;
    string extra;

    while (true)
    {
        cout << message;
        getline(cin, line);

        stringstream ss(line);

        if (ss >> value && !(ss >> extra))
        {
            return value;
        }

        cout << "Invalid input! Enter a whole number.\n";
    }
}

double readDouble(string message)
{
    string line;
    double value;
    string extra;

    while (true)
    {
        cout << message;
        getline(cin, line);

        stringstream ss(line);

        if (ss >> value && !(ss >> extra))
        {
            return value;
        }

        cout << "Invalid input! Enter a number.\n";
    }
}

string readText(string message)
{
    string value;

    cout << message;
    getline(cin, value);

    // Prevent the file separator from breaking records
    for (int i = 0; i < (int)value.length(); i++)
    {
        if (value[i] == '|')
        {
            value[i] = '/';
        }
    }

    return value;
}

void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string temp;
    getline(cin, temp);
}

string getDate()
{
    time_t now = time(0);

    tm localTime;

    localtime_s(&localTime, &now);

    char buffer[20];

    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &localTime);

    return buffer;
}

// ==========================================
// HELPER FUNCTIONS
// ==========================================

vector<string> split(string line)
{
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|'))
    {
        fields.push_back(field);
    }

    return fields;
}

int nextProductID(vector<Product> products)
{
    int id = 0;

    for (int i = 0; i < (int)products.size(); i++)
    {
        if (products[i].id > id)
            id = products[i].id;
    }

    return id + 1;
}

int nextCustomerID(vector<Customer> customers)
{
    int id = 0;

    for (int i = 0; i < (int)customers.size(); i++)
    {
        if (customers[i].id > id)
            id = customers[i].id;
    }

    return id + 1;
}

int nextSaleID(vector<Sale> sales)
{
    int id = 0;

    for (int i = 0; i < (int)sales.size(); i++)
    {
        if (sales[i].id > id)
            id = sales[i].id;
    }

    return id + 1;
}

int nextSaleItemID(vector<SaleItem> items)
{
    int id = 0;

    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i].id > id)
            id = items[i].id;
    }

    return id + 1;
}

int nextReturnID(vector<ReturnRecord> returns)
{
    int id = 0;

    for (int i = 0; i < (int)returns.size(); i++)
    {
        if (returns[i].id > id)
            id = returns[i].id;
    }

    return id + 1;
}

// ==========================================
// LOAD AND SAVE PRODUCTS
// ==========================================

vector<Product> loadProducts()
{
    vector<Product> products;

    ifstream file(PRODUCT_FILE);

    string line;

    while (getline(file, line))
    {
        vector<string> f = split(line);

        if (f.size() == 10)
        {
            try
            {
                Product p;

                p.id = stoi(f[0]);
                p.name = f[1];
                p.code = f[2];
                p.category = f[3];
                p.size = f[4];
                p.color = f[5];
                p.stock = stoi(f[6]);
                p.purchasePrice = stod(f[7]);
                p.sellingPrice = stod(f[8]);
                p.active = (f[9] == "1");

                products.push_back(p);
            }
            catch (...)
            {
                // Ignore damaged records
            }
        }
    }

    file.close();

    return products;
}

void saveProducts(vector<Product> products)
{
    ofstream file(PRODUCT_FILE);

    for (int i = 0; i < (int)products.size(); i++)
    {
        Product p = products[i];

        file << p.id << "|"
            << p.name << "|"
            << p.code << "|"
            << p.category << "|"
            << p.size << "|"
            << p.color << "|"
            << p.stock << "|"
            << p.purchasePrice << "|"
            << p.sellingPrice << "|"
            << p.active << "\n";
    }

    file.close();
}

// ==========================================
// LOAD AND SAVE CUSTOMERS
// ==========================================

vector<Customer> loadCustomers()
{
    vector<Customer> customers;

    ifstream file(CUSTOMER_FILE);

    string line;

    while (getline(file, line))
    {
        vector<string> f = split(line);

        if (f.size() == 3)
        {
            try
            {
                Customer c;

                c.id = stoi(f[0]);
                c.name = f[1];
                c.phone = f[2];

                customers.push_back(c);
            }
            catch (...)
            {
            }
        }
    }

    file.close();

    return customers;
}

void saveCustomers(vector<Customer> customers)
{
    ofstream file(CUSTOMER_FILE);

    for (int i = 0; i < (int)customers.size(); i++)
    {
        file << customers[i].id << "|"
            << customers[i].name << "|"
            << customers[i].phone << "\n";
    }

    file.close();
}

// ==========================================
// LOAD AND SAVE SALES
// ==========================================

vector<Sale> loadSales()
{
    vector<Sale> sales;

    ifstream file(SALE_FILE);

    string line;

    while (getline(file, line))
    {
        vector<string> f = split(line);

        if (f.size() == 6)
        {
            try
            {
                Sale s;

                s.id = stoi(f[0]);
                s.customerId = stoi(f[1]);
                s.date = f[2];
                s.subtotal = stod(f[3]);
                s.discount = stod(f[4]);
                s.total = stod(f[5]);

                sales.push_back(s);
            }
            catch (...)
            {
            }
        }
    }

    file.close();

    return sales;
}

void saveSales(vector<Sale> sales)
{
    ofstream file(SALE_FILE);

    for (int i = 0; i < (int)sales.size(); i++)
    {
        Sale s = sales[i];

        file << s.id << "|"
            << s.customerId << "|"
            << s.date << "|"
            << s.subtotal << "|"
            << s.discount << "|"
            << s.total << "\n";
    }

    file.close();
}

// ==========================================
// LOAD AND SAVE SALE ITEMS
// ==========================================

vector<SaleItem> loadSaleItems()
{
    vector<SaleItem> items;

    ifstream file(SALE_ITEM_FILE);

    string line;

    while (getline(file, line))
    {
        vector<string> f = split(line);

        if (f.size() == 6)
        {
            try
            {
                SaleItem item;

                item.id = stoi(f[0]);
                item.saleId = stoi(f[1]);
                item.productId = stoi(f[2]);
                item.quantity = stoi(f[3]);
                item.sellingPrice = stod(f[4]);
                item.purchasePrice = stod(f[5]);

                items.push_back(item);
            }
            catch (...)
            {
            }
        }
    }

    file.close();

    return items;
}

void saveSaleItems(vector<SaleItem> items)
{
    ofstream file(SALE_ITEM_FILE);

    for (int i = 0; i < (int)items.size(); i++)
    {
        SaleItem item = items[i];

        file << item.id << "|"
            << item.saleId << "|"
            << item.productId << "|"
            << item.quantity << "|"
            << item.sellingPrice << "|"
            << item.purchasePrice << "\n";
    }

    file.close();
}

// ==========================================
// LOAD AND SAVE RETURNS
// ==========================================

vector<ReturnRecord> loadReturns()
{
    vector<ReturnRecord> returns;

    ifstream file(RETURN_FILE);

    string line;

    while (getline(file, line))
    {
        vector<string> f = split(line);

        if (f.size() == 7)
        {
            try
            {
                ReturnRecord r;

                r.id = stoi(f[0]);
                r.saleItemId = stoi(f[1]);
                r.quantity = stoi(f[2]);
                r.refund = stod(f[3]);
                r.purchasePrice = stod(f[4]);
                r.reason = f[5];
                r.date = f[6];

                returns.push_back(r);
            }
            catch (...)
            {
            }
        }
    }

    file.close();

    return returns;
}

void saveReturns(vector<ReturnRecord> returns)
{
    ofstream file(RETURN_FILE);

    for (int i = 0; i < (int)returns.size(); i++)
    {
        ReturnRecord r = returns[i];

        file << r.id << "|"
            << r.saleItemId << "|"
            << r.quantity << "|"
            << r.refund << "|"
            << r.purchasePrice << "|"
            << r.reason << "|"
            << r.date << "\n";
    }

    file.close();
}

// ==========================================
// SEARCH FUNCTIONS
// ==========================================

int findProduct(vector<Product> products, int id)
{
    for (int i = 0; i < (int)products.size(); i++)
    {
        if (products[i].id == id && products[i].active)
            return i;
    }

    return -1;
}

int findCustomer(vector<Customer> customers, int id)
{
    for (int i = 0; i < (int)customers.size(); i++)
    {
        if (customers[i].id == id)
            return i;
    }

    return -1;
}

// ==========================================
// DISPLAY PRODUCTS
// ==========================================

void displayProducts(vector<Product> products)
{
    cout << "\n================ PRODUCT LIST ================\n";

    cout << left
        << setw(5) << "ID"
        << setw(20) << "Name"
        << setw(12) << "Code"
        << setw(10) << "Size"
        << setw(12) << "Color"
        << setw(8) << "Stock"
        << setw(12) << "Price" << "\n";

    cout << string(79, '-') << "\n";

    for (int i = 0; i < (int)products.size(); i++)
    {
        Product p = products[i];

        if (p.active)
        {
            cout << left
                << setw(5) << p.id
                << setw(20) << p.name.substr(0, 19)
                << setw(12) << p.code
                << setw(10) << p.size
                << setw(12) << p.color
                << setw(8) << p.stock
                << fixed << setprecision(2)
                << p.sellingPrice << "\n";
        }
    }
}

// ==========================================
// PRODUCT MANAGEMENT
// ==========================================

void addProduct()
{
    vector<Product> products = loadProducts();

    Product p;

    p.id = nextProductID(products);

    cout << "\n========== ADD NEW PRODUCT ==========\n";

    p.name = readText("Product Name: ");
    p.code = readText("Product Code: ");
    p.category = readText("Category: ");
    p.size = readText("Size (S/M/L/XL): ");
    p.color = readText("Color: ");

    p.stock = readInt("Initial Stock: ");
    p.purchasePrice = readDouble("Purchase Price: Rs. ");
    p.sellingPrice = readDouble("Selling Price: Rs. ");

    if (p.stock < 0 ||
        p.purchasePrice < 0 ||
        p.sellingPrice < 0)
    {
        cout << "\nInvalid negative value. Product not added.\n";
        return;
    }

    p.active = true;

    products.push_back(p);

    saveProducts(products);

    cout << "\nProduct added successfully!";
    cout << "\nProduct ID: " << p.id << "\n";
}

void searchProduct()
{
    vector<Product> products = loadProducts();

    int id = readInt("\nEnter Product ID: ");

    int index = findProduct(products, id);

    if (index == -1)
    {
        cout << "\nProduct not found!\n";
        return;
    }

    Product p = products[index];

    cout << "\nProduct Name: " << p.name;
    cout << "\nCode: " << p.code;
    cout << "\nCategory: " << p.category;
    cout << "\nSize: " << p.size;
    cout << "\nColor: " << p.color;
    cout << "\nStock: " << p.stock;
    cout << "\nPurchase Price: Rs. " << p.purchasePrice;
    cout << "\nSelling Price: Rs. " << p.sellingPrice << "\n";
}

void updateProduct()
{
    vector<Product> products = loadProducts();

    int id = readInt("\nEnter Product ID to update: ");

    int index = findProduct(products, id);

    if (index == -1)
    {
        cout << "\nProduct not found!\n";
        return;
    }

    Product& p = products[index];

    cout << "\n1. Update Name";
    cout << "\n2. Update Selling Price";
    cout << "\n3. Update Purchase Price";
    cout << "\n4. Update Category";

    int choice = readInt("\nEnter choice: ");

    if (choice == 1)
        p.name = readText("New Name: ");

    else if (choice == 2)
    {
        double price = readDouble("New Selling Price: ");

        if (price < 0)
        {
            cout << "Invalid price.\n";
            return;
        }

        p.sellingPrice = price;
    }
    else if (choice == 3)
    {
        double price = readDouble("New Purchase Price: ");

        if (price < 0)
        {
            cout << "Invalid price.\n";
            return;
        }

        p.purchasePrice = price;
    }
    else if (choice == 4)
        p.category = readText("New Category: ");

    else
    {
        cout << "\nInvalid choice!\n";
        return;
    }

    saveProducts(products);

    cout << "\nProduct updated successfully!\n";
}

void deactivateProduct()
{
    vector<Product> products = loadProducts();

    int id = readInt("\nEnter Product ID: ");

    int index = findProduct(products, id);

    if (index == -1)
    {
        cout << "\nProduct not found!\n";
        return;
    }

    products[index].active = false;

    saveProducts(products);

    cout << "\nProduct deactivated successfully!\n";
}

void productManagement()
{
    int choice;

    do
    {
        cout << "\n========== PRODUCT MANAGEMENT ==========\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Search Product\n";
        cout << "4. Update Product\n";
        cout << "5. Deactivate Product\n";
        cout << "0. Back to Main Menu\n";

        choice = readInt("Enter choice: ");

        if (choice == 1)
            addProduct();

        else if (choice == 2)
            displayProducts(loadProducts());

        else if (choice == 3)
            searchProduct();

        else if (choice == 4)
            updateProduct();

        else if (choice == 5)
            deactivateProduct();

        else if (choice != 0)
            cout << "\nInvalid choice!\n";

    } while (choice != 0);
}

// ==========================================
// INVENTORY MANAGEMENT
// ==========================================

void inventoryManagement()
{
    int choice;

    do
    {
        cout << "\n========== INVENTORY MANAGEMENT ==========\n";
        cout << "1. View Stock\n";
        cout << "2. Add Stock\n";
        cout << "3. Remove Stock\n";
        cout << "4. Low Stock Products\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        vector<Product> products = loadProducts();

        if (choice == 1)
        {
            displayProducts(products);
        }

        else if (choice == 2 || choice == 3)
        {
            int id = readInt("\nEnter Product ID: ");

            int index = findProduct(products, id);

            if (index == -1)
            {
                cout << "\nProduct not found!\n";
                continue;
            }

            int quantity = readInt("Enter Quantity: ");

            if (quantity <= 0)
            {
                cout << "\nInvalid quantity!\n";
                continue;
            }

            if (choice == 2)
            {
                products[index].stock += quantity;
                cout << "\nStock added successfully!\n";
            }
            else
            {
                if (quantity > products[index].stock)
                {
                    cout << "\nNot enough stock!\n";
                    continue;
                }

                products[index].stock -= quantity;

                cout << "\nStock removed successfully!\n";
            }

            saveProducts(products);
        }

        else if (choice == 4)
        {
            cout << "\n========== LOW STOCK PRODUCTS ==========\n";

            for (int i = 0; i < (int)products.size(); i++)
            {
                if (products[i].active && products[i].stock <= 5)
                {
                    cout << products[i].name
                        << " | Stock: "
                        << products[i].stock << "\n";
                }
            }
        }

        else if (choice != 0)
            cout << "\nInvalid choice!\n";

    } while (choice != 0);
}

// ==========================================
// CUSTOMER MANAGEMENT
// ==========================================

void customerManagement()
{
    int choice;

    do
    {
        cout << "\n========== CUSTOMER MANAGEMENT ==========\n";
        cout << "1. Add Customer\n";
        cout << "2. View Customers\n";
        cout << "3. Search Customer\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        vector<Customer> customers = loadCustomers();

        if (choice == 1)
        {
            Customer c;

            c.id = nextCustomerID(customers);

            c.name = readText("Customer Name: ");
            c.phone = readText("Phone Number: ");

            customers.push_back(c);

            saveCustomers(customers);

            cout << "\nCustomer added successfully!";
            cout << "\nCustomer ID: " << c.id << "\n";
        }

        else if (choice == 2)
        {
            cout << "\n========== CUSTOMERS ==========\n";

            for (int i = 0; i < (int)customers.size(); i++)
            {
                cout << customers[i].id << " | "
                    << customers[i].name << " | "
                    << customers[i].phone << "\n";
            }
        }

        else if (choice == 3)
        {
            int id = readInt("Enter Customer ID: ");

            int index = findCustomer(customers, id);

            if (index == -1)
                cout << "\nCustomer not found!\n";

            else
            {
                cout << "\nName: " << customers[index].name;
                cout << "\nPhone: " << customers[index].phone << "\n";
            }
        }

        else if (choice != 0)
            cout << "\nInvalid choice!\n";

    } while (choice != 0);
}

// ==========================================
// SALES AND BILLING
// ==========================================

double makeSale()
{
    vector<Product> products = loadProducts();
    vector<Customer> customers = loadCustomers();
    vector<Sale> sales = loadSales();
    vector<SaleItem> items = loadSaleItems();

    vector<CartItem> cart;

    if (products.empty())
    {
        cout << "\nNo products available!\n";
        return 0;
    }

    cout << "\n========== NEW SALE ==========\n";

    displayProducts(products);

    int customerId = readInt("\nEnter Customer ID (0 for walk-in): ");

    if (customerId != 0 && findCustomer(customers, customerId) == -1)
    {
        cout << "\nCustomer not found!\n";
        return 0;
    }

    int choice;

    do
    {
        int productId = readInt("\nEnter Product ID (0 to finish): ");

        if (productId == 0)
            break;

        int index = findProduct(products, productId);

        if (index == -1)
        {
            cout << "\nInvalid Product ID!\n";
            continue;
        }

        int quantity = readInt("Enter Quantity: ");

        if (quantity <= 0)
        {
            cout << "\nInvalid quantity!\n";
            continue;
        }

        int alreadyInCart = 0;

        for (int i = 0; i < (int)cart.size(); i++)
        {
            if (cart[i].productId == productId)
                alreadyInCart += cart[i].quantity;
        }

        if (quantity + alreadyInCart > products[index].stock)
        {
            cout << "\nInsufficient stock!\n";
            continue;
        }

        bool found = false;

        for (int i = 0; i < (int)cart.size(); i++)
        {
            if (cart[i].productId == productId)
            {
                cart[i].quantity += quantity;
                found = true;
                break;
            }
        }

        if (!found)
        {
            CartItem item;

            item.productId = productId;
            item.quantity = quantity;
            item.sellingPrice = products[index].sellingPrice;
            item.purchasePrice = products[index].purchasePrice;

            cart.push_back(item);
        }

        cout << "\nProduct added to cart!\n";

    } while (true);

    if (cart.empty())
    {
        cout << "\nCart is empty. Sale cancelled.\n";
        return 0;
    }

    double subtotal = 0;

    cout << "\n========== CART ==========\n";

    for (int i = 0; i < (int)cart.size(); i++)
    {
        double amount = cart[i].quantity * cart[i].sellingPrice;

        subtotal += amount;

        cout << "Product ID: " << cart[i].productId
            << " | Quantity: " << cart[i].quantity
            << " | Amount: Rs. " << amount << "\n";
    }

    cout << "\nSubtotal: Rs. " << subtotal << "\n";

    double discountRate = readDouble("Discount Percentage: ");

    if (discountRate < 0 || discountRate > 100)
    {
        cout << "\nInvalid discount!\n";
        return 0;
    }

    double discount = subtotal * discountRate / 100;
    double total = subtotal - discount;

    cout << "\nDiscount: Rs. " << discount;
    cout << "\nFinal Bill: Rs. " << total << "\n";

    int confirm = readInt("\nConfirm Sale? (1=Yes, 0=No): ");

    if (confirm != 1)
    {
        cout << "\nSale cancelled!\n";
        return 0;
    }

    // Create sale record

    Sale sale;

    sale.id = nextSaleID(sales);
    sale.customerId = customerId;
    sale.date = getDate();
    sale.subtotal = subtotal;
    sale.discount = discount;
    sale.total = total;

    sales.push_back(sale);

    // Save sale items and update stock

    int itemID = nextSaleItemID(items);

    for (int i = 0; i < (int)cart.size(); i++)
    {
        SaleItem item;

        item.id = itemID++;
        item.saleId = sale.id;
        item.productId = cart[i].productId;
        item.quantity = cart[i].quantity;
        item.sellingPrice = cart[i].sellingPrice;
        item.purchasePrice = cart[i].purchasePrice;

        items.push_back(item);

        int index = findProduct(products, cart[i].productId);

        if (index != -1)
        {
            products[index].stock -= cart[i].quantity;
        }
    }

    saveProducts(products);
    saveSales(sales);
    saveSaleItems(items);

    // Print invoice

    cout << "\n\n========================================\n";
    cout << "              STYLEPOS INVOICE\n";
    cout << "========================================\n";

    cout << "Invoice Number: " << sale.id << "\n";
    cout << "Date: " << sale.date << "\n";
    cout << "Customer ID: " << sale.customerId << "\n";

    cout << "----------------------------------------\n";

    for (int i = 0; i < (int)cart.size(); i++)
    {
        int index = findProduct(products, cart[i].productId);

        cout << "Product ID: " << cart[i].productId
            << " | Quantity: " << cart[i].quantity
            << " | Price: Rs. " << cart[i].sellingPrice
            << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "Subtotal: Rs. " << subtotal << "\n";
    cout << "Discount: Rs. " << discount << "\n";
    cout << "TOTAL: Rs. " << total << "\n";
    cout << "========================================\n";
    cout << "          THANK YOU FOR SHOPPING!\n";
    cout << "========================================\n";

    return total;
}

void salesBilling()
{
    makeSale();
}

// ==========================================
// RETURNS
// ==========================================

double processReturn()
{
    vector<SaleItem> items = loadSaleItems();
    vector<Sale> sales = loadSales();
    vector<Product> products = loadProducts();
    vector<ReturnRecord> returns = loadReturns();

    cout << "\n========== SALE ITEMS ==========\n";

    for (int i = 0; i < (int)items.size(); i++)
    {
        cout << "Sale Item ID: " << items[i].id
            << " | Invoice: " << items[i].saleId
            << " | Product: " << items[i].productId
            << " | Quantity: " << items[i].quantity
            << "\n";
    }

    int itemId = readInt("\nEnter Sale Item ID: ");

    int index = -1;

    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i].id == itemId)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "\nSale item not found!\n";
        return 0;
    }

    int alreadyReturned = 0;

    for (int i = 0; i < (int)returns.size(); i++)
    {
        if (returns[i].saleItemId == itemId)
        {
            alreadyReturned += returns[i].quantity;
        }
    }

    int availableToReturn = items[index].quantity - alreadyReturned;

    if (availableToReturn <= 0)
    {
        cout << "\nThis item has already been fully returned!\n";
        return 0;
    }

    int quantity = readInt("Quantity to Return: ");

    if (quantity <= 0 || quantity > availableToReturn)
    {
        cout << "\nInvalid return quantity!\n";
        return 0;
    }

    int productIndex = findProduct(products, items[index].productId);

    if (productIndex == -1)
    {
        cout << "\nOriginal product is no longer active!\n";
        return 0;
    }

    string reason = readText("Reason for Return: ");

    double refund = quantity * items[index].sellingPrice;

    // Create return record

    ReturnRecord r;

    r.id = nextReturnID(returns);
    r.saleItemId = itemId;
    r.quantity = quantity;
    r.refund = refund;
    r.purchasePrice = items[index].purchasePrice;
    r.reason = reason;
    r.date = getDate();

    returns.push_back(r);

    // Add returned stock

    products[productIndex].stock += quantity;

    saveReturns(returns);
    saveProducts(products);

    cout << "\nReturn processed successfully!\n";
    cout << "Refund Amount: Rs. " << refund << "\n";

    return refund;
}

// ==========================================
// RETURNS AND EXCHANGES
// ==========================================

void returnExchangeManagement()
{
    int choice;

    do
    {
        cout << "\n========== RETURNS & EXCHANGES ==========\n";
        cout << "1. Return Product\n";
        cout << "2. Exchange Product\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        if (choice == 1)
        {
            processReturn();
        }

        else if (choice == 2)
        {
            cout << "\nFirst, the original product will be returned.\n";

            double refund = processReturn();

            if (refund > 0)
            {
                cout << "\nNow select the replacement product.\n";

                double replacement = makeSale();

                if (replacement > 0)
                {
                    double difference = replacement - refund;

                    cout << "\n========== EXCHANGE SUMMARY ==========\n";

                    cout << "Old Product Refund: Rs. "
                        << refund << "\n";

                    cout << "Replacement Sale: Rs. "
                        << replacement << "\n";

                    if (difference > 0)
                        cout << "Customer Pays: Rs. " << difference << "\n";

                    else if (difference < 0)
                        cout << "Remaining Refund: Rs. " << -difference << "\n";

                    else
                        cout << "No Additional Payment Required.\n";
                }
            }
        }

        else if (choice != 0)
            cout << "\nInvalid choice!\n";

    } while (choice != 0);
}

// ==========================================
// SALES REPORTS
// ==========================================

void salesReports()
{
    vector<Sale> sales = loadSales();
    vector<SaleItem> items = loadSaleItems();
    vector<ReturnRecord> returns = loadReturns();

    double totalSales = 0;
    double totalRefunds = 0;
    double totalCost = 0;
    double returnedCost = 0;

    cout << "\n========== SALES REPORT ==========\n";

    for (int i = 0; i < (int)sales.size(); i++)
    {
        totalSales += sales[i].total;

        cout << "\nInvoice: " << sales[i].id;
        cout << " | Date: " << sales[i].date;
        cout << " | Total: Rs. " << sales[i].total;
    }

    for (int i = 0; i < (int)items.size(); i++)
    {
        totalCost += items[i].quantity * items[i].purchasePrice;
    }

    for (int i = 0; i < (int)returns.size(); i++)
    {
        totalRefunds += returns[i].refund;

        returnedCost +=
            returns[i].quantity * returns[i].purchasePrice;
    }

    double revenue = totalSales - totalRefunds;
    double cost = totalCost - returnedCost;
    double profit = revenue - cost;

    cout << "\n\n========================================\n";
    cout << "             BUSINESS SUMMARY\n";
    cout << "========================================\n";

    cout << fixed << setprecision(2);

    cout << "Total Sales: Rs. " << totalSales << "\n";
    cout << "Total Refunds: Rs. " << totalRefunds << "\n";
    cout << "Net Revenue: Rs. " << revenue << "\n";
    cout << "Cost of Goods Sold: Rs. " << cost << "\n";
    cout << "Gross Profit: Rs. " << profit << "\n";

    cout << "========================================\n";
}

// ==========================================
// LOGIN
// ==========================================

bool login()
{
    string username;
    string password;

    cout << "\n========== STYLEPOS LOGIN ==========\n";

    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);

    // Default demonstration credentials

    if (username == "admin" && password == "admin123")
    {
        cout << "\nLogin Successful!\n";
        return true;
    }

    cout << "\nIncorrect Username or Password!\n";

    return false;
}

// ==========================================
// MAIN MENU
// ==========================================

void mainMenu()
{
    int choice;

    do
    {
        cout << "\n\n";
        cout << "========================================\n";
        cout << "                 STYLEPOS\n";
        cout << "       FASHION STORE MANAGEMENT SYSTEM\n";
        cout << "========================================\n";

        cout << "1. Product Management\n";
        cout << "2. Inventory Management\n";
        cout << "3. Customer Management\n";
        cout << "4. Sales & Billing\n";
        cout << "5. Returns & Exchanges\n";
        cout << "6. Sales Reports\n";
        cout << "7. Exit\n";

        cout << "========================================\n";

        choice = readInt("Enter Your Choice: ");

        if (choice == 1)
            productManagement();

        else if (choice == 2)
            inventoryManagement();

        else if (choice == 3)
            customerManagement();

        else if (choice == 4)
            salesBilling();

        else if (choice == 5)
            returnExchangeManagement();

        else if (choice == 6)
            salesReports();

        else if (choice == 7)
            cout << "\nThank you for using StylePOS!\n";

        else
            cout << "\nInvalid Choice! Try Again.\n";

        if (choice != 7)
            pauseScreen();

    } while (choice != 7);
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main()
{
    cout << "========================================\n";
    cout << "          WELCOME TO STYLEPOS\n";
    cout << "========================================\n";

    if (login())
    {
        mainMenu();
    }

    else
    {
        cout << "\nAccess Denied!\n";
    }

    return 0;
}
