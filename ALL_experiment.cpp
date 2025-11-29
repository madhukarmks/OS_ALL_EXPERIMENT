// ======================================================================================
// OPERATING SYSTEM LAB EXPERIMENTS - ALL PROGRAMS IN A SINGLE PAGE BY USING SWITCH CASE
// ======================================================================================

// ============================================================================
// EXPERIMENT 1: FCFS (First Come First Serve) CPU Scheduling
// ============================================================================
#include <iostream>
#include <iomanip>
using namespace std;

void FCFS() {
    int n;
    cout << "\n=== FCFS CPU SCHEDULING ===\n";
    cout << "Enter number of processes: ";
    cin >> n;
    
    int bt[n], wt[n], tat[n], arrival[n];
    float avg_wt = 0, avg_tat = 0;
    
    cout << "Enter burst time for each process:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << ": ";
        cin >> bt[i];
        arrival[i] = 0; // Assuming all arrive at time 0
    }
    
    // Calculate waiting time
    wt[0] = 0;
    for(int i = 1; i < n; i++) {
        wt[i] = bt[i-1] + wt[i-1];
    }
    
    // Calculate turnaround time
    for(int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    
    avg_wt /= n;
    avg_tat /= n;
    
    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << "\t" << bt[i] << "\t\t" << wt[i] << "\t\t" << tat[i] << endl;
    }
    
    cout << "\nAverage Waiting Time: " << avg_wt << endl;
    cout << "Average Turnaround Time: " << avg_tat << endl;
}

// ============================================================================
// EXPERIMENT 2: SJF (Shortest Job First) CPU Scheduling
// ============================================================================
void SJF() {
    int n;
    cout << "\n=== SJF CPU SCHEDULING ===\n";
    cout << "Enter number of processes: ";
    cin >> n;
    
    int pid[n], bt[n], wt[n], tat[n];
    float avg_wt = 0, avg_tat = 0;
    
    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "Enter burst time for P" << i+1 << ": ";
        cin >> bt[i];
    }
    
    // Sort processes by burst time (Selection Sort)
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(bt[i] > bt[j]) {
                swap(bt[i], bt[j]);
                swap(pid[i], pid[j]);
            }
        }
    }
    
    // Calculate waiting and turnaround time
    wt[0] = 0;
    for(int i = 1; i < n; i++) {
        wt[i] = bt[i-1] + wt[i-1];
    }
    
    for(int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    
    avg_wt /= n;
    avg_tat /= n;
    
    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t" << bt[i] << "\t\t" << wt[i] << "\t\t" << tat[i] << endl;
    }
    
    cout << "\nAverage Waiting Time: " << avg_wt << endl;
    cout << "Average Turnaround Time: " << avg_tat << endl;
}

// ============================================================================
// EXPERIMENT 3: Priority CPU Scheduling
// ============================================================================
void PriorityScheduling() {
    int n;
    cout << "\n=== PRIORITY CPU SCHEDULING ===\n";
    cout << "Enter number of processes: ";
    cin >> n;
    
    int pid[n], bt[n], priority[n], wt[n], tat[n];
    float avg_wt = 0, avg_tat = 0;
    
    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "Enter burst time for P" << i+1 << ": ";
        cin >> bt[i];
        cout << "Enter priority for P" << i+1 << " (lower number = higher priority): ";
        cin >> priority[i];
    }
    
    // Sort by priority
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(priority[i] > priority[j]) {
                swap(bt[i], bt[j]);
                swap(pid[i], pid[j]);
                swap(priority[i], priority[j]);
            }
        }
    }
    
    wt[0] = 0;
    for(int i = 1; i < n; i++) {
        wt[i] = bt[i-1] + wt[i-1];
    }
    
    for(int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    
    avg_wt /= n;
    avg_tat /= n;
    
    cout << "\nProcess\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t" << priority[i] << "\t\t" << bt[i] 
             << "\t\t" << wt[i] << "\t\t" << tat[i] << endl;
    }
    
    cout << "\nAverage Waiting Time: " << avg_wt << endl;
    cout << "Average Turnaround Time: " << avg_tat << endl;
}

// ============================================================================
// EXPERIMENT 4: Round Robin CPU Scheduling
// ============================================================================
void RoundRobin() {
    int n, quantum;
    cout << "\n=== ROUND ROBIN CPU SCHEDULING ===\n";
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> quantum;
    
    int bt[n], rem_bt[n], wt[n], tat[n];
    float avg_wt = 0, avg_tat = 0;
    
    for(int i = 0; i < n; i++) {
        cout << "Enter burst time for P" << i+1 << ": ";
        cin >> bt[i];
        rem_bt[i] = bt[i];
        wt[i] = 0;
    }
    
    int t = 0; // Current time
    bool done;
    
    do {
        done = true;
        for(int i = 0; i < n; i++) {
            if(rem_bt[i] > 0) {
                done = false;
                if(rem_bt[i] > quantum) {
                    t += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    t += rem_bt[i];
                    wt[i] = t - bt[i];
                    rem_bt[i] = 0;
                }
            }
        }
    } while(!done);
    
    for(int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    
    avg_wt /= n;
    avg_tat /= n;
    
    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << "\t" << bt[i] << "\t\t" << wt[i] << "\t\t" << tat[i] << endl;
    }
    
    cout << "\nAverage Waiting Time: " << avg_wt << endl;
    cout << "Average Turnaround Time: " << avg_tat << endl;
}

// ============================================================================
// EXPERIMENT 5: Deadlock Detection (Banker's Algorithm)
// ============================================================================
void Deadlock() {
    int n, m;
    cout << "\n=== DEADLOCK DETECTION (BANKER'S ALGORITHM) ===\n";
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resources: ";
    cin >> m;
    
    int alloc[n][m], max[n][m], avail[m], need[n][m];
    bool finish[n];
    int safeSeq[n];
    
    cout << "Enter allocation matrix:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for(int j = 0; j < m; j++)
            cin >> alloc[i][j];
        finish[i] = false;
    }
    
    cout << "Enter max matrix:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for(int j = 0; j < m; j++) {
            cin >> max[i][j];
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }
    
    cout << "Enter available resources: ";
    for(int j = 0; j < m; j++)
        cin >> avail[j];
    
    int count = 0;
    while(count < n) {
        bool found = false;
        for(int i = 0; i < n; i++) {
            if(!finish[i]) {
                bool canFinish = true;
                for(int j = 0; j < m; j++) {
                    if(need[i][j] > avail[j]) {
                        canFinish = false;
                        break;
                    }
                }
                
                if(canFinish) {
                    for(int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];
                    safeSeq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }
        
        if(!found) {
            cout << "\nSystem is in DEADLOCK state!\n";
            return;
        }
    }
    
    cout << "\nSystem is in SAFE state!\nSafe sequence: ";
    for(int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";
    cout << endl;
}

// ============================================================================
// EXPERIMENT 6: Producer-Consumer Problem
// ============================================================================
void ProducerConsumer() {
    int buffer[10], bufferSize = 5, in = 0, out = 0;
    int choice, item;
    
    cout << "\n=== PRODUCER-CONSUMER PROBLEM ===\n";
    cout << "Buffer Size: " << bufferSize << endl;
    
    while(true) {
        cout << "\n1. Produce\n2. Consume\n3. Exit\nChoice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                if((in + 1) % bufferSize != out) {
                    cout << "Enter item to produce: ";
                    cin >> item;
                    buffer[in] = item;
                    in = (in + 1) % bufferSize;
                    cout << "Item " << item << " produced!\n";
                } else {
                    cout << "Buffer is FULL!\n";
                }
                break;
                
            case 2:
                if(in != out) {
                    item = buffer[out];
                    out = (out + 1) % bufferSize;
                    cout << "Item " << item << " consumed!\n";
                } else {
                    cout << "Buffer is EMPTY!\n";
                }
                break;
                
            case 3:
                return;
                
            default:
                cout << "Invalid choice!\n";
        }
    }
}

// ============================================================================
// EXPERIMENT 7: Reader-Writer Problem
// ============================================================================
void ReaderWriter() {
    int readers = 0, writers = 0, choice;
    bool writing = false;
    
    cout << "\n=== READER-WRITER PROBLEM ===\n";
    
    while(true) {
        cout << "\nCurrent state - Readers: " << readers << ", Writers: " << writers << endl;
        cout << "1. Reader wants to read\n2. Reader finished reading\n";
        cout << "3. Writer wants to write\n4. Writer finished writing\n5. Exit\nChoice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                if(!writing && writers == 0) {
                    readers++;
                    cout << "Reader started reading. Total readers: " << readers << endl;
                } else {
                    cout << "Reader must wait (writer is active)!\n";
                }
                break;
                
            case 2:
                if(readers > 0) {
                    readers--;
                    cout << "Reader finished. Remaining readers: " << readers << endl;
                } else {
                    cout << "No readers to finish!\n";
                }
                break;
                
            case 3:
                if(readers == 0 && !writing) {
                    writing = true;
                    writers = 1;
                    cout << "Writer started writing.\n";
                } else {
                    cout << "Writer must wait (readers or another writer active)!\n";
                }
                break;
                
            case 4:
                if(writing) {
                    writing = false;
                    writers = 0;
                    cout << "Writer finished writing.\n";
                } else {
                    cout << "No writer to finish!\n";
                }
                break;
                
            case 5:
                return;
                
            default:
                cout << "Invalid choice!\n";
        }
    }
}

// ============================================================================
// EXPERIMENT 8: Dining Philosophers Problem
// ============================================================================
void DiningPhilosophers() {
    int n = 5;
    bool fork[5] = {true, true, true, true, true}; // true = available
    
    cout << "\n=== DINING PHILOSOPHERS PROBLEM ===\n";
    cout << "5 Philosophers, 5 Forks\n";
    
    while(true) {
        int choice, phil;
        cout << "\n1. Philosopher picks up forks\n2. Philosopher puts down forks\n3. Exit\nChoice: ";
        cin >> choice;
        
        if(choice == 3) break;
        
        cout << "Enter philosopher number (0-4): ";
        cin >> phil;
        
        if(phil < 0 || phil >= n) {
            cout << "Invalid philosopher number!\n";
            continue;
        }
        
        int left = phil;
        int right = (phil + 1) % n;
        
        switch(choice) {
            case 1:
                if(fork[left] && fork[right]) {
                    fork[left] = false;
                    fork[right] = false;
                    cout << "Philosopher " << phil << " picked up forks and is eating.\n";
                } else {
                    cout << "Philosopher " << phil << " cannot pick up forks (not available)!\n";
                }
                break;
                
            case 2:
                if(!fork[left] && !fork[right]) {
                    fork[left] = true;
                    fork[right] = true;
                    cout << "Philosopher " << phil << " put down forks.\n";
                } else {
                    cout << "Philosopher " << phil << " doesn't have both forks!\n";
                }
                break;
                
            default:
                cout << "Invalid choice!\n";
        }
    }
}

// ============================================================================
// EXPERIMENT 9: FIFO Page Replacement Algorithm
// ============================================================================
void FIFO() {
    int n, capacity;
    cout << "\n=== FIFO PAGE REPLACEMENT ===\n";
    cout << "Enter number of pages: ";
    cin >> n;
    cout << "Enter frame capacity: ";
    cin >> capacity;
    
    int pages[n], frame[capacity];
    int pageFaults = 0, index = 0;
    
    cout << "Enter page reference string:\n";
    for(int i = 0; i < n; i++)
        cin >> pages[i];
    
    for(int i = 0; i < capacity; i++)
        frame[i] = -1;
    
    cout << "\nPage\tFrames\t\tPage Fault\n";
    
    for(int i = 0; i < n; i++) {
        bool found = false;
        
        for(int j = 0; j < capacity; j++) {
            if(frame[j] == pages[i]) {
                found = true;
                break;
            }
        }
        
        cout << pages[i] << "\t";
        
        if(!found) {
            frame[index] = pages[i];
            index = (index + 1) % capacity;
            pageFaults++;
            
            for(int j = 0; j < capacity; j++) {
                if(frame[j] != -1)
                    cout << frame[j] << " ";
            }
            cout << "\t\tYes";
        } else {
            for(int j = 0; j < capacity; j++) {
                if(frame[j] != -1)
                    cout << frame[j] << " ";
            }
            cout << "\t\tNo";
        }
        cout << endl;
    }
    
    cout << "\nTotal Page Faults: " << pageFaults << endl;
    cout << "Page Fault Rate: " << (float)pageFaults/n * 100 << "%\n";
}

// ============================================================================
// EXPERIMENT 10: LRU Page Replacement Algorithm
// ============================================================================
void LRU() {
    int n, capacity;
    cout << "\n=== LRU PAGE REPLACEMENT ===\n";
    cout << "Enter number of pages: ";
    cin >> n;
    cout << "Enter frame capacity: ";
    cin >> capacity;
    
    int pages[n], frame[capacity], recent[capacity];
    int pageFaults = 0, counter = 0;
    
    cout << "Enter page reference string:\n";
    for(int i = 0; i < n; i++)
        cin >> pages[i];
    
    for(int i = 0; i < capacity; i++) {
        frame[i] = -1;
        recent[i] = 0;
    }
    
    cout << "\nPage\tFrames\t\tPage Fault\n";
    
    for(int i = 0; i < n; i++) {
        bool found = false;
        int pos = -1;
        
        for(int j = 0; j < capacity; j++) {
            if(frame[j] == pages[i]) {
                found = true;
                recent[j] = ++counter;
                break;
            }
        }
        
        cout << pages[i] << "\t";
        
        if(!found) {
            int lru = 0;
            for(int j = 1; j < capacity; j++) {
                if(recent[j] < recent[lru])
                    lru = j;
            }
            
            frame[lru] = pages[i];
            recent[lru] = ++counter;
            pageFaults++;
            
            for(int j = 0; j < capacity; j++) {
                if(frame[j] != -1)
                    cout << frame[j] << " ";
            }
            cout << "\t\tYes";
        } else {
            for(int j = 0; j < capacity; j++) {
                if(frame[j] != -1)
                    cout << frame[j] << " ";
            }
            cout << "\t\tNo";
        }
        cout << endl;
    }
    
    cout << "\nTotal Page Faults: " << pageFaults << endl;
    cout << "Page Fault Rate: " << (float)pageFaults/n * 100 << "%\n";
}

// ============================================================================
// MAIN MENU
// ============================================================================
int main() {
    int choice;
    
    while(true) {
        cout << "\n======================================\n";
        cout << "  OPERATING SYSTEM LAB EXPERIMENTS\n";
        cout << "======================================\n";
        cout << "1.  FCFS CPU Scheduling\n";
        cout << "2.  SJF CPU Scheduling\n";
        cout << "3.  Priority CPU Scheduling\n";
        cout << "4.  Round Robin CPU Scheduling\n";
        cout << "5.  Deadlock Detection\n";
        cout << "6.  Producer-Consumer Problem\n";
        cout << "7.  Reader-Writer Problem\n";
        cout << "8.  Dining Philosophers Problem\n";
        cout << "9.  FIFO Page Replacement\n";
        cout << "10. LRU Page Replacement\n";
        cout << "11. Exit\n";
        cout << "======================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1: FCFS(); break;
            case 2: SJF(); break;
            case 3: PriorityScheduling(); break;
            case 4: RoundRobin(); break;
            case 5: Deadlock(); break;
            case 6: ProducerConsumer(); break;
            case 7: ReaderWriter(); break;
            case 8: DiningPhilosophers(); break;
            case 9: FIFO(); break;
            case 10: LRU(); break;
            case 11: 
                cout << "Thank you for using the program!\n";
                return 0;
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    }
    
    return 0;

}
