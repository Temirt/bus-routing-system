#include <iostream>
#include <cstring>

using namespace std;

struct Login
{
    string username;
    string password;
};

struct BusDriver
{
    int id;
    string name;
    int phone_no;
    string address;
    string email;
};

struct BusRoute
{
    int route_no;
    string arr_time;
    string depart_time;
    string source;
    string destination;
    int distance;
};

struct Bus
{
    int bus_id;
    string bus_name;
    BusRoute BR;
    BusDriver BD;
};

// Function prototypes
void welcomeMessage();
void menu(Bus*& buses, int& size);
void addBus(Bus*& buses, int& size);
void addBusDriver(Bus*& buses, int size);
void EditBus(Bus*& buses, int size);
void EditBusD(Bus*& buses, int size);
void DeleteBus(Bus*& buses, int& size);
void DeleteBusD(Bus*& buses, int size);
void ViewBus(Bus* buses, int size);
void ViewBusD(Bus* buses, int size);
void search(Bus* buses, int size);

int main()
{
    Login admin;
    
    do
    {
        cout << "Enter username: ";
        cin >> admin.username;
        cout << "Enter password: ";
        cin >> admin.password;

        if (admin.username == "user" && admin.password == "pass")
        {
            welcomeMessage();
            break;
        }
        else
        {
            cout << "Invalid credentials. Please try again." << endl;
        }
    } while (true);

    return 0;
}

void welcomeMessage()
{
    cout << endl << endl << endl;
    cout << "\t#########################################" << endl;
    cout << "\t#\t\t\t\t\t#" << endl;
    cout << "\t#\t\t\t\t\t#" << endl;
    cout << "\t#     Teme's Bus Routing System  \t#" << endl;
    cout << "\t#\t\t\t\t\t#" << endl;
    cout << "\t#\t\t\t\t\t#" << endl;
    cout << "\t#\t\t\t\t\t#" << endl;
    cout << "\t#########################################" << endl;

    Bus* buses = nullptr;
    int size = 0;
    char choice;
    
    do
    {
        cout << "Enter Y or y to go to Main Menu: ";
        cin >> choice;
        if (choice == 'Y' || choice == 'y')
        {
            menu(buses, size);
        }
        else
        {
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 'Y' && choice != 'y');
    
    if (buses != nullptr) {
        delete[] buses;
    }
}

void menu(Bus*& buses, int& size)
{
    int choice = 0;
    
    do
    {
        cout << "\n\t\t\tMAIN MENU" << endl;
        cout << "\t\t\t1. Add a bus" << endl;
        cout << "\t\t\t2. Add a bus driver" << endl;
        cout << "\t\t\t3. Edit bus information" << endl;
        cout << "\t\t\t4. Edit bus driver information" << endl;
        cout << "\t\t\t5. Delete bus" << endl;
        cout << "\t\t\t6. Delete bus driver" << endl;
        cout << "\t\t\t7. View bus information" << endl;
        cout << "\t\t\t8. View bus driver information" << endl;
        cout << "\t\t\t9. Search" << endl;
        cout << "\t\t\t0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addBus(buses, size);
                break;
            case 2:
                addBusDriver(buses, size);
                break;
            case 3:
                EditBus(buses, size);
                break;
            case 4:
                EditBusD(buses, size);
                break;
            case 5:
                DeleteBus(buses, size);
                break;
            case 6:
                DeleteBusD(buses, size);
                break;
            case 7:
                ViewBus(buses, size);
                break;
            case 8:
                ViewBusD(buses, size);
                break;
            case 9:
                search(buses, size);
                break;
            case 0:
                cout << "Thank you for using Teme's Bus Routing System. Have a good day." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    } while (choice != 0);
}

void addBus(Bus*& buses, int& size)
{
    int num;
    cout << "How many buses do you want to add? ";
    cin >> num;
    
    Bus* newBuses = new Bus[size + num];
    
    for (int i = 0; i < size; i++)
    {
        newBuses[i] = buses[i];
    }
    
    for (int i = 0; i < num; i++)
    {
        cout << "\n--- Adding Bus " << (i+1) << " ---" << endl;
        
        int newId;
        bool idExists;
        
        do {
            idExists = false;
            cout << "Enter bus id: ";
            cin >> newId;
            
            for (int j = 0; j < size + i; j++)
            {
                if (newBuses[j].bus_id == newId)
                {
                    cout << "Bus ID already exists! Please enter a different ID." << endl;
                    idExists = true;
                    break;
                }
            }
        } while (idExists);
        
        newBuses[size + i].bus_id = newId;

        cout << "Enter bus name: ";
        cin >> newBuses[size + i].bus_name;

        cout << "Enter route number: ";
        cin >> newBuses[size + i].BR.route_no;

        cout << "Enter arrival time: ";
        cin >> newBuses[size + i].BR.arr_time;

        cout << "Enter departure time: ";
        cin >> newBuses[size + i].BR.depart_time;

        cout << "Enter source: ";
        cin >> newBuses[size + i].BR.source;

        cout << "Enter destination: ";
        cin >> newBuses[size + i].BR.destination;

        cout << "Enter distance: ";
        cin >> newBuses[size + i].BR.distance;
        
        newBuses[size + i].BD.id = 0;
        newBuses[size + i].BD.name = "";
        newBuses[size + i].BD.phone_no = 0;
        newBuses[size + i].BD.address = "";
        newBuses[size + i].BD.email = "";
        
        cout << "Bus added successfully!" << endl;
        cout << "----------------------------------------------" << endl;
    }
    
    if (buses != nullptr) {
        delete[] buses;
    }
    buses = newBuses;
    size += num;
}

void addBusDriver(Bus* buses, int size)
{
    if (size == 0) {
        cout << "No buses in the system. Please add a bus first." << endl;
        return;
    }
    
    int bus_id;
    cout << "Enter existing bus id to assign driver: ";
    cin >> bus_id;
    
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (buses[i].bus_id == bus_id)
        {
            found = true;
            
            if (buses[i].BD.id != 0) {
                cout << "Warning: This bus already has a driver assigned. Overwriting..." << endl;
            }
            
            cout << "Enter driver id: ";
            cin >> buses[i].BD.id;

            cout << "Enter driver name: ";
            cin >> buses[i].BD.name;

            cout << "Enter driver phone: ";
            cin >> buses[i].BD.phone_no;

            cout << "Enter driver address: ";
            cin >> buses[i].BD.address;

            cout << "Enter driver email: ";
            cin >> buses[i].BD.email;
            
            cout << "Driver assigned successfully!" << endl;
            break;
        }
    }
    
    if (!found)
    {
        cout << "No bus found with ID " << bus_id << ". Cannot assign driver." << endl;
    }
}

void EditBus(Bus* buses, int size)
{
    if (size == 0) {
        cout << "No buses in the system." << endl;
        return;
    }
    
    int bus_id;
    cout << "Enter Bus ID to update: ";
    cin >> bus_id;
    
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (buses[i].bus_id == bus_id)
        {
            found = true;
            
            cout << "Enter new bus id: ";
            cin >> buses[i].bus_id;

            cout << "Enter new bus name: ";
            cin >> buses[i].bus_name;

            cout << "Enter new route number: ";
            cin >> buses[i].BR.route_no;

            cout << "Enter new arrival time: ";
            cin >> buses[i].BR.arr_time;

            cout << "Enter new departure time: ";
            cin >> buses[i].BR.depart_time;

            cout << "Enter new source: ";
            cin >> buses[i].BR.source;

            cout << "Enter new destination: ";
            cin >> buses[i].BR.destination;

            cout << "Enter new distance: ";
            cin >> buses[i].BR.distance;
            
            cout << "Bus information updated successfully!" << endl;
            break;
        }
    }
    
    if (!found)
    {
        cout << "Bus ID not found." << endl;
    }
}

void EditBusD(Bus* buses, int size)
{
    if (size == 0) {
        cout << "No buses in the system." << endl;
        return;
    }
    
    int driver_id;
    cout << "Enter Driver ID to update: ";
    cin >> driver_id;
    
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (buses[i].BD.id == driver_id)
        {
            found = true;
            
            cout << "Enter new driver id: ";
            cin >> buses[i].BD.id;

            cout << "Enter new driver name: ";
            cin >> buses[i].BD.name;

            cout << "Enter new driver phone: ";
            cin >> buses[i].BD.phone_no;

            cout << "Enter new driver address: ";
            cin >> buses[i].BD.address;

            cout << "Enter new driver email: ";
            cin >> buses[i].BD.email;
            
            cout << "Driver information updated successfully!" << endl;
            break;
        }
    }
    
    if (!found)
    {
        cout << "Driver ID not found." << endl;
    }
}

void DeleteBus(Bus*& buses, int& size)
{
    if (size == 0) {
        cout << "No buses in the system." << endl;
        return;
    }
    
    int bus_id;
    cout << "Enter Bus ID to delete: ";
    cin >> bus_id;
    
    int index = -1;
    for (int i = 0; i < size; i++)
    {
        if (buses[i].bus_id == bus_id)
        {
            index = i;
            break;
        }
    }
    
    if (index == -1)
    {
        cout << "Bus ID not found." << endl;
        return;
    }
    
    Bus* newBuses = new Bus[size - 1];
    
    for (int i = 0; i < index; i++)
    {
        newBuses[i] = buses[i];
    }
    
    for (int i = index + 1; i < size; i++)
    {
        newBuses[i - 1] = buses[i];
    }
    
    delete[] buses;
    buses = newBuses;
    size--;
    
    cout << "Bus deleted successfully!" << endl;
}

void DeleteBusD(Bus* buses, int size)
{
    if (size == 0) {
        cout << "No buses in the system." << endl;
        return;
    }
    
    int driver_id;
    cout << "Enter Driver ID to delete: ";
    cin >> driver_id;
    
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (buses[i].BD.id == driver_id)
        {
            found = true;
            buses[i].BD.id = 0;
            buses[i].BD.name = "";
            buses[i].BD.phone_no = 0;
            buses[i].BD.address = "";
            buses[i].BD.email = "";
            cout << "Driver deleted successfully!" << endl;
            return;
        }
    }
    
    if (!found)
    {
        cout << "Driver ID not found." << endl;
    }
}

void ViewBus(Bus* buses, int size)
{
    if (size == 0)
    {
        cout << "No buses found in the system." << endl;
        return;
    }
    
    cout << "\n=== BUS INFORMATION ===" << endl;
    for (int i = 0; i < size; i++)
    {
        cout << "\nBus " << (i+1) << ":" << endl;
        cout << "Bus ID = " << buses[i].bus_id << endl;
        cout << "Bus Name = " << buses[i].bus_name << endl;
        cout << "Route number = " << buses[i].BR.route_no << endl;
        cout << "Arrival Time = " << buses[i].BR.arr_time << endl;
        cout << "Departure Time = " << buses[i].BR.depart_time << endl;
        cout << "Source = " << buses[i].BR.source << endl;
        cout << "Destination = " << buses[i].BR.destination << endl;
        cout << "Distance = " << buses[i].BR.distance << endl;
        cout << "----------------------------------------------" << endl;
    }
}

void ViewBusD(Bus* buses, int size)
{
    if (size == 0)
    {
        cout << "No buses found in the system." << endl;
        return;
    }
    
    bool hasDrivers = false;
    cout << "\n=== DRIVER INFORMATION ===" << endl;
    for (int i = 0; i < size; i++)
    {
        if (buses[i].BD.id != 0)
        {
            hasDrivers = true;
            cout << "\nBus " << buses[i].bus_id << " - Driver:" << endl;
            cout << "Driver ID = " << buses[i].BD.id << endl;
            cout << "Driver Name = " << buses[i].BD.name << endl;
            cout << "Phone number = " << buses[i].BD.phone_no << endl;
            cout << "Address = " << buses[i].BD.address << endl;
            cout << "Email = " << buses[i].BD.email << endl;
            cout << "----------------------------------------------" << endl;
        }
    }
    
    if (!hasDrivers)
    {
        cout << "No drivers assigned to any bus." << endl;
    }
}

void search(Bus* buses, int size)
{
    if (size == 0)
    {
        cout << "No buses in the system." << endl;
        return;
    }
    
    int bus_id;
    cout << "Enter bus ID to search: ";
    cin >> bus_id;
    
    for (int i = 0; i < size; i++)
    {
        if (bus_id == buses[i].bus_id)
        {
            cout << "\n=== BUS FOUND ===" << endl;
            cout << "Bus ID = " << buses[i].bus_id << endl;
            cout << "Bus Name = " << buses[i].bus_name << endl;
            cout << "Route No = " << buses[i].BR.route_no << endl;
            cout << "Arrival Time = " << buses[i].BR.arr_time << endl;
            cout << "Departure Time = " << buses[i].BR.depart_time << endl;
            cout << "Source = " << buses[i].BR.source << endl;
            cout << "Destination = " << buses[i].BR.destination << endl;
            cout << "Distance = " << buses[i].BR.distance << endl;
            
            if (buses[i].BD.id != 0)
            {
                cout << "\nAssigned Driver:" << endl;
                cout << "Driver ID = " << buses[i].BD.id << endl;
                cout << "Driver Name = " << buses[i].BD.name << endl;
                cout << "Phone = " << buses[i].BD.phone_no << endl;
            }
            return;
        }
    }
    
    cout << "Bus ID " << bus_id << " not found." << endl;
}