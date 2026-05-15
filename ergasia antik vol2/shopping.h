#ifndef SHOPPING_H
#define SHOPPING_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
using namespace std;

#define N 100

// Item Class
class Item
{
private:
    int itemNo;
    char itemDesc[21];
    float itemPrice;

public:
    Item();
    Item(int itemNo1, char itemDesc1[], float itemPrice1);
    void readData();
    void setData(int itemNo1, char itemDesc1[], float itemPrice1);
    void printData();
    int getItemNo();
    char* getItemDesc();
    float getItemPrice();
};

// Customer Class
class Customer
{
private:
    int custNo;
    char custName[21];
    char custEmail[21];

public:
    Customer();
    Customer(int custNo1, char custName1[], char custEmail1[]);
    void readData();
    void setData(int custNo1, char custName1[], char custEmail1[]);
    void printData();
    int getCustNo();
    char* getCustName();
    char* getCustEmail();
};

// Order Class
class Order : public Customer, public Item
{
private:
    int orderNo;
    char orderDate[11];
    float totalAmount;

public:
    Order();
    Order(int orderNo1, char orderDate1[], float totalAmount1,
          int custNo1, char custName1[], char custEmail1[],
          int itemNo1, char itemDesc1[], float itemPrice1);
    void readData();
    void setData(int orderNo1, char orderDate1[], float totalAmount1,
                 int custNo1, char custName1[], char custEmail1[],
                 int itemNo1, char itemDesc1[], float itemPrice1);
    void printData();
    int getOrderNo();
    char* getOrderDate();
    float getTotalAmount();
    void buyItem(float price, int qty);
    int shippingCost();
};

// Function declarations
int fileToArr(ifstream &fin, Item p[]);
int itemMenu(Item p[], int n);
int searchItem(Item p[], int n, int searchCode);

#endif
