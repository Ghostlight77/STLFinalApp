#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <numeric>
#include "system.h"


using namespace std;

Product::Product() {
    product_id = "";
    name = "";
    category = "";
    est_time = 0.0;
    cost_per_unit = 0.0;
}

Product::Product(string p_id, string p_name, string p_cat, double p_time, double p_cost) {
    product_id = p_id;
    name = p_name;
    category = p_cat;
    set_time(p_time);
    set_cost(p_cost);
}

void Product::set_cost(double p_cost) {
    if (p_cost >= 0.0) {
        cost_per_unit = round(p_cost * 100.0) / 100.0;
    } else {
        throw invalid_argument("Cost can't be negative!");
    }
}

void Product::set_time(double p_time) {
    if (p_time >= 0.0) {
        est_time = p_time;
    } else {
        throw invalid_argument("Production time can't be negative!");
    }
}

string Product::get_id() const { return product_id; }
string Product::get_name() const { return name; }
string Product::get_category() const { return category; }
double Product::get_time() const { return est_time; }
double Product::get_cost() const { return cost_per_unit; }

Workstation::Workstation() {
    station_id = "";
    name = "";
    department = "";
    status = "Unavailable";
}

Workstation::Workstation(string s_id, string s_name, string s_dept, string s_status) {
    station_id = s_id;
    name = s_name;
    department = s_dept;
    status = s_status;
}

string Workstation::get_id() const { return station_id; }
string Workstation::get_name() const { return name; }
string Workstation::get_department() const { return department; }
string Workstation::get_status() const { return status; }
bool Workstation::is_available() const { return status == "Operational"; }

WorkOrder::WorkOrder() {
    order_id = "";
    product_id = "";
    qty_ordered = 0;
    qty_completed = 0;
    priority = "Low";
    status = "Pending";
    station_id = "Unassigned";
    due_date = "";
}

WorkOrder::WorkOrder(string o_id, string p_id, int ordered, int completed,
                     string prio, string stat, string s_id, string due) {
    if (ordered <= 0) {
        throw invalid_argument("Quantity ordered must be greater than zero!");
    }
    if (completed < 0 || completed > ordered) {
        throw invalid_argument("Completed quantity cannot exceed ordered quantity!");
    }
    order_id = o_id;
    product_id = p_id;
    qty_ordered = ordered;
    qty_completed = completed;
    priority = prio;
    status = stat;
    station_id = s_id;
    due_date = due;
}

string WorkOrder::get_order_id() const { return order_id; }
string WorkOrder::get_product_id() const { return product_id; }
int WorkOrder::get_qty_ordered() const { return qty_ordered; }
int WorkOrder::get_qty_completed() const { return qty_completed; }
int WorkOrder::get_qty_remaining() const { return qty_ordered - qty_completed; }
string WorkOrder::get_priority() const { return priority; }
string WorkOrder::get_status() const { return status; }
string WorkOrder::get_station_id() const { return station_id; }
string WorkOrder::get_due_date() const { return due_date; }
bool WorkOrder::is_active() const {
    return status == "Pending" || status == "In-Progress" || status == "On-Hold";
}

void WorkOrder::set_station(string s_id) {
    if (status == "Completed" || status == "Cancelled") {
        throw invalid_argument("Cannot assign a completed or cancelled order!");
    }
    station_id = s_id;
}

void WorkOrder::add_progress(int units) {
    if (status == "Completed" || status == "Cancelled") {
        throw invalid_argument("Cannot change progress on a completed or cancelled order!");
    }
    if (station_id == "Unassigned" || station_id == "") {
        throw invalid_argument("Assign a workstation before starting production!");
    }
    if (units <= 0) {
        throw invalid_argument("Units produced must be greater than zero!");
    }
    if (qty_completed + units > qty_ordered) {
        throw invalid_argument("Total completed cannot exceed quantity ordered!");
    }
    qty_completed += units;
    if (status == "Pending") {
        status = "In-Progress";
    }
}

void WorkOrder::set_priority(string new_prio) {
    if (status == "Completed" || status == "Cancelled") {
        throw invalid_argument("Cannot change priority on a completed or cancelled order!");
    }
    priority = new_prio;
}

void WorkOrder::set_status(string new_status) {
    if (status == "Completed" || status == "Cancelled") {
        throw invalid_argument("Completed or cancelled orders cannot be changed!");
    }
    if (new_status == "In-Progress" && (station_id == "Unassigned" || station_id == "")) {
        throw invalid_argument("Assign a workstation before setting status to In-Progress!");
    }
    if (new_status == "Completed" && qty_completed < qty_ordered) {
        throw invalid_argument("Cannot complete order until all units are produced!");
    }
    status = new_status;
}

void ManufacturingSystem::load_data() {
    products.clear();
    workstations.clear();
    work_orders.clear();
    order_ids.clear();

    ifstream prod_file("products.txt");
    if (prod_file) {
        string line;
        getline(prod_file, line); // skip header line
        while (getline(prod_file, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line == "") continue;

            stringstream ss(line);
            string id, name, cat, time_str, cost_str;
            getline(ss, id, '\t');
            getline(ss, name, '\t');
            getline(ss, cat, '\t');
            getline(ss, time_str, '\t');
            getline(ss, cost_str, '\t');

            if (id != "" && time_str != "" && cost_str != "") {
                products[id] = Product(id, name, cat, stod(time_str), stod(cost_str));
            }
        }
        prod_file.close();
    }

    ifstream ws_file("workstations.txt");
    if (ws_file) {
        string headers;
        getline(ws_file, headers);
        string id, name, dept, status;
        while (getline(ws_file, id, '\t')) {
            if (id == "") continue;
            getline(ws_file, name, '\t');
            getline(ws_file, dept, '\t');
            getline(ws_file, status);
            workstations[id] = Workstation(id, name, dept, status);
        }
        ws_file.close();
    }

    ifstream wo_file("workorders.txt");
    if (wo_file) {
        string headers;
        getline(wo_file, headers);
        string id, prod_id, prio, stat, ws_id, due;
        int ordered, completed;
        while (getline(wo_file, id, '\t')) {
            if (id == "") continue;
            getline(wo_file, prod_id, '\t');
            wo_file >> ordered;
            wo_file.ignore();
            wo_file >> completed;
            wo_file.ignore();
            getline(wo_file, prio, '\t');
            getline(wo_file, stat, '\t');
            getline(wo_file, ws_id, '\t');
            getline(wo_file, due);

            if (products.find(prod_id) != products.end() && order_ids.find(id) == order_ids.end()) {
                work_orders.push_back(WorkOrder(id, prod_id, ordered, completed, prio, stat, ws_id, due));
                order_ids.insert(id);
            }
        }
        wo_file.close();
    }
}

void ManufacturingSystem::save_data() const {
    ofstream wo_file("workorders.txt");
    if (!wo_file) {
        cout << "Error saving workorders.txt!\n";
        return;
    }
    wo_file << "OrderID\tProductID\tOrdered\tCompleted\tPriority\tStatus\tStationID\tDueDate\n";
    for (int i = 0; i < work_orders.size(); i++) {
        WorkOrder wo = work_orders.at(i);
        wo_file << wo.get_order_id() << "\t"
                << wo.get_product_id() << "\t"
                << wo.get_qty_ordered() << "\t"
                << wo.get_qty_completed() << "\t"
                << wo.get_priority() << "\t"
                << wo.get_status() << "\t"
                << wo.get_station_id() << "\t"
                << wo.get_due_date() << "\n";
    }
    wo_file.close();
    cout << "Data saved successfully!\n";
}

void ManufacturingSystem::view_products() const {
    cout << left << fixed << setprecision(2);
    cout << "\n" << setw(8) << "ID" << setw(26) << "NAME" << setw(20) << "CATEGORY"
         << setw(10) << "TIME(h)" << setw(10) << "COST" << endl;
    cout << "--------------------------------\n";
    for (pair<string, Product> p : products) {
        Product prod = p.second;
        cout << setw(8) << prod.get_id()
             << setw(26) << prod.get_name()
             << setw(20) << prod.get_category()
             << setw(10) << prod.get_time()
             << "$" << prod.get_cost() << endl;
    }
}

void ManufacturingSystem::view_workstations() const {
    cout << left;
    cout << "\n" << setw(10) << "ID" << setw(25) << "NAME" << setw(20) << "DEPARTMENT" << "STATUS" << endl;
    cout << "-------------------------\n";
    for (pair<string, Workstation> p : workstations) {
        Workstation ws = p.second;
        cout << setw(10) << ws.get_id()
             << setw(25) << ws.get_name()
             << setw(20) << ws.get_department()
             << ws.get_status() << endl;
    }
}

void ManufacturingSystem::view_work_orders() const {
    if (work_orders.empty()) {
        cout << "No work orders found.\n";
        return;
    }
    cout << left;
    cout << "\n" << setw(10) << "ORDER" << setw(10) << "PROD" << setw(12) << "PROGRESS"
         << setw(10) << "PRIORITY" << setw(14) << "STATUS" << setw(12) << "STATION" << "DUE DATE" << endl;
    cout << "---------------------\n";
    for (int i = 0; i < work_orders.size(); i++) {
        WorkOrder wo = work_orders.at(i);
        string prog = to_string(wo.get_qty_completed()) + "/" + to_string(wo.get_qty_ordered());
        cout << setw(10) << wo.get_order_id()
             << setw(10) << wo.get_product_id()
             << setw(12) << prog
             << setw(10) << wo.get_priority()
             << setw(14) << wo.get_status()
             << setw(12) << wo.get_station_id()
             << wo.get_due_date() << endl;
    }
}

void ManufacturingSystem::create_work_order() {
    string id = get_input<string>("Enter new Work Order ID (e.g., WO-1011): ");
    if (order_ids.find(id) != order_ids.end()) {
        cout << "Error: Work Order ID already exists!\n";
        return;
    }

    string prod_id = get_input<string>("Enter Product ID: ");
    if (products.find(prod_id) == products.end()) {
        cout << "Error: Product ID does not exist!\n";
        return;
    }

    int qty = get_input<int>("Enter Quantity Ordered: ");
    string prio = get_input<string>("Enter Priority (High/Medium/Low): ");
    string due = get_input<string>("Enter Due Date (YYYY-MM-DD): ");

    try {
        WorkOrder new_order(id, prod_id, qty, 0, prio, "Pending", "Unassigned", due);
        work_orders.push_back(new_order);
        order_ids.insert(id);
        cout << "Work order created!\n";
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void ManufacturingSystem::search_work_orders() const {
    string id = get_input<string>("Enter Work Order ID to search: ");
    auto it = find_if(work_orders.begin(), work_orders.end(), [&](WorkOrder wo) {
        return wo.get_order_id() == id;
    });

    if (it != work_orders.end()) {
        cout << "Found: " << it->get_order_id() << " | Product: " << it->get_product_id()
             << " | Progress: " << it->get_qty_completed() << "/" << it->get_qty_ordered()
             << " | Status: " << it->get_status() << " | Station: " << it->get_station_id() << "\n";
    } else {
        cout << "Work order not found.\n";
    }
}

void ManufacturingSystem::assign_work_order() {
    string id = get_input<string>("Enter Work Order ID to assign: ");
    auto it = find_if(work_orders.begin(), work_orders.end(), [&](WorkOrder wo) {
        return wo.get_order_id() == id;
    });

    if (it == work_orders.end()) {
        cout << "Work order not found.\n";
        return;
    }

    string ws_id = get_input<string>("Enter Workstation ID: ");
    if (workstations.find(ws_id) == workstations.end()) {
        cout << "Error: Workstation does not exist!\n";
        return;
    }
    if (!workstations[ws_id].is_available()) {
        cout << "Error: Workstation is unavailable or under maintenance!\n";
        return;
    }

    try {
        it->set_station(ws_id);
        cout << "Work order assigned to " << ws_id << ".\n";
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void ManufacturingSystem::update_progress() {
    string id = get_input<string>("Enter Work Order ID: ");
    auto it = find_if(work_orders.begin(), work_orders.end(), [&](WorkOrder wo) {
        return wo.get_order_id() == id;
    });

    if (it == work_orders.end()) {
        cout << "Work order not found.\n";
        return;
    }

    int units = get_input<int>("Enter additional units completed: ");
    try {
        it->add_progress(units);
        cout << "Progress updated! Now " << it->get_qty_completed() << "/" << it->get_qty_ordered() << ".\n";
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void ManufacturingSystem::update_status_or_priority() {
    string id = get_input<string>("Enter Work Order ID: ");
    auto it = find_if(work_orders.begin(), work_orders.end(), [&](WorkOrder wo) {
        return wo.get_order_id() == id;
    });

    if (it == work_orders.end()) {
        cout << "Work order not found.\n";
        return;
    }

    int choice = get_input<int>("1. Update Priority\n2. Update Status\nChoice: ");
    try {
        if (choice == 1) {
            string prio = get_input<string>("Enter new Priority (High/Medium/Low): ");
            it->set_priority(prio);
            cout << "Priority updated.\n";
        } else if (choice == 2) {
            string stat = get_input<string>("Enter new Status (Pending/In-Progress/On-Hold/Completed/Cancelled): ");
            it->set_status(stat);
            cout << "Status updated.\n";
        }
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void ManufacturingSystem::sort_work_orders() {
    int choice = get_input<int>("Sort by: 1. Due Date  2. Quantity Ordered  3. Priority\nChoice: ");
    if (choice == 1) {
        sort(work_orders.begin(), work_orders.end(), [](WorkOrder a, WorkOrder b) {
            return a.get_due_date() < b.get_due_date();
        });
    } else if (choice == 2) {
        sort(work_orders.begin(), work_orders.end(), [](WorkOrder a, WorkOrder b) {
            return a.get_qty_ordered() > b.get_qty_ordered();
        });
    } else if (choice == 3) {
        auto rank = [](string p) {
            if (p == "High") return 1;
            if (p == "Medium") return 2;
            return 3;
        };
        sort(work_orders.begin(), work_orders.end(), [&](WorkOrder a, WorkOrder b) {
            return rank(a.get_priority()) < rank(b.get_priority());
        });
    }
    cout << "Work orders sorted!\n";
    view_work_orders();
}

void ManufacturingSystem::filter_work_orders() const {
    string stat = get_input<string>("Enter Status to filter by (Pending/In-Progress/On-Hold/Completed/Cancelled): ");
    vector<WorkOrder> filtered;
    copy_if(work_orders.begin(), work_orders.end(), back_inserter(filtered), [&](WorkOrder wo) {
        return wo.get_status() == stat;
    });

    cout << left;
    cout << "\nFILTERED ORDERS (" << stat << ")\n";
    cout << setw(10) << "ORDER" << setw(10) << "PROD" << setw(12) << "PROGRESS"
         << setw(10) << "PRIORITY" << setw(12) << "STATION" << "DUE DATE" << endl;
    cout << "-------------------------------------\n";
    for (int i = 0; i < filtered.size(); i++) {
        WorkOrder wo = filtered.at(i);
        string prog = to_string(wo.get_qty_completed()) + "/" + to_string(wo.get_qty_ordered());
        cout << setw(10) << wo.get_order_id()
             << setw(10) << wo.get_product_id()
             << setw(12) << prog
             << setw(10) << wo.get_priority()
             << setw(12) << wo.get_station_id()
             << wo.get_due_date() << endl;
    }
}

void ManufacturingSystem::generate_report() const {
    int total_orders = work_orders.size();
    int high_prio_incomplete = count_if(work_orders.begin(), work_orders.end(), [](WorkOrder wo) {
        return wo.get_priority() == "High" && wo.is_active();
    });
    int total_produced = accumulate(work_orders.begin(), work_orders.end(), 0, [](int sum, WorkOrder wo) {
        return sum + wo.get_qty_completed();
    });
    int active_remaining = accumulate(work_orders.begin(), work_orders.end(), 0, [](int sum, WorkOrder wo) {
        if (wo.is_active()) {
            return sum + wo.get_qty_remaining();
        }
        return sum;
    });
    double active_cost = accumulate(work_orders.begin(), work_orders.end(), 0.0, [&](double sum, WorkOrder wo) {
        if (wo.is_active() && products.find(wo.get_product_id()) != products.end()) {
            Product prod = products.at(wo.get_product_id());
            return sum + (wo.get_qty_ordered() * prod.get_cost());
        }
        return sum;
    });
    int total_ordered = accumulate(work_orders.begin(), work_orders.end(), 0, [](int sum, WorkOrder wo) {
        return sum + wo.get_qty_ordered();
    });
    double avg_ordered = 0.0;
    if (total_orders > 0) {
        avg_ordered = (double)total_ordered / total_orders;
    }

    map<string, int> by_status;
    map<string, int> active_by_station;
    for (int i = 0; i < work_orders.size(); i++) {
        WorkOrder wo = work_orders.at(i);
        by_status[wo.get_status()]++;
        if (wo.is_active()) {
            active_by_station[wo.get_station_id()]++;
        }
    }

    cout << "\nMANUFACTURING REPORT\n";
    cout << "1. Total Work Orders: " << total_orders << "\n";
    cout << "2. Work Orders by Status:\n";
    for (pair<string, int> p : by_status) {
        cout << "   - " << p.first << ": " << p.second << "\n";
    }
    cout << "3. Incomplete High-Priority Orders: " << high_prio_incomplete << "\n";
    cout << "4. Total Units Produced: " << total_produced << "\n";
    cout << "5. Total Units Remaining (Active): " << active_remaining << "\n";
    cout << "6. Active Work Orders per Workstation:\n";
    for (pair<string, int> p : active_by_station) {
        cout << "   - " << p.first << ": " << p.second << "\n";
    }
    cout << "7. Total Est. Cost of Active Orders: $" << fixed << setprecision(2) << active_cost << "\n";
    cout << "8. Average Quantity Ordered per Order: " << fixed << setprecision(1) << avg_ordered << "\n";
    cout << "---------------\n";
}

void ManufacturingSystem::export_report(string filename) const {
    ofstream out(filename);
    if (!out) {
        cout << "Error creating report file.\n";
        return;
    }
    out << left;
    out << "MANUFACTURING OPERATIONS SUMMARY REPORT\n";
    out << "Total Work Orders: " << work_orders.size() << "\n\n";
    out << setw(10) << "ORDER" << setw(10) << "PROD" << setw(12) << "PROGRESS"
        << setw(14) << "STATUS" << "STATION" << "\n";
    out << "---------------------------------------\n";
    for (int i = 0; i < work_orders.size(); i++) {
        WorkOrder wo = work_orders.at(i);
        string prog = to_string(wo.get_qty_completed()) + "/" + to_string(wo.get_qty_ordered());
        out << setw(10) << wo.get_order_id()
            << setw(10) << wo.get_product_id()
            << setw(12) << prog
            << setw(14) << wo.get_status()
            << wo.get_station_id() << "\n";
    }
    out.close();
    cout << "Report exported to " << filename << ".\n";
}
