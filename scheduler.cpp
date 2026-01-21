#include "scheduler.h"
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <memory>
using namespace std;

// Priority Scheduling Implementation
SchedulingStats PriorityScheduler::schedule(vector<Process>& processes) {
    SchedulingStats stats;
    vector<Process> readyQueue;
    vector<Process> completed;
    
    // Reset all processes
    for (auto& p : processes) {
        p.reset();
    }
    
    // Sort by arrival time
    sort(processes.begin(), processes.end(), 
              [](const Process& a, const Process& b) {
                  return a.arrivalTime < b.arrivalTime;
              });
    
    int currentTime = 0;
    int processIndex = 0;
    ostringstream gantt;
    
    while (static_cast<size_t>(processIndex) < processes.size() || !readyQueue.empty()) {
        // Add processes that have arrived
        while (static_cast<size_t>(processIndex) < processes.size() &&
               processes[processIndex].arrivalTime <= currentTime) {
            readyQueue.push_back(processes[processIndex]);
            processIndex++;
        }
        
        if (readyQueue.empty()) {
            // No process ready, advance time
            currentTime++;
            continue;
        }
        
        // Sort by priority (higher priority number = higher priority)
        sort(readyQueue.begin(), readyQueue.end(),
                  [](const Process& a, const Process& b) {
                      return a.priority > b.priority;
                  });
        
        // Execute highest priority process
        Process& current = readyQueue[0];
        gantt << "|P" << current.processId << "(" << currentTime << "-";
        
        current.waitingTime = currentTime - current.arrivalTime;
        currentTime += current.burstTime;
        current.completionTime = currentTime;
        current.turnaroundTime = current.completionTime - current.arrivalTime;
        current.isCompleted = true;
        
        gantt << currentTime << ")|";
        
        completed.push_back(current);
        readyQueue.erase(readyQueue.begin());
    }
    
    // Calculate averages
    double totalWaiting = 0, totalTurnaround = 0;
    for (const auto& p : completed) {
        totalWaiting += p.waitingTime;
        totalTurnaround += p.turnaroundTime;
    }
    
    stats.avgWaitingTime = completed.empty() ? 0 : totalWaiting / completed.size();
    stats.avgTurnaroundTime = completed.empty() ? 0 : totalTurnaround / completed.size();
    stats.ganttChart = gantt.str();
    stats.completedProcesses = completed;
    
    return stats;
}

// Round Robin Scheduling Implementation
SchedulingStats RoundRobinScheduler::schedule(vector<Process>& processes) {
    SchedulingStats stats;
    queue<Process*> readyQueue;
    vector<Process> completed;
    
    // Reset all processes
    for (auto& p : processes) {
        p.reset();
    }
    
    // Sort by arrival time
    sort(processes.begin(), processes.end(),
              [](const Process& a, const Process& b) {
                  return a.arrivalTime < b.arrivalTime;
              });
    
    int currentTime = 0;
    int processIndex = 0;
    ostringstream gantt;
    Process* currentProcess = nullptr;
    
    while (static_cast<size_t>(processIndex) < processes.size() || !readyQueue.empty() || currentProcess != nullptr) {
        // Add processes that have arrived
        while (static_cast<size_t>(processIndex) < processes.size() &&
               processes[processIndex].arrivalTime <= currentTime) {
            readyQueue.push(&processes[processIndex]);
            processIndex++;
        }
        
        // If no current process, get one from queue
        if (currentProcess == nullptr && !readyQueue.empty()) {
            currentProcess = readyQueue.front();
            readyQueue.pop();
            
            // Calculate waiting time
            if (currentProcess->waitingTime == 0 && currentProcess->arrivalTime < currentTime) {
                currentProcess->waitingTime = currentTime - currentProcess->arrivalTime;
            }
        }
        
        if (currentProcess == nullptr) {
            currentTime++;
            continue;
        }
        
        // Execute for time quantum or until completion
        gantt << "|P" << currentProcess->processId << "(" << currentTime << "-";
        
        int executionTime = min(timeQuantum, currentProcess->remainingTime);
        currentTime += executionTime;
        currentProcess->remainingTime -= executionTime;
        
        gantt << currentTime << ")|";
        
        // Update waiting time for processes in queue
        queue<Process*> tempQueue = readyQueue;
        while (!tempQueue.empty()) {
            Process* p = tempQueue.front();
            tempQueue.pop();
            p->waitingTime += executionTime;
        }
        
        // Check if process completed
        if (currentProcess->remainingTime == 0) {
            currentProcess->completionTime = currentTime;
            currentProcess->turnaroundTime = currentProcess->completionTime - currentProcess->arrivalTime;
            currentProcess->isCompleted = true;
            completed.push_back(*currentProcess);
            currentProcess = nullptr;
        } else {
            // Preempt and add back to queue
            readyQueue.push(currentProcess);
            currentProcess = nullptr;
        }
    }
    
    // Calculate averages
    double totalWaiting = 0, totalTurnaround = 0;
    for (const auto& p : completed) {
        totalWaiting += p.waitingTime;
        totalTurnaround += p.turnaroundTime;
    }
    
    stats.avgWaitingTime = completed.empty() ? 0 : totalWaiting / completed.size();
    stats.avgTurnaroundTime = completed.empty() ? 0 : totalTurnaround / completed.size();
    stats.ganttChart = gantt.str();
    stats.completedProcesses = completed;
    
    return stats;
}

// Scheduler Factory Implementation
unique_ptr<Scheduler> SchedulerFactory::createScheduler(int numProcesses) {
    if (numProcesses <= 5) {
        return unique_ptr<Scheduler>(new PriorityScheduler());
    } else {
        return unique_ptr<Scheduler>(new RoundRobinScheduler());
    }
}
