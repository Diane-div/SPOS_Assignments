#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<int> burstTime(n);

    // Input burst times
    for (int i = 0; i < n; i++) {
        cout << "Enter burst time for process " << i + 1 << ": ";
        cin >> burstTime[i];
    }

    vector<int> waitingTime(n, 0);
    vector<int> turnaroundTime(n, 0);

    // Calculate waiting time
    // waiting time for first process is 0
    for (int i = 1; i < n; i++) {
        waitingTime[i] = waitingTime[i - 1] + burstTime[i - 1];
    }

    // Calculate turnaround time
    for (int i = 0; i < n; i++) {
        turnaroundTime[i] = burstTime[i] + waitingTime[i];
    }

    // Calculate average waiting time and turnaround time
    double totalWaitingTime = 0, totalTurnaroundTime = 0;
    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << "\t\t" << burstTime[i] << "\t\t" << waitingTime[i] << "\t\t" << turnaroundTime[i] << "\n";
        totalWaitingTime += waitingTime[i];
        totalTurnaroundTime += turnaroundTime[i];
    }

    cout << "\nAverage Waiting Time = " << (totalWaitingTime / n);
    cout << "\nAverage Turnaround Time = " << (totalTurnaroundTime / n) << endl;

    return 0;
}
