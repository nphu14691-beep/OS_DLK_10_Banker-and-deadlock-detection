//  ** The Phu **
// ALGORITHM BANKER
// Test Case 
// Khai báo số tiến trình
// 5
// Khai báo số tài nguyên
// 3
// 3 3 2
// Khai báo mỗi tiến trình đang giữ tài nguyên nào bao nhiêu của chương trình
// 0 1 0
// 2 0 0
// 3 0 2
// 2 1 1 
// 0 0 2
// Số tài nguyên Max cần có để hoạt động hết chương trình
// 7 5 3
// 3 2 2
// 9 0 2
// 2 2 2
// 4 3 3
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;
// Giải Thuật Banker, hàm này sẽ kiểm tra chuỗi an toàn
// khai báo hàm lamba vector<bool>
bool fac(vector<bool>& ansFinish){
    for(int i = 0; i < ansFinish.size(); i++){
        if(ansFinish[i] == false){
            return false;
        }
    }
    return true;
}
vector <bool> finish(vector<bool>& ansFinish, vector<int>& applitable, vector<vector<int>>& application, vector<vector<int>>& need, int& ans, vector<int>& safeSeq){
    int p = application.size();
    int m = applitable.size();
    int k = p;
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
int main(){
    // Minh hạo algorithm Banker
    // ví dụ tac có 3 loai tài (A, B, C);
    // A : CPU
    // B : RAM
    // C : Ổ Cứng
    // D : ...
    cout << "Khai báo số tiến trình(p), Số tài nguyên(m)" << endl;
    int p, m;
    cin >> p >> m;
    vector <int> applitable(m);
    for(int i = 0; i < m; i++){
        cin >> applitable[i];
    }
    cout << "Khai báo mỗi tiến trình đang giữ tài nguyên nào bao nhiêu của chương trình" << endl;
    vector <vector<int>> application;
    for(int i = 0; i < p; i++){
        vector<int> appli(m);
        for(int j = 0; j < m; j++){
            cin >> appli[j];
        }
        application.push_back(appli);
    }
    cout << "Số tài nguyên Max cần có để hoạt động hết chương trình" << endl;
    vector <vector<int>> Max;
    for(int i = 0; i < p; i++){
        vector <int> Maxarr(m);
        for(int j = 0; j < m; j++){
            cin >> Maxarr[j];
        }
        Max.push_back(Maxarr);
    }
    // nhu cầu các tiên trình cần cấp
    vector <vector<int>> need(p, vector <int>(m));
    for(int i = 0; i < p; i++){
        for(int j = 0; j < m; j++){
            need[i][j] = Max[i][j] - application[i][j];
        }
    }
    // Khởi tạo mảng f/t theo dõi chuỗi an toàn
    vector<bool> ansFinish(p, false);
    vector<int> safeSeq;
    int ans = 0;
    ansFinish = finish(ansFinish, applitable, application, need, ans, safeSeq);
    cout << "1 là mỗi tiến trình đều hoàn thành, còn 0 là chưa hoàn thành" << endl;
    for(int i = 0; i < ansFinish.size(); i++){
        cout << ansFinish[i] << " ";
    }
    cout << endl;
    if(fac(ansFinish)){
        cout << "Chuỗi an toàn là" << endl;
        for(int i = 0; i < safeSeq.size(); i++){
            cout << safeSeq[i] << " ";
        }
    }
    cout << endl;
    cout << "số lần lặp để trương trình hoàn thành cung cấp tài nguyên cho tiến trình" << ans << endl;
    return 0;
}