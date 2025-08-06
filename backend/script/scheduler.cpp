#include "scheduler.h"
#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;

void fcfs(vector<Process>& processes) {
    int currentTime = 0;

    // Sort processes by arrival time
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival < b.arrival;
    });

    for (auto& process : processes) {
        if (currentTime < process.arrival) {
            currentTime = process.arrival; // Wait for the process to arrive
        }
        process.completion = currentTime + process.burst;
        process.turnaround = process.completion - process.arrival;
        process.waiting = process.turnaround - process.burst;
        currentTime += process.burst; // Move time forward by burst time
    }
}

void roundRobin(vector<Process>& processes, int quantum){
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival < b.arrival;
    });
    queue<Process*> readyQueue;
    int currentTime = 0;
    int index = 0;
    while (index < processes.size() || !readyQueue.empty()) {
        while (index < processes.size() && processes[index].arrival <= currentTime) {
            readyQueue.push(&processes[index]);
            index++;
        }

        if (!readyQueue.empty()) {
            Process* currentProcess = readyQueue.front();
            readyQueue.pop();

            if (currentProcess->remaining > quantum) {
                currentTime += quantum;
                currentProcess->remaining -= quantum;
                readyQueue.push(currentProcess);
            } else {
                currentTime += currentProcess->remaining;
                currentProcess->completion = currentTime;
                currentProcess->turnaround = currentProcess->completion - currentProcess->arrival;
                currentProcess->waiting = currentProcess->turnaround - currentProcess->burst;
                currentProcess->remaining = 0; // Process completed
            }
        } else {
            currentTime++; // No process is ready, increment time
        }
    }
}

void spn(vector<Process>& processes) {
    int currentTime = 0;
    vector<bool> completed(processes.size(), false);
    int completedCount = 0;

    while (completedCount < processes.size()) {
        int idx = -1;
        int minBurst = INT_MAX;

        for (int i = 0; i < processes.size(); ++i) {
            if (!completed[i] && processes[i].arrival <= currentTime && processes[i].burst < minBurst) {
                minBurst = processes[i].burst;
                idx = i;
            }
        }

        if (idx == -1) {
            currentTime++; // No process is ready, increment time
            continue;
        }

        Process& p = processes[idx]; // Process with the shortest burst time
        p.completion = currentTime + p.burst;
        p.turnaround = p.completion - p.arrival;
        p.waiting = p.turnaround - p.burst;
        currentTime += p.burst;
        completed[idx] = true;
        completedCount++;
    }
}

void srtf(vector<Process>& processes) {
    int currentTime = 0;
    vector<bool> completed(processes.size(), false);
    int completedCount = 0;

    while (completedCount < processes.size()) {
        int idx = -1;
        int minRemaining = INT_MAX;

        for (int i = 0; i < processes.size(); ++i) {
            if (!completed[i] && processes[i].arrival <= currentTime && processes[i].remaining < minRemaining) {
                minRemaining = processes[i].remaining;
                idx = i;
            }
        }

        if (idx == -1) {
            currentTime++; // No process is ready, increment time
            continue;
        }

        Process& p = processes[idx];
        p.remaining--;
        currentTime++;

        if (p.remaining == 0) {
            p.completion = currentTime;
            p.turnaround = p.completion - p.arrival;
            p.waiting = p.turnaround - p.burst;
            completed[idx] = true;
            completedCount++;
        }
    }
}
void hrrn(vector<Process>& processes) {
    int currentTime = 0;
    vector<bool> completed(processes.size(), false);
    int completedCount = 0;

    while (completedCount < processes.size()) {
        int idx = -1;
        float maxRatio = -1.0f;

        for (int i = 0; i < processes.size(); ++i) {
            if (!completed[i] && processes[i].arrival <= currentTime) {
                float responseRatio = (currentTime - processes[i].arrival + processes[i].burst) / static_cast<float>(processes[i].burst); // Calculate response ratio
                if (responseRatio > maxRatio) {
                    maxRatio = responseRatio;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            currentTime++; // No process is ready, increment time
            continue;
        }

        Process& p = processes[idx];
        p.completion = currentTime + p.burst;
        p.turnaround = p.completion - p.arrival;
        p.waiting = p.turnaround - p.burst;
        currentTime += p.burst;
        completed[idx] = true;
        completedCount++;
    }
}

void fb1(vector<Process>& processes) {
    const int MAX_LEVELS = 3;
    vector<int> timeQuantum;  // Time quantum for each level
    for(int i=0;i<MAX_LEVELS; i++) {
        timeQuantum.push_back(2^i); // Example: 1, 2, 4 for levels 0, 1, 2
    }
    vector<queue<Process*>> queues(MAX_LEVELS);
    int currentTime = 0;
    int n = processes.size();
    vector<bool> isCompleted(n, false);
    vector<int> currentLevel(n, 0); // Track current level for each process
    int completedCount = 0;

    //sort processes by arrival time
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival < b.arrival;
    });
    int index = 0; // Index to track next process to arrive

    while(completedCount < n ){
        // Add all processes that have arrived to the first queue
        while(index < n && processes[index].arrival <= currentTime) {
            queues[0].push(&processes[index]);
            index++;
        }
        // find the first non-empty queue
        int level = 0;
        while (level < MAX_LEVELS && queues[level].empty()) {
            level++;
        }

        if (level == MAX_LEVELS) {
            currentTime++; // No process is ready, increment time
            continue;
        }

        Process* currentProcess = queues[level].front();
        queues[level].pop();

        if (currentProcess->remaining > timeQuantum[level]) {
            currentTime += timeQuantum[level];
            currentProcess->remaining -= timeQuantum[level];
            currentLevel[currentProcess->pid - 1]++; // Move to next level
            if (currentLevel[currentProcess->pid - 1] < MAX_LEVELS) {
                queues[currentLevel[currentProcess->pid - 1]].push(currentProcess);
            }
        } else {
            currentTime += currentProcess->remaining;
            currentProcess->completion = currentTime;
            currentProcess->turnaround = currentProcess->completion - currentProcess->arrival;
            currentProcess->waiting = currentProcess->turnaround - currentProcess->burst;
            completedCount++;
        }
    }
}

void aging(vector<Process>& processes) {
    int currentTime = 0;
    vector<bool> completed(processes.size(), false);
    int completedCount = 0;

    while (completedCount < processes.size()) {
        int idx = -1;
        int maxPriority = -1;

        for (int i = 0; i < processes.size(); ++i) {
            if (!completed[i] && processes[i].arrival <= currentTime) {
                int waitingTime = currentTime - processes[i].arrival;
                int effectivePriority = waitingTime;

                if(effectivePriority > maxPriority) {
                    maxPriority = effectivePriority;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            currentTime++; // No process is ready, increment time
            continue;
        }

        Process& p = processes[idx];
        currentTime += p.burst;
        p.completion = currentTime;
        p.turnaround = p.completion - p.arrival;
        p.waiting = p.turnaround - p.burst;
        completed[idx] = true;
        completedCount++;
    }
}

void printStats(const vector<Process>& processes) {
    float totalTurnaround = 0, totalWaiting = 0;

    cout << "PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
    for (const auto& process : processes) {
        cout << process.pid << "\t"
            << process.arrival << "\t"
            << process.burst << "\t"
            << process.completion << "\t"
            << process.turnaround << "\t"
            << process.waiting << "\n";
            totalTurnaround += process.turnaround;
            totalWaiting += process.waiting;
    }
    cout << "Average Turnaround Time: " << totalTurnaround / processes.size() << "\n";
    cout << "Average Waiting Time: " << totalWaiting / processes.size() << "\n";
}