#include "producer_consumer.h"
#include <iostream>
#include <random>
#include <chrono>
#include <unistd.h>
using namespace std;

BoundedBuffer::BoundedBuffer(size_t size) : maxSize(size) {
    // Initialize semaphores
    sem_init(&emptySlots, 0, maxSize);  // Initially all slots are empty
    sem_init(&fullSlots, 0, 0);         // Initially no full slots
}

BoundedBuffer::~BoundedBuffer() {
    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
}

bool BoundedBuffer::produce(const Process& process) {
    // Wait for empty slot (blocks if buffer is full - no busy waiting)
    sem_wait(&emptySlots);
    
    // Critical section - acquire mutex
    {
        lock_guard<mutex> lock(mtx);
        buffer.push(process);
    }
    
    // Signal that a slot is now full
    sem_post(&fullSlots);
    
    return true;
}

bool BoundedBuffer::consume(Process& process) {
    // Wait for full slot (blocks if buffer is empty - no busy waiting)
    sem_wait(&fullSlots);
    
    // Critical section - acquire mutex
    {
        lock_guard<mutex> lock(mtx);
        if (buffer.empty()) {
            sem_post(&fullSlots);  // Restore semaphore
            return false;
        }
        process = buffer.front();
        buffer.pop();
    }
    
    // Signal that a slot is now empty
    sem_post(&emptySlots);
    
    return true;
}

size_t BoundedBuffer::size() const {
    lock_guard<mutex> lock(const_cast<mutex&>(mtx));
    return buffer.size();
}

bool BoundedBuffer::isEmpty() const {
    lock_guard<mutex> lock(const_cast<mutex&>(mtx));
    return buffer.empty();
}

bool BoundedBuffer::isFull() const {
    lock_guard<mutex> lock(const_cast<mutex&>(mtx));
    return buffer.size() >= maxSize;
}

vector<Process> BoundedBuffer::getAllProcesses() const {
    lock_guard<mutex> lock(const_cast<mutex&>(mtx));
    vector<Process> processes;
    queue<Process> tempQueue = buffer;
    while (!tempQueue.empty()) {
        processes.push_back(tempQueue.front());
        tempQueue.pop();
    }
    return processes;
}

// Producer-Consumer Manager Implementation
ProducerConsumerManager::ProducerConsumerManager(BoundedBuffer* buf, int numProducers)
    : buffer(buf), running(false), processIdCounter(1) {
}

ProducerConsumerManager::~ProducerConsumerManager() {
    stop();
}

void ProducerConsumerManager::producerFunction(int producerId) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> arrivalDist(0, 5);
    uniform_int_distribution<> burstDist(1, 10);
    uniform_int_distribution<> priorityDist(1, 10);
    uniform_int_distribution<> resourceDist(0, 3);
    
    int processCount = 0;
    
    while (running.load()) {
        // Generate a new process
        int id = getNextProcessId();
        int arrival = arrivalDist(gen);
        int burst = burstDist(gen);
        int priority = priorityDist(gen);
        vector<int> resources = {resourceDist(gen), resourceDist(gen)};
        
        Process newProcess(id, arrival, burst, priority, resources);
        
        // Produce to buffer
        if (buffer->produce(newProcess)) {
            cout << "[Producer " << producerId << "] Generated: " 
                      << newProcess.toString() << endl;
            processCount++;
        }
        
        // Sleep for random time (simulate process generation rate)
        this_thread::sleep_for(chrono::milliseconds(500 + arrivalDist(gen) * 100));
    }
    
    cout << "[Producer " << producerId << "] Stopped. Generated " 
              << processCount << " processes." << endl;
}

void ProducerConsumerManager::consumerFunction(vector<Process>& readyQueue, 
                                                mutex& queueMutex) {
    int consumedCount = 0;
    
    while (running.load() || !buffer->isEmpty()) {
        // Create a temporary process to hold consumed data
        Process process(0, 0, 0, 0);  // Dummy values, will be overwritten
        
        if (buffer->consume(process)) {
            // Add to ready queue
            {
                lock_guard<mutex> lock(queueMutex);
                readyQueue.push_back(process);
            }
            
            cout << "[Consumer] Consumed: " << process.toString() 
                      << " (Buffer size: " << buffer->size() << ")" << endl;
            consumedCount++;
        }
        
        // Small delay to prevent tight loop
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    
    cout << "[Consumer] Stopped. Consumed " << consumedCount << " processes." << endl;
}

void ProducerConsumerManager::start(vector<Process>& readyQueue, 
                                     mutex& queueMutex) {
    if (running.load()) {
        return;
    }
    
    running = true;
    
    // Start producer threads (at least 2)
    int numProducers = 2;
    for (int i = 0; i < numProducers; ++i) {
        producerThreads.emplace_back(&ProducerConsumerManager::producerFunction, 
                                     this, i + 1);
    }
    
    // Start consumer thread
    consumerThread = thread(&ProducerConsumerManager::consumerFunction, 
                                 this, ref(readyQueue), ref(queueMutex));
}

void ProducerConsumerManager::stop() {
    if (!running.load()) {
        return;
    }
    
    running = false;
    
    // Wait for producer threads
    for (auto& thread : producerThreads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    producerThreads.clear();
    
    // Wait for consumer thread
    if (consumerThread.joinable()) {
        consumerThread.join();
    }
}
