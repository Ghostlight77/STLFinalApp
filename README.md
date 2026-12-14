This is a console C++ program I built for managing manufacturing work orders. Instead of using spreadsheets or paper schedules, managers can view products, workstations, and work orders, create new orders, assign them to available stations, and update progress, priority, or status. You can also search, sort, filter, and export a summary report to manufacturing_report.txt, and the program automatically loads data on startup and saves changes when you exit.


View Work Orders displays all current work orders along with their progress, priority, status, assigned station, and due date.

View Products shows all available products with their category, estimated production time, and cost per unit.

View Workstations lists every workstation, its department, and whether it is operational, unavailable, or under maintenance.

Create Work Order lets you make a new work order for an existing product with a unique ID, quantity, priority, and due date.

Search Work Orders looks up and displays a specific work order using its ID.

Assign Work Order to Workstation assigns an active work order to a workstation that is currently operational.

Update Production Progress adds completed units to a work order without letting it go over the amount ordered.

Update Work Order Status or Priority lets you change the priority level or status of an active work order.

Sort Work Orders organizes the work order list by due date, quantity ordered, or priority.

Filter Work Orders shows only the work orders that match the status you type in.

Generate & Export Report calculates and shows all eight manufacturing stats and lets you save a summary to manufacturing_report.txt.

Save & Exit saves all current work orders back to workorders.txt and closes the program.
