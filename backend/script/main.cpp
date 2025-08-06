#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include "process.h"
#include "scheduler.h"
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

void resetProcessState(vector<Process>& processes) {
    for (auto& p : processes) {
        p.remaining = p.burst;
        p.completion = 0;
        p.turnaround = 0;
        p.waiting = 0;
    }
}

void outputJson(const vector<Process>& processes) {
    json result;
    json plist = json::array();

    for (const auto& p : processes) {
        plist.push_back({
            {"pid", p.pid},
            {"arrival", p.arrival},
            {"burst", p.burst},
            {"completion", p.completion},
            {"turnaround", p.turnaround},
            {"waiting", p.waiting}
        });
    }

    result["processes"] = plist;

    cout << result.dump(4) << endl;
}

int main() {
    // Read full input from stdin
    string rawInput((istreambuf_iterator<char>(cin)), {});
    json input;

    try {
        input = json::parse(rawInput);
    } catch (const exception& e) {
        cerr << "{\"error\": \"JSON parse error: ";
        cerr << e.what() << "\"}" << endl;
        return 1;
    }

    int algorithm = input.value("algorithm", 1);
    int quantum = input.value("quantum", 1);

    vector<Process> processes;
    for (const auto& jp : input["processes"]) {
        Process p;
        p.pid = jp.value("pid", 0);
        p.arrival = jp.value("arrival", 0);
        p.burst = jp.value("burst", 0);
        p.remaining = p.burst;
        processes.push_back(p);
    }

    resetProcessState(processes);

    switch (algorithm) {
        case 1: fcfs(processes); break;
        case 2: roundRobin(processes, quantum); break;
        case 3: spn(processes); break;
        case 4: srtf(processes); break;
        case 5: hrrn(processes); break;
        case 6: fb1(processes); break;
        default:
            cerr << "{\"error\": \"Unsupported algorithm\"}" << endl;
            return 1;
    }

    outputJson(processes);
    return 0;
}
