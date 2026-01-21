#ifndef PROCESS_H
#define PROCESS_H

#include <vector>
#include <string>
using namespace std;

/**
 * Process structure representing a process in the OS simulator
 * Contains all necessary information for scheduling and resource management
 */
struct Process {
    int processId;
    int arrivalTime;
    int burstTime;
    int priority;
    vector<int> resourceRequirement;  // Resource requirement vector (R1, R2, ...)
    
    // Scheduling statistics
    int waitingTime;
    int turnaroundTime;
    int completionTime;
    int remainingTime;  // For Round Robin
    
    // Resource allocation tracking
    vector<int> allocatedResources;
    vector<int> maxResources;
    
    // Status flags
    bool isCompleted;
    bool isBlocked;
    
    Process(int id, int arrival, int burst, int prio, 
            const vector<int>& resources = vector<int>());
    
    void reset();
    string toString() const;
};

#endif // PROCESS_H
