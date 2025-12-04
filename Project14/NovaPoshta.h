#pragma once
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class NovaPoshta
{
public:
    NovaPoshta();
    ~NovaPoshta();

    void printServices() const;
    void addService();
    void deleteService();
    void editService();

    void acceptOrder();
    void markAsDelivered();

    void saveToFile() const;
    void saveCompletedToFile() const;

    void loadServicesFromFile();

private:
    string* services;
    size_t size;

    string lastOrderName;
    double lastOrderPrice;
    bool orderDelivered;
};

