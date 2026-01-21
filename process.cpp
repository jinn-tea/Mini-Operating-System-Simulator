#include "process.h"
#include <sstream>
#include <iomanip>
using namespace std;

Process::Process(int id, int arrival, int burst, int prio, 
                 const vector<int>& resources)
    : processId(id), arrivalTime(arrival), burstTime(burst), priority(prio),
      resourceRequirement(resources), waitingTime(0), turnaroundTime(0),
      completionTime(0), remainingTime(burst), isCompleted(false), isBlocked(false) {
    // Initialize resource vectors
    allocatedResources.resize(resources.size(), 0);
    maxResources = resources;
}

void Process::reset() {
    waitingTime = 0;
    turnaroundTime = 0;
    completionTime = 0;
    remainingTime = burstTime;
    isCompleted = false;
    isBlocked = false;
    fill(allocatedResources.begin(), allocatedResources.end(), 0);
}

string Process::toString() const {
    ostringstream oss;
    oss << "P" << processId << " [AT:" << arrivalTime 
        << " BT:" << burstTime << " P:" << priority << "]";
    return oss.str();
}
