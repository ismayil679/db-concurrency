#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

struct Operation {
    int time;         // time: 1, 2, 3 ...
    int order;        // helps with tie-handling for equal times
    int trx;          // transaction number: 1, 2, 3 ...
    string type;      // READ or WRITE
    string item;      // A, B, C ...
};

bool hasCycleDFS(int node, vector<vector<int>>& graph, vector<int>& state) {
    // state:
    // 0 = not visited
    // 1 = currently visiting
    // 2 = finished

    state[node] = 1;

    for (int next : graph[node]) {
        if (state[next] == 1) {
            // back edge found -> cycle
            return true;
        }
        if (state[next] == 0) {
            if (hasCycleDFS(next, graph, state)) {
                return true;
            }
        }
    }

    state[node] = 2;
    return false;
}

int main() {
    vector<Operation> ops;
    string line;
    int currentTrx = 0;
    int maxTrx = 0;
    int orderCounter = 0;

    while (getline(cin, line)) {        // feed the line into the vector and seperate the values declared in the struct above
        if (line.empty()) continue;

        if (line == "TRX") {
            currentTrx++;
            maxTrx = max(maxTrx, currentTrx);
        }
        else {
            // line format example: 1,READ(A)
            stringstream ss(line);        
            string timeStr, opStr;

            getline(ss, timeStr, ',');    // line until comma is timeStr
            getline(ss, opStr);          // rest of the line is opStr 

            int time = stoi(timeStr);

            // opStr is like READ(A) or WRITE(B)
            int leftParenthesis = opStr.find('(');
            int rightParenthesis = opStr.find(')');

            string type = opStr.substr(0, leftParenthesis);
            string item = opStr.substr(leftParenthesis + 1, rightParenthesis - leftParenthesis - 1);

            ops.push_back({ time, orderCounter++, currentTrx, type, item });
        }
    }

    // sort operations by time
    for (int i = 0; i < (int)ops.size(); i++) {
        for (int j = i + 1; j < (int)ops.size(); j++) {
            if (ops[i].time > ops[j].time ||
                (ops[i].time == ops[j].time && ops[i].order > ops[j].order)) {
                swap(ops[i], ops[j]);
            }
        }
    }


    // graph of transactions: 1..maxTrx
    vector<vector<int>> graph(maxTrx + 1);
    vector<vector<bool>> edgeExists(maxTrx + 1, vector<bool>(maxTrx + 1, false));

    // build conflict graph
    for (int i = 0; i < (int)ops.size(); i++) {
        for (int j = i + 1; j < (int)ops.size(); j++) {
            // different transactions
            if (ops[i].trx == ops[j].trx) continue;

            // same item
            if (ops[i].item != ops[j].item) continue;

            // at least one is WRITE
            bool conflict = (ops[i].type == "WRITE" || ops[j].type == "WRITE");

            if (conflict) {
                // determine edge direction
                int from = ops[i].trx;
                int to = ops[j].trx;

                //add edge only if not already added
                if (!edgeExists[from][to]) {
                    graph[from].push_back(to);
                    edgeExists[from][to] = true;
                }
            }
        }
    }

    // detect cycle
    vector<int> state(maxTrx + 1, 0);

    for (int i = 1; i <= maxTrx; i++) {
        if (state[i] == 0) {
            if (hasCycleDFS(i, graph, state)) {
                cout << 0;
                return 0;
            }
        }
    }

    cout << 1;
    return 0;
}