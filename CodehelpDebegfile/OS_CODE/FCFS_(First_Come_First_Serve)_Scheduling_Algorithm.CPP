
#include <iostream>
using namespace std;

int main()
{
    int n;
    int bt[100], wt[100], tat[100];
    float avg_wt = 0, avg_tat = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter burst time of processes:" << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << ": ";
        cin >> bt[i];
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
        cout << "P" << i + 1 << "\t"
             << bt[i] << "\t\t"
             << wt[i] << "\t\t"
             << tat[i] << endl;
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    cout << "\nAverage Waiting Time = " << avg_wt;
    cout << "\nAverage Turnaround Time = " << avg_tat;

    return 0;
}






// Enter number of processes: 3

// Enter burst time of processes:
// P1: 4
// P2: 5
// P3: 6

// Process  Burst Time  Waiting Time  Turnaround Time
// P1       4           0             4
// P2       5           4             9
// P3       6           9             15

// Average Waiting Time = 4.33
// Average Turnaround Time = 9.33