#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
    int waitingTime;
    int turnaroundTime;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);

    // Input arrival time and burst time for each process
    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        cout << "Enter arrival time for Process " << i + 1 << ": ";
        cin >> processes[i].arrivalTime;
        cout << "Enter burst time for Process " << i + 1 << ": ";
        cin >> processes[i].burstTime;
        processes[i].remainingTime = processes[i].burstTime;
    }

    int complete = 0, currentTime = 0;
    int shortest = -1;
    int minRemaining = INT_MAX;
    bool found = false;

    while (complete != n) {
        shortest = -1;
        minRemaining = INT_MAX;
        found = false;

        // Find the process with the shortest remaining time at currentTime
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= currentTime && 
                processes[i].remainingTime > 0 &&
                processes[i].remainingTime < minRemaining) {
                minRemaining = processes[i].remainingTime;
                shortest = i;
                found = true;
            }
        }

        if (!found) {
            currentTime++;
            continue;
        }

        // Execute process for 1 unit of time
        processes[shortest].remainingTime--;
        currentTime++;

        // If the process is completed
        if (processes[shortest].remainingTime == 0) {
            complete++;
            processes[shortest].completionTime = currentTime;
            processes[shortest].turnaroundTime = 
                processes[shortest].completionTime - processes[shortest].arrivalTime;
            processes[shortest].waitingTime = 
                processes[shortest].turnaroundTime - processes[shortest].burstTime;
        }
    }

    double totalWaitingTime = 0, totalTurnaroundTime = 0;

    cout << "\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for (const auto &p : processes) {
        cout << "P" << p.id << "\t" 
             << p.arrivalTime << "\t" 
             << p.burstTime << "\t" 
             << p.waitingTime << "\t" 
             << p.turnaroundTime << "\n";
        totalWaitingTime += p.waitingTime;
        totalTurnaroundTime += p.turnaroundTime;
    }

    cout << "\nAverage Waiting Time = " << (totalWaitingTime / n);
    cout << "\nAverage Turnaround Time = " << (totalTurnaroundTime / n) << endl;

    return 0;
}
