#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <queue>
using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int priority;
    int startTime;
    int finishTime;
    int waitingTime;
};

vector<Process> generateProcesses(int n) {
    vector<Process> processes;
    srand(time(0));
    for (int i = 0; i < n; ++i) {
        Process p;
        p.id = i + 1;
        p.arrivalTime = rand() % 10;
        p.burstTime = rand() % 9 + 1;
        p.remainingTime = p.burstTime;
        p.priority = rand() % 5 + 1;
        p.startTime = p.finishTime = p.waitingTime = 0;
        processes.push_back(p);
    }
    return processes;
}

void printProcesses(const vector<Process>& processes) {
    cout << left << setw(5) << "ID" << setw(10) << "Arrive"
        << setw(10) << "Burst" << setw(10) << "Priority" << endl;
    cout << string(35, '-') << endl;
    for (auto& p : processes)
        cout << left << setw(5) << p.id << setw(10) << p.arrivalTime
        << setw(10) << p.burstTime << setw(10) << p.priority << endl;
    cout << endl;
}

pair<double, double> fcfs(vector<Process> processes) {
    cout << "===== FCFS Scheduling =====" << endl;
    sort(processes.begin(), processes.end(), [](auto& a, auto& b) { return a.arrivalTime < b.arrivalTime; });

    int time = 0;
    double totalWait = 0, totalTurn = 0;

    for (auto& p : processes) {
        if (time < p.arrivalTime) time = p.arrivalTime;
        p.startTime = time;
        p.finishTime = time + p.burstTime;
        p.waitingTime = p.startTime - p.arrivalTime;
        time = p.finishTime;

        totalWait += p.waitingTime;
        totalTurn += (p.finishTime - p.arrivalTime);

        cout << "P" << p.id << " | Start=" << p.startTime << " Finish=" << p.finishTime
            << " Wait=" << p.waitingTime << endl;
    }

    double avgW = totalWait / processes.size();
    double avgT = totalTurn / processes.size();
    cout << "Avg Wait: " << avgW << " | Avg Turnaround: " << avgT << "\n\n";
    return { avgW, avgT };
}

pair<double, double> roundRobin(vector<Process> processes, int quantum) {
    cout << "===== Round Robin (q=" << quantum << ") =====" << endl;
    int time = 0;
    double totalWait = 0, totalTurn = 0;
    queue<int> q;
    vector<bool> inQueue(processes.size(), false);
    int completed = 0;

    while (completed < (int)processes.size()) {
        for (int i = 0; i < processes.size(); i++) {
            if (processes[i].arrivalTime <= time && !inQueue[i] && processes[i].remainingTime > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (q.empty()) { time++; continue; }

        int i = q.front(); q.pop();
        cout << "Time " << setw(3) << time << ": Executing P" << processes[i].id;
        int exec = min(quantum, processes[i].remainingTime);
        processes[i].remainingTime -= exec;
        time += exec;

        cout << " (rem=" << processes[i].remainingTime << ")\n";

        for (int j = 0; j < processes.size(); j++) {
            if (processes[j].arrivalTime <= time && !inQueue[j] && processes[j].remainingTime > 0) {
                q.push(j);
                inQueue[j] = true;
            }
        }

        if (processes[i].remainingTime > 0) q.push(i);
        else {
            completed++;
            processes[i].finishTime = time;
            processes[i].waitingTime = processes[i].finishTime - processes[i].arrivalTime - processes[i].burstTime;
            totalWait += processes[i].waitingTime;
            totalTurn += (processes[i].finishTime - processes[i].arrivalTime);
        }
    }

    double avgW = totalWait / processes.size();
    double avgT = totalTurn / processes.size();
    cout << "Avg Wait: " << avgW << " | Avg Turnaround: " << avgT << "\n\n";
    return { avgW, avgT };
}

pair<double, double> sjf(vector<Process> processes) {
    cout << "===== Shortest Job First (SJF) =====" << endl;
    sort(processes.begin(), processes.end(), [](auto& a, auto& b) { return a.arrivalTime < b.arrivalTime; });

    int time = 0, completed = 0;
    double totalWait = 0, totalTurn = 0;
    vector<bool> done(processes.size(), false);

    while (completed < (int)processes.size()) {
        int idx = -1;
        int minBT = INT_MAX;
        for (int i = 0; i < processes.size(); i++) {
            if (!done[i] && processes[i].arrivalTime <= time && processes[i].burstTime < minBT) {
                minBT = processes[i].burstTime;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }

        processes[idx].startTime = time;
        time += processes[idx].burstTime;
        processes[idx].finishTime = time;
        processes[idx].waitingTime = processes[idx].startTime - processes[idx].arrivalTime;
        done[idx] = true;
        completed++;

        cout << "P" << processes[idx].id << " | Start=" << processes[idx].startTime
            << " Finish=" << processes[idx].finishTime
            << " Wait=" << processes[idx].waitingTime << endl;

        totalWait += processes[idx].waitingTime;
        totalTurn += (processes[idx].finishTime - processes[idx].arrivalTime);
    }

    double avgW = totalWait / processes.size();
    double avgT = totalTurn / processes.size();
    cout << "Avg Wait: " << avgW << " | Avg Turnaround: " << avgT << "\n\n";
    return { avgW, avgT };
}

pair<double, double> priorityAging(vector<Process> processes) {
    cout << "===== Priority Scheduling with Aging =====" << endl;
    int time = 0, completed = 0;
    double totalWait = 0, totalTurn = 0;
    vector<bool> done(processes.size(), false);

    while (completed < (int)processes.size()) {
        int idx = -1;
        int bestPriority = INT_MAX;
        for (int i = 0; i < processes.size(); i++) {
            if (!done[i] && processes[i].arrivalTime <= time && processes[i].priority < bestPriority) {
                bestPriority = processes[i].priority;
                idx = i;
            }
        }

        for (int i = 0; i < processes.size(); i++) {
            if (!done[i] && processes[i].arrivalTime <= time && i != idx) {
                if (processes[i].priority > 1) processes[i].priority--;
            }
        }

        if (idx == -1) { time++; continue; }

        processes[idx].startTime = time;
        time += processes[idx].burstTime;
        processes[idx].finishTime = time;
        processes[idx].waitingTime = processes[idx].startTime - processes[idx].arrivalTime;
        done[idx] = true;
        completed++;

        cout << "P" << processes[idx].id << " | Priority=" << processes[idx].priority
            << " Start=" << processes[idx].startTime
            << " Finish=" << processes[idx].finishTime
            << " Wait=" << processes[idx].waitingTime << endl;

        totalWait += processes[idx].waitingTime;
        totalTurn += (processes[idx].finishTime - processes[idx].arrivalTime);
    }

    double avgW = totalWait / processes.size();
    double avgT = totalTurn / processes.size();
    cout << "Avg Wait: " << avgW << " | Avg Turnaround: " << avgT << "\n\n";
    return { avgW, avgT };
}

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter quantum for RR: ";
    cin >> quantum;

    vector<Process> processes = generateProcesses(n);
    cout << "\nGenerated Processes:\n";
    printProcesses(processes);

    auto fcfsRes = fcfs(processes);
    auto rrRes = roundRobin(processes, quantum);
    auto sjfRes = sjf(processes);
    auto paRes = priorityAging(processes);

    cout << "===== Summary Table =====\n";
    cout << left << setw(25) << "Algorithm"
        << setw(20) << "Avg Waiting Time"
        << setw(20) << "Avg Turnaround" << endl;
    cout << string(65, '-') << endl;
    cout << left << setw(25) << "FCFS" << setw(20) << fcfsRes.first << setw(20) << fcfsRes.second << endl;
    cout << left << setw(25) << "Round Robin" << setw(20) << rrRes.first << setw(20) << rrRes.second << endl;
    cout << left << setw(25) << "SJF" << setw(20) << sjfRes.first << setw(20) << sjfRes.second << endl;
    cout << left << setw(25) << "Priority + Aging" << setw(20) << paRes.first << setw(20) << paRes.second << endl;

    cout << "\n===== Simulation Complete =====\n";
    return 0;
}