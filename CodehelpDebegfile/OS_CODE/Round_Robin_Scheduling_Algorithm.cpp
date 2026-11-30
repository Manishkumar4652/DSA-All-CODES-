
#include <iostream>
using namespace std;

int main()
{
    int n, quantum;
    int bt[100], rem[100];
    int wt[100], tat[100];
    int time = 0;
    float avg_wt = 0, avg_tat = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter burst time of each process:" << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << ": ";
        cin >> bt[i];
        rem[i] = bt[i];
    }

    cout << "Enter the time quantum: ";
    cin >> quantum;

    // Execute processes using Round Robin
    while (true)
    {
        bool done = true;

        for (int i = 0; i < n; i++)
        {
            if (rem[i] > 0)
            {
                done = false;

                if (rem[i] > quantum)
                {
                    time += quantum;
                    rem[i] -= quantum;
                }
                else
                {
                    time += rem[i];
                    rem[i] = 0;
                    tat[i] = time;
                    wt[i] = tat[i] - bt[i];
                }
            }
        }

        if (done)
            break;
    }

    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";

    for (int i = 0; i < n; i++)
    {
        avg_wt += wt[i];
        avg_tat += tat[i];

        cout << "P" << i + 1 << "\t"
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

// Enter burst time of each process:
// P1: 5
// P2: 2
// P3: 3
// P4: 4

// Enter the time quantum: 4

// Process  Burst Time  Waiting Time  Turnaround Time
// P1       5           9             14
// P2       2           4             6
// P3       3           6             9
// P4       4           9             13

// Average Waiting Time = 7
// Average Turnaround Time = 10.5