#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include <vector>
#include <queue>
#include <string>
#include <memory>
using namespace std;

/**
 * Scheduling statistics structure
 */
struct SchedulingStats {
    double avgWaitingTime;
    double avgTurnaroundTime;
    string ganttChart;
    vector<Process> completedProcesses;
};

/**
 * Base Scheduler class
 */
class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual SchedulingStats schedule(vector<Process>& processes) = 0;
    virtual string getName() const = 0;
};

/**
 * Priority Scheduling (Non-preemptive)
 * Higher priority number = higher priority
 */
class PriorityScheduler : public Scheduler {
public:
    SchedulingStats schedule(vector<Process>& processes) override;
    string getName() const override { return "Priority Scheduling (Non-preemptive)"; }
};

/**
 * Round Robin Scheduling (Preemptive)
 * Time quantum = 2 units
 */
class RoundRobinScheduler : public Scheduler {
private:
    int timeQuantum;
    
public:
    RoundRobinScheduler(int quantum = 2) : timeQuantum(quantum) {}
    SchedulingStats schedule(vector<Process>& processes) override;
    string getName() const override { return "Round Robin Scheduling (Preemptive)"; }
};

/**
 * Scheduler Factory
 * Selects scheduler based on number of ready processes
 * ≤ 5 processes: Priority Scheduling
 * > 5 processes: Round Robin
 */
class SchedulerFactory {
public:
    static unique_ptr<Scheduler> createScheduler(int numProcesses);
};

#endif // SCHEDULER_H
