
#include <iostream>
using namespace std;

int main()
{
    int n;
    int bt[100], wt[100], tat[100], p[100];
    float avg_wt = 0, avg_tat = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter burst time of processes:" << endl;

    for (int i = 0; i < n; i++)
    {
        p[i] = i + 1;
        cout << "P" << p[i] << ": ";
        cin >> bt[i];
    }

    // Sort processes according to burst time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (bt[j] > bt[j + 1])
            {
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

    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i] << "\t"
             << bt[i] << "\t\t"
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

// Enter burst time of processes:
// P1: 7
// P2: 5
// P3: 10
// P4: 2

// Process  Burst Time  Waiting Time  Turnaround Time
// P4       2           0             2
// P2       5           2             7
// P1       7           7             14
// P3       10          14            24

// Average Waiting Time = 5.75
// Average Turnaround Time = 11.75