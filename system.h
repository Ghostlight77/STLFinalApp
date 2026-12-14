#pragma once
#ifndef WARNE_SYSTEM_H
#define WARNE_SYSTEM_H


#include <string>
#include <vector>
#include <map>
#include <set>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

//template function for user input
template <typename T>
T get_input(string prompt) {
    T value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

class Product {
private:
    string product_id;
    string name;
    string category;
    double est_time;
    double cost_per_unit;

public:
    Product();
    Product(string p_id, string p_name, string p_cat, double p_time, double p_cost);

    void set_cost(double p_cost);
    void set_time(double p_time);

    string get_id() const;
    string get_name() const;
    string get_category() const;
    double get_time() const;
    double get_cost() const;
};

class Workstation {
private:
    string station_id;
    string name;
    string department;
    string status;

public:
    Workstation();
    Workstation(string s_id, string s_name, string s_dept, string s_status);

    string get_id() const;
    string get_name() const;
    string get_department() const;
    string get_status() const;
    bool is_available() const;
};

class WorkOrder {
private:
    string order_id;
    string product_id;
    int qty_ordered;
    int qty_completed;
    string priority;
    string status;
    string station_id;
    string due_date;

public:
    WorkOrder();
    WorkOrder(string o_id, string p_id, int ordered, int completed,
              string prio, string stat, string s_id, string due);

    //Getters
    string get_order_id() const;
    string get_product_id() const;
    int get_qty_ordered() const;
    int get_qty_completed() const;
    int get_qty_remaining() const;
    string get_priority() const;
    string get_status() const;
    string get_station_id() const;
    string get_due_date() const;
    bool is_active() const;

    //Setters
    void set_station(string s_id);
    void add_progress(int units);
    void set_priority(string new_prio);
    void set_status(string new_status);
};

class ManufacturingSystem {
private:
    vector<WorkOrder> work_orders;
    map<string, Product> products;
    map<string, Workstation> workstations;
    set<string> order_ids;

public:
    void load_data();
    void save_data() const;
    void export_report(string filename) const;

    void view_work_orders() const;
    void view_products() const;
    void view_workstations() const;
    void create_work_order();
    void search_work_orders() const;
    void assign_work_order();
    void update_progress();
    void update_status_or_priority();
    void sort_work_orders();
    void filter_work_orders() const;
    void generate_report() const;
};

#endif
