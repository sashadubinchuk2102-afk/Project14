#include "NovaPoshta.h"

int main()
{
    NovaPoshta np;
    int choice;

    while (true)
    {
        cout << "\nNOVA POSHTA SYSTEM\n";
        cout << "1. Show services\n";
        cout << "2. Add a service\n";
        cout << "3. Delete a service\n";
        cout << "4. Edit a service\n";
        cout << "5. Accept new shipment\n";
        cout << "6. Mark as delivered\n";
        cout << "7. Save order to file\n";
        cout << "8. Save completed order\n";
        cout << "0. Exit\n";

        cout << "\nChoice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: np.printServices(); break;
        case 2: np.addService(); break;
        case 3: np.deleteService(); break;
        case 4: np.editService(); break;
        case 5: np.acceptOrder(); break;
        case 6: np.markAsDelivered(); break;
        case 7: np.saveToFile(); break;
        case 8: np.saveCompletedToFile(); break;

        case 0:
            cout << "Goodbye!\n";
            return 0;

        default:
            cout << "Invalid option!\n";
        }

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
}
