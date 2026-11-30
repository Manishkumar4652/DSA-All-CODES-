
#include <iostream>
using namespace std;

int main()
{
    int n;
    int bt[100], wt[100], tat[100];
    int priority[100], p[100];
    float avg_wt = 0, avg_tat = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter burst time and priority of each process:" << endl;

    for (int i = 0; i < n; i++)
    {
        p[i] = i + 1;

        cout << "Burst time of P" << p[i] << ": ";
        cin >> bt[i];

        cout << "Priority of P" << p[i] << ": ";
        cin >> priority[i];
    }

    // Sort according to priority
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (priority[j] > priority[j + 1])
            {
                swap(priority[j], priority[j + 1]);
                swap(bt[j], bt[j + 1]);
                swap(p[j], p[j + 1]);
            }
        }
    }

    wt[0] = 0;

    for (int i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    for (int i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    cout << "\nProcess\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i] << "\t"
             << bt[i] << "\t\t"
             << priority[i] << "\t\t"
             << wt[i] << "\t\t"
             << tat[i] << endl;
    }

    avg_wt /= n;
    avg_tat /= n;

    cout << "\nAverage Waiting Time = " << avg_wt;
    cout << "\nAverage Turnaround Time = " << avg_tat;

    return 0;
}








// Enter number of processes: 4

// Burst time of P1: 7
// Priority of P1: 2

// Burst time of P2: 5
// Priority of P2: 3

// Burst time of P3: 10
// Priority of P3: 1

// Burst time of P4: 2
// Priority of P4: 4

// Process  Burst Time  Priority  Waiting Time  Turnaround Time
// P3       10          1         0             10
// P1       7           2         10            17
// P2       5           3         17            22
// P4       2           4         22            24

// Average Waiting Time = 12.25
// Average Turnaround Time = 18.25