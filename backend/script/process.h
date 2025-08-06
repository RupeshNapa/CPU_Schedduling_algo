#ifndef PROCESS_H
#define PROCESS_H

// Structure to represent a process in CPU scheduling
struct Process {
    int pid;         // Process ID
    int arrival;     // Arrival time of the process
    int burst;       // Burst time (CPU time required)
    int remaining;   // Remaining burst time (for preemptive algorithms)
    int completion;  // Completion time of the process
    int turnaround;  // Turnaround time (completion - arrival)
    int waiting;     // Waiting time (turnaround - burst)
};

#endif
