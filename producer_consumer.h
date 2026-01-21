#ifndef PRODUCER_CONSUMER_H
#define PRODUCER_CONSUMER_H

#include "process.h"
#include <queue>
#include <mutex>
#include <semaphore.h>
#include <thread>
#include <atomic>
#include <vector>
using namespace std;

/**
 * Bounded Buffer for Producer-Consumer pattern
 * Uses semaphores for synchronization (no busy waiting)
 */
class BoundedBuffer {
private:
    queue<Process> buffer;
    size_t maxSize;
    sem_t emptySlots;  // Semaphore for empty slots
    sem_t fullSlots;   // Semaphore for full slots
    mutex mtx;  // Mutex for mutual exclusion
    
public:
    BoundedBuffer(size_t size);
    ~BoundedBuffer();
    
    // Producer operations
    bool produce(const Process& process);
    
    // Consumer operations
    bool consume(Process& process);
    
    // Status
    size_t size() const;
    bool isEmpty() const;
    bool isFull() const;
    
    // Get all processes in buffer (for display)
    vector<Process> getAllProcesses() const;
};

/**
 * Producer-Consumer Manager
 * Manages producer and consumer threads
 */
class ProducerConsumerManager {
private:
    BoundedBuffer* buffer;
    vector<thread> producerThreads;
    thread consumerThread;
    atomic<bool> running;
    atomic<int> processIdCounter;
    
    // Producer function
    void producerFunction(int producerId);
    
    // Consumer function
    void consumerFunction(vector<Process>& readyQueue, 
                         mutex& queueMutex);
    
public:
    ProducerConsumerManager(BoundedBuffer* buf, int numProducers = 2);
    ~ProducerConsumerManager();
    
    void start(vector<Process>& readyQueue, mutex& queueMutex);
    void stop();
    bool isRunning() const { return running.load(); }
    
    int getNextProcessId() { return processIdCounter.fetch_add(1); }
};

#endif // PRODUCER_CONSUMER_H
