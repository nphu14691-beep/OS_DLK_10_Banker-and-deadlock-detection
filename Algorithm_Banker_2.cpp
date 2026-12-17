//  ** The Phu **
// BANKER'S ALGORITHM (COMPLETE: SAFETY CHECK + RESOURCE REQUEST)
// Sample Test Case:
// 5 3
// 3 3 2
// 0 1 0
// 2 0 0
// 3 0 2
// 2 1 1 
// 0 0 2
// 7 5 3
// 3 2 2
// 9 0 2
// 2 2 2
// 4 3 3
// -> Test Request 1: Process 1 requests (1 0 2) => GRANTED
// -> Test Request 2: Process 4 requests (3 3 0) => DENIED (Insufficient Available resources)
// -> Test Request 3: Process 0 requests (0 2 0) => DENIED (Leads to Unsafe State)

#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Check if all processes have finished execution
bool fac(const vector<bool>& ansFinish){
    for(int i = 0; i < ansFinish.size(); i++){
        if(ansFinish[i] == false){
            return false;
        }
    }
    return true;
}

// ALGORITHM 1: Safety Algorithm
// Note: Pass applitable by value (no '&') to preserve the original Available vector
vector<bool> finish(vector<bool> ansFinish, vector<int> applitable, const vector<vector<int>>& application, const vector<vector<int>>& need, int& ans, vector<int>& safeSeq){
    int p = application.size();
    int m = applitable.size();
    int k = p;
    ans = 0;
    safeSeq.clear();
    ansFinish.assign(p, false);

    while(k--){
        if(fac(ansFinish)){
            break;
        }
        ans++;
        for(int i = 0; i < p; i++){
            if(ansFinish[i] == false){
                int cnt = 0;
                for(int j = 0; j < m; j++){
                    if(need[i][j] > applitable[j]){
                        cnt++;
                    }
                }
                if(cnt == 0){
                    ansFinish[i] = true;
                    safeSeq.push_back(i);
                    for(int j = 0; j < m; j++){
                        applitable[j] = applitable[j] + application[i][j];
                    }
                }
            }
        }
    }
    return ansFinish;
}

// ALGORITHM 2: Resource-Request Algorithm
void requestResource(int pid, const vector<int>& req, vector<int>& applitable, vector<vector<int>>& application, vector<vector<int>>& need){
    int p = application.size();
    int m = applitable.size();

    if(pid < 0 || pid >= p){
        cout << "=> ERROR: Invalid process ID (must be between 0 and " << p - 1 << ")!\n";
        return;
    }

    // Step 1: Check if Request <= Need[pid]
    for(int j = 0; j < m; j++){
        if(req[j] > need[pid][j]){
            cout << "=> DENIED (ERROR): Process P" << pid << " exceeded its maximum claim (Need)!\n";
            return;
        }
    }

    // Step 2: Check if Request <= Available (applitable)
    for(int j = 0; j < m; j++){
        if(req[j] > applitable[j]){
            cout << "=> DENIED (WAIT): Insufficient available resources for P" << pid << "!\n";
            return;
        }
    }

    // Step 3: Pretend to allocate requested resources
    for(int j = 0; j < m; j++){
        applitable[j] -= req[j];
        application[pid][j] += req[j];
        need[pid][j] -= req[j];
    }

    // Step 4: Run Safety Algorithm to verify if the new state is safe
    vector<bool> tempFinish(p, false);
    vector<int> safeSeq;
    int ans = 0;
    tempFinish = finish(tempFinish, applitable, application, need, ans, safeSeq);

    if(fac(tempFinish)){
        cout << "=> GRANTED: Resources allocated to P" << pid << "! System remains in a SAFE STATE.\n";
        cout << "   New Safe Sequence: ";
        for(int i = 0; i < safeSeq.size(); i++){
            cout << "P" << safeSeq[i] << (i == safeSeq.size() - 1 ? "" : " -> ");
        }
        cout << "\n";
    } else {
        // Rollback to previous state if unsafe
        for(int j = 0; j < m; j++){
            applitable[j] += req[j];
            application[pid][j] -= req[j];
            need[pid][j] += req[j];
        }
        cout << "=> DENIED & ROLLED BACK: Allocating to P" << pid << " leads to an UNSAFE STATE!\n";
    }
}

// Display the current system state table for presentation
void printTable(const vector<int>& applitable, const vector<vector<int>>& application, const vector<vector<int>>& Max, const vector<vector<int>>& need){
    int p = application.size();
    int m = applitable.size();
    cout << "\n------------------ SYSTEM STATE TABLE ------------------\n";
    cout << "Process    | Allocation |    Max     |    Need    \n";
    cout << "--------------------------------------------------------\n";
    for(int i = 0; i < p; i++){
        cout << "   P" << i << "      | ";
        for(int j = 0; j < m; j++) cout << setw(2) << application[i][j] << " ";
        cout << "  | ";
        for(int j = 0; j < m; j++) cout << setw(2) << Max[i][j] << " ";
        cout << "  | ";
        for(int j = 0; j < m; j++) cout << setw(2) << need[i][j] << " ";
        cout << "\n";
    }
    cout << "--------------------------------------------------------\n";
    cout << "Available Resources: ";
    for(int j = 0; j < m; j++) cout << applitable[j] << " ";
    cout << "\n--------------------------------------------------------\n";
}

int main(){
    cout << "Enter number of processes (p) and resource types (m): ";
    int p, m;
    cin >> p >> m;

    vector<int> applitable(m);
    cout << "Enter Available resources (" << m << " integers): ";
    for(int i = 0; i < m; i++){
        cin >> applitable[i];
    }

    cout << "Enter Allocation matrix (" << p << "x" << m << "):\n";
    vector<vector<int>> application(p, vector<int>(m));
    for(int i = 0; i < p; i++){
        for(int j = 0; j < m; j++){
            cin >> application[i][j];
        }
    }

    cout << "Enter Max matrix (" << p << "x" << m << "):\n";
    vector<vector<int>> Max(p, vector<int>(m));
    for(int i = 0; i < p; i++){
        for(int j = 0; j < m; j++){
            cin >> Max[i][j];
        }
    }

    // Calculate Need matrix and validate input data
    vector<vector<int>> need(p, vector<int>(m));
    for(int i = 0; i < p; i++){
        for(int j = 0; j < m; j++){
            if(application[i][j] < 0 || Max[i][j] < 0 || application[i][j] > Max[i][j]){
                cout << "INPUT ERROR at P" << i << ": Allocation cannot exceed Max or be negative!\n";
                return 0;
            }
            need[i][j] = Max[i][j] - application[i][j];
        }
    }

    // Interactive Menu
    int choice;
    do {
        cout << "\n================ BANKER'S ALGORITHM MENU ================\n";
        cout << "1. Display current state table (Allocation, Max, Need)\n";
        cout << "2. Check Safe State (Safety Algorithm)\n";
        cout << "3. Request additional resources (Resource-Request)\n";
        cout << "0. Exit\n";
        cout << "Select an option: ";
        cin >> choice;

        if(choice == 1){
            printTable(applitable, application, Max, need);
        } 
        else if(choice == 2){
            vector<bool> ansFinish(p, false);
            vector<int> safeSeq;
            int ans = 0;
            ansFinish = finish(ansFinish, applitable, application, need, ans, safeSeq);

            cout << "Process completion status (1: Finished, 0: Stuck): ";
            for(int i = 0; i < p; i++) cout << ansFinish[i] << " ";
            cout << "\n";

            if(fac(ansFinish)){
                cout << "=> RESULT: System is in a SAFE STATE (completed in " << ans << " passes).\n";
                cout << "=> Safe Sequence: ";
                for(int i = 0; i < safeSeq.size(); i++){
                    cout << "P" << safeSeq[i] << (i == safeSeq.size() - 1 ? "" : " -> ");
                }
                cout << "\n";
            } else {
                cout << "=> RESULT: System is in an UNSAFE STATE!\n";
            }
        } 
        else if(choice == 3){
            int pid;
            cout << "Enter requesting process ID (0 -> " << p - 1 << "): ";
            cin >> pid;
            vector<int> req(m);
            cout << "Enter Request vector (" << m << " integers): ";
            for(int j = 0; j < m; j++) cin >> req[j];

            requestResource(pid, req, applitable, application, need);
        }
    } while(choice != 0);

    return 0;
}
