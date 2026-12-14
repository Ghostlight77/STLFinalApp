#include <iostream>
#include "system.h"

using namespace std;

int main() {
    ManufacturingSystem system;
    system.load_data();

    int choice = 0;
    while (choice != 12) {
        cout << "\nMANUFACTURING WORK ORDER SYSTEM\n";
        cout << "1.  View Work Orders\n";
        cout << "2.  View Products\n";
        cout << "3.  View Workstations\n";
        cout << "4.  Create Work Order\n";
        cout << "5.  Search Work Orders\n";
        cout << "6.  Assign Work Order to Workstation\n";
        cout << "7.  Update Production Progress\n";
        cout << "8.  Update Work Order Status or Priority\n";
        cout << "9.  Sort Work Orders\n";
        cout << "10. Filter Work Orders\n";
        cout << "11. Generate & Export Report\n";
        cout << "12. Save & Exit\n";

        choice = get_input<int>("Select an option (1-12): ");

        if (choice == 1) system.view_work_orders();
        else if (choice == 2) system.view_products();
        else if (choice == 3) system.view_workstations();
        else if (choice == 4) system.create_work_order();
        else if (choice == 5) system.search_work_orders();
        else if (choice == 6) system.assign_work_order();
        else if (choice == 7) system.update_progress();
        else if (choice == 8) system.update_status_or_priority();
        else if (choice == 9) system.sort_work_orders();
        else if (choice == 10) system.filter_work_orders();
        else if (choice == 11) {
            system.generate_report();
            string save_rep = get_input<string>("Export report to file? (y/n): ");
            if (save_rep == "y" || save_rep == "Y") {
                system.export_report("manufacturing_report.txt");
            }
        }
        else if (choice == 12) {
            system.save_data();
            cout << "Goodbye!\n";
        }
        else {
            cout << "Invalid choice. Pick 1-12.\n";
        }
    }

    return 0;
}
