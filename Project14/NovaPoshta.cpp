#include "NovaPoshta.h"

NovaPoshta::NovaPoshta()
{
    size = 0;
    services = nullptr;

    lastOrderName = "";
    lastOrderPrice = 0.0;
    orderDelivered = false;

    loadServicesFromFile();
}

NovaPoshta::~NovaPoshta()
{
    delete[] services;
}

void NovaPoshta::printServices() const
{
    cout << "\n--- Postal Services ---\n";

    if (size == 0)
    {
        cout << "No services available.\n";
        return;
    }

    for (size_t i = 0; i < size; i++)
        cout << i + 1 << ". " << services[i] << endl;
}

void NovaPoshta::addService()
{
    string s;
    cout << "Enter new service: ";
    cin.ignore();
    getline(cin, s);

    string* temp = new string[size + 1];

    for (size_t i = 0; i < size; i++)
        temp[i] = services[i];

    temp[size] = s;

    delete[] services;
    services = temp;
    size++;

    cout << "Service added successfully!\n";
}

void NovaPoshta::deleteService()
{
    printServices();

    if (size == 0) return;

    cout << "\nEnter service number to delete: ";
    int num;
    cin >> num;

    if (num < 1 || num > size)
    {
        cout << "Invalid service!\n";
        return;
    }

    string* temp = new string[size - 1];

    for (size_t i = 0, j = 0; i < size; i++)
        if (i != num - 1)
            temp[j++] = services[i];

    delete[] services;
    services = temp;
    size--;

    cout << "Service removed.\n";
}

void NovaPoshta::editService()
{
    printServices();

    cout << "\nEnter service number to edit: ";
    int n;
    cin >> n;

    if (n < 1 || n > size)
    {
        cout << "Invalid number!\n";
        return;
    }

    cin.ignore();
    cout << "Enter new service name: ";
    getline(cin, services[n - 1]);

    cout << "Service updated!\n";
}

void NovaPoshta::acceptOrder()
{
    cout << "\n--- Accepting new shipment ---\n";

    cin.ignore();
    cout << "Enter parcel name: ";
    getline(cin, lastOrderName);

    cout << "Enter delivery price: ";
    cin >> lastOrderPrice;

    orderDelivered = false;

    cout << "\n--- Receipt ---\n";
    cout << "Parcel: " << lastOrderName << endl;
    cout << "Price: " << lastOrderPrice << " UAH\n";
    cout << "Status: Registered in database\n";

    cout << "\nOrder successfully accepted!\n";
}

void NovaPoshta::markAsDelivered()
{
    if (lastOrderName == "")
    {
        cout << "No orders yet!\n";
        return;
    }

    orderDelivered = true;
    cout << "Order marked as delivered!\n";
}

void NovaPoshta::saveToFile() const
{
    ofstream fout("orders.txt", ios::app);

    if (!fout.is_open())
    {
        cout << "Cannot open file!\n";
        return;
    }

    fout << lastOrderName << ";" << lastOrderPrice << ";" << orderDelivered << endl;

    fout.close();
    cout << "Order saved to file.\n";
}

void NovaPoshta::saveCompletedToFile() const
{
    if (!orderDelivered)
    {
        cout << "Order is NOT delivered yet.\n";
        return;
    }

    ofstream fout("completed_orders.txt", ios::app);

    fout << lastOrderName << ";" << lastOrderPrice << endl;

    fout.close();
    cout << "Completed order saved.\n";
}

void NovaPoshta::loadServicesFromFile()
{
    ifstream fin("services.txt");

    if (!fin.is_open())
    {
        size = 3;
        services = new string[size];
        services[0] = "Delivery within Ukraine";
        services[1] = "Cargo delivery";
        services[2] = "International shipping";
        return;
    }

    string line;
    size_t count = 0;

    while (getline(fin, line))
        count++;

    fin.clear();
    fin.seekg(0);

    services = new string[count];
    size = count;

    for (size_t i = 0; i < count; i++)
        getline(fin, services[i]);

    fin.close();
}
