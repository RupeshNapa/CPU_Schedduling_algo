#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <iostream>
#include "process.h"
using namespace std;

// Function to perform First-Come, First-Served (FCFS) scheduling
void fcfs(vector<Process>& processes);

// Function to perform Round Robin scheduling
void roundRobin(vector<Process>& processes, int quantum);

// Function to perform Shortest Process Next (SPN) scheduling
void spn(vector<Process>& processes);

// Function to perform Shortest Remaining Time First (SRTF) scheduling
void srtf(vector<Process>& processes);

// Function to perform Highest Response Ratio Next (HRRN) scheduling
void hrrn(vector<Process>& processes);

// Function to perform Feedback scheduling with 3 levels
void fb1(vector<Process>& processes);

// Function to print statistics for a list of processes
void printStats(const vector<Process>& processes);

#endif
