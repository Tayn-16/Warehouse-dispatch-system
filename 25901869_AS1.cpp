//Name: Maisha Amade
//Student number: 25901869
//assignment: COS2611 Assessment 1

#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <random>
#include <string>
#include <iomanip>

using namespace std;

struct Order {
    char type;
    int processing_time;
    int time_generated;
};

struct Truck {
    string name;
    char order_type;
};

int main() {
    // Parameters for simultaion
    const int time_steps = 30;
    const int truck_capacity = 5;
    const char order_types[] = {'S', 'M', 'B'};
    
    // Queues for each order type
    queue<Order> queue_S, queue_M, queue_B;
    
    // Stack for dispatched trucks
    stack<Truck> truck_stack;
    
    // Counters
    int truck_counters[3] = {0, 0, 0}; // S, M, B
    int processed_count[3] = {0, 0, 0}; // S, M, B
    
    // for the log of generated orders
    vector<Order> order_log;
    
    // Random number generation
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> num_orders_dist(0, 3);
    uniform_int_distribution<> type_dist(0, 2);
    uniform_int_distribution<> processing_time_dist(1, 4);
    
    cout << " Warehouse Order Dispatch System \n";
    
    // loop for simulation
    for (int time = 1; time <= time_steps; ++time) {
        cout << "═══════════════════════════════════════════════\n";
        cout << "TIME STEP: " << time << "\n";
    
        
        int num_new_orders = num_orders_dist(gen);
          vector<char> new_arrivals;
        
        for (int i = 0; i < num_new_orders; ++i) {
            char order_type = order_types[type_dist(gen)];
            int processing_time = processing_time_dist(gen);
            
            Order new_order = {order_type, processing_time, time};
            
         //order sorting
            if (order_type == 'S') {
                queue_S.push(new_order);
            } else if (order_type == 'M') {
                queue_M.push(new_order);
            } else {
                queue_B.push(new_order);
            }
            
          // Log order
            order_log.push_back(new_order);
            new_arrivals.push_back(order_type);
        }
        
        // Display of new arrivals
          cout << "New Orders: ";
        if (new_arrivals.empty()) {
             cout << "none";
        } else {
            for (char c : new_arrivals) {
                cout << c << " ";
            }
        }
        cout << "\n\n";
        
        
          queue<Order>* queues[] = {&queue_S, &queue_M, &queue_B};
        
        for (int q = 0; q < 3; ++q) {
            if (!queues[q]->empty()) {
                // Decrement of front order's processing time
                Order& front_order = const_cast<Order&>(queues[q]->front());
                front_order.processing_time--;
                
             //checks if order is done
                if (front_order.processing_time <= 0) {
                    queues[q]->pop();
                    processed_count[q]++;
                    
             // Checks if truck is full
                    if (processed_count[q] >= truck_capacity) {
                        truck_counters[q]++;
                        Truck truck;
                        truck.order_type = order_types[q];
                        truck.name = "Truck" + std::to_string(truck_counters[q]) + 
                                    "[" + std::string(1, order_types[q]) + "]";
                        truck_stack.push(truck);
                        processed_count[q] = 0;
                    }
                }
            }
        }
        
        // Displays queue's status
        auto display_queue = [](std::queue<Order> q, char type) {
              cout << "Queue " << type << ": ";
            if (q.empty()) {
               cout << "empty";
            } else {
                while (!q.empty()) {
                    cout << "(" << q.front().type << "," 
                              << q.front().processing_time << ") ";
                    q.pop();
                }
            }
                    cout << "\n";
        };
        
        display_queue(queue_S, 'S');
        display_queue(queue_M, 'M');
        display_queue(queue_B, 'B');
        
        // Displays dispatched trucks stack
            cout << "Stack: ";
        if (truck_stack.empty()) {
              cout << "empty";
        } else {
           stack<Truck> temp_stack = truck_stack;
                vector<string> trucks;
            while (!temp_stack.empty()) {
                trucks.push_back(temp_stack.top().name);
                temp_stack.pop();
            }
            for (size_t i = 0; i < trucks.size(); ++i) {
               cout << trucks[i];
                if (i < trucks.size() - 1) cout << ", ";
            }
        }
       cout << "\n\n";
    }
    
    // Prints final generated orders table 
         cout << "\n═══════════════════════════════════════════════\n";
         cout << "GENERATED ORDERS LOG\n";
         cout << "\n_______________________________________________\n";
         cout << left << setw(12) << "Time Step" 
              << setw(12) << "Type" 
              << setw(15) << "Processing Time" << "\n";
        cout << "───────────────────────────────────────────────\n";
    
    for (const auto& order : order_log) {
        cout << left << setw(12) << order.time_generated
                  << setw(12) << order.type
                  << setw(15) << order.processing_time << "\n";
    }
    
    cout << "\nTotal orders generated: " << order_log.size() << "\n";
    cout << "Total trucks dispatched: " << truck_stack.size() << "\n";
    cout << "═══════════════════════════════════════════════\n";
    
    return 0;
}
