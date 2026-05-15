#include "shopping.h"

// ===== ITEM CLASS IMPLEMENTATION =====
Item::Item()
{
    itemNo = 0;
    strcpy(itemDesc, "");
    itemPrice = 0.0;
}

Item::Item(int itemNo1, char itemDesc1[], float itemPrice1)
{
    itemNo = itemNo1;
    strcpy(itemDesc, itemDesc1);
    itemPrice = itemPrice1;
}

void Item::readData()
{
    cout << "Dose Item No: ";
    cin >> itemNo;
    cout << "Dose Item Description: ";
    cin.ignore();
    cin.getline(itemDesc, 21);
    cout << "Dose Item Price: ";
    cin >> itemPrice;
}

void Item::setData(int itemNo1, char itemDesc1[], float itemPrice1)
{
    itemNo = itemNo1;
    strcpy(itemDesc, itemDesc1);
    itemPrice = itemPrice1;
}

void Item::printData()
{
    cout << "Item No: " << itemNo << endl;
    cout << "Item Description: " << itemDesc << endl;
    cout << "Item Price: " << itemPrice << endl;
}

int Item::getItemNo()
{
    return itemNo;
}

char* Item::getItemDesc()
{
    return itemDesc;
}

float Item::getItemPrice()
{
    return itemPrice;
}

// ===== CUSTOMER CLASS IMPLEMENTATION =====
Customer::Customer()
{
    custNo = 0;
    strcpy(custName, "");
    strcpy(custEmail, "");
}

Customer::Customer(int custNo1, char custName1[], char custEmail1[])
{
    custNo = custNo1;
    strcpy(custName, custName1);
    strcpy(custEmail, custEmail1);
}

void Customer::readData()
{
    cout << "Dose Customer No: ";
    cin >> custNo;
    cout << "Dose Customer Name: ";
    cin.ignore();
    cin.getline(custName, 21);
    cout << "Dose Customer Email: ";
    cin.getline(custEmail, 21);
}

void Customer::setData(int custNo1, char custName1[], char custEmail1[])
{
    custNo = custNo1;
    strcpy(custName, custName1);
    strcpy(custEmail, custEmail1);
}

void Customer::printData()
{
    cout << "Customer No: " << custNo << endl;
    cout << "Customer Name: " << custName << endl;
    cout << "Customer Email: " << custEmail << endl;
}

int Customer::getCustNo()
{
    return custNo;
}

char* Customer::getCustName()
{
    return custName;
}

char* Customer::getCustEmail()
{
    return custEmail;
}

// ===== ORDER CLASS IMPLEMENTATION =====
Order::Order()
{
    orderNo = 0;
    strcpy(orderDate, "");
    totalAmount = 0.0;
}

Order::Order(int orderNo1, char orderDate1[], float totalAmount1,
             int custNo1, char custName1[], char custEmail1[],
             int itemNo1, char itemDesc1[], float itemPrice1)
    : Customer(custNo1, custName1, custEmail1), Item(itemNo1, itemDesc1, itemPrice1)
{
    orderNo = orderNo1;
    strcpy(orderDate, orderDate1);
    totalAmount = totalAmount1;
}

void Order::readData()
{
    Customer::readData();
    cout << "Dose Order No: ";
    cin >> orderNo;
    cout << "Dose Order Date (dd/mm/yyyy): ";
    cin.ignore();
    cin.getline(orderDate, 11);
}

void Order::setData(int orderNo1, char orderDate1[], float totalAmount1,
                    int custNo1, char custName1[], char custEmail1[],
                    int itemNo1, char itemDesc1[], float itemPrice1)
{
    Customer::setData(custNo1, custName1, custEmail1);
    Item::setData(itemNo1, itemDesc1, itemPrice1);
    orderNo = orderNo1;
    strcpy(orderDate, orderDate1);
    totalAmount = totalAmount1;
}

void Order::printData()
{
    cout << "Customer No: " << getCustNo() << endl;
    cout << "Customer Name: " << getCustName() << endl;
    cout << "Customer Email: " << getCustEmail() << endl;
    cout << "Order No: " << orderNo << endl;
    cout << "Order Date: " << orderDate << endl;
}

int Order::getOrderNo()
{
    return orderNo;
}

char* Order::getOrderDate()
{
    return orderDate;
}

float Order::getTotalAmount()
{
    return totalAmount;
}

void Order::buyItem(float price, int qty)
{
    totalAmount += (price * qty);
}

int Order::shippingCost()
{
    if (totalAmount > 200)
        return 0;
    else
        return 20;
}

// ===== HELPER FUNCTIONS =====
int fileToArr(ifstream &fin, Item p[])
{
    int itemNo;
    char itemDesc[21];
    float itemPrice;
    int count = 0;

    while (fin >> itemNo && count < N)
    {
        fin.ignore();  // Ignore space after itemNo
        fin.getline(itemDesc, 21, '\t');  // Read description until tab
        fin >> itemPrice;  // Read price
        fin.ignore();  // Ignore newline
        p[count].setData(itemNo, itemDesc, itemPrice);
        count++;
    }

    return count;
}

int itemMenu(Item p[], int n)
{
    cout << "\nLISTA DIATHESIMWN PROIONTΩN" << endl;
    cout << "=============================" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << p[i].getItemNo() << ", " << p[i].getItemDesc() << " , " << fixed << setprecision(2) << p[i].getItemPrice() << endl;
    }

    int searchCode;
    cout << "\nDwse kwdiko proiontos gia agora (0 gia telos): ";
    cin >> searchCode;

    if (searchCode == 0)
        cout << "...O kodikos den yparxei sti lista!" << endl;

    return searchCode;
}

int searchItem(Item p[], int n, int searchCode)
{
    for (int i = 0; i < n; i++)
    {
        if (p[i].getItemNo() == searchCode)
            return i;
    }
    return -1;
}

// ===== MAIN PROGRAM =====
int main()
{
    Item itemArr[N];
    Order order;
    
    // Open input and output files
    ifstream infile("ITEMS.TXT");
    ofstream outfile("ORDERS.TXT");

    // Check if infile opened successfully
    if (!infile)
    {
        cout << "Dose file error!" << endl;
        return 1;
    }

    // Load items from file
    int numItems = fileToArr(infile, itemArr);
    infile.close();

    // Input customer details and order details
    order.readData();

    // Write customer details and order details to output file
    outfile << "Dose Customer No   : " << order.getCustNo() << endl;
    outfile << "Dose Customer Name : " << order.getCustName() << endl;
    outfile << "Dose Customer Email: " << order.getCustEmail() << endl;
    outfile << "Dose Order No   : " << order.getOrderNo() << endl;
    outfile << "Dose Order Date: " << order.getOrderDate() << endl << endl;

    // Write headings
    outfile << "Kwdikos    Perigrafi                 Posotita  Timi      Axia" << endl;
    outfile << "=======    ====================     ========  ======    ======" << endl;

    // Shopping loop
    int searchCode;
    while (true)
    {
        // Get item code from menu
        searchCode = itemMenu(itemArr, numItems);

        // Check if user wants to exit (sNo != 0 means continue)
        if (searchCode == 0)
            break;

        // Search for item in array
        int index = searchItem(itemArr, numItems, searchCode);

        // Check if item found (pos = -1 means not found)
        if (index == -1)
        {
            cout << "...O kodikos den yparxei sti lista!" << endl;
            continue;
        }

        // Input quantity
        int qty;
        cout << "Dose posotita: ";
        cin >> qty;
        cout << "...H agora egine, synexiste..." << endl << endl;

        // Buy item and calculate totals
        float itemPrice = itemArr[index].getItemPrice();
        float itemTotal = itemPrice * qty;
        order.buyItem(itemPrice, qty);

        // Write purchase details
        outfile << setw(7) << searchCode << "    " 
                << setw(20) << itemArr[index].getItemDesc() << "  "
                << setw(8) << qty << "    " 
                << setw(6) << fixed << setprecision(2) << itemPrice << "  "
                << setw(6) << fixed << setprecision(2) << itemTotal << endl;
    }

    // Write total details
    int shipping = order.shippingCost();
    float totalWithShipping = order.getTotalAmount() + shipping;

    outfile << endl;
    outfile << "Synoliko poso agorwn: " << fixed << setprecision(2) << order.getTotalAmount() << endl;
    outfile << "Metaforika         : " << shipping << endl;
    outfile << "Synolo poso        : " << fixed << setprecision(2) << totalWithShipping << endl;

    // Close files
    infile.close();
    outfile.close();

    cout << endl << "....Telos agorwn!" << endl;

    return 0;
}
