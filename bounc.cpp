#include <bits/stdc++.h>
using namespace std;

const int N = 5, A = 4; // size of grid, number of actions
const double F = 0.95; // discount factor
const int ax[] = {-1, 1, 0, 0}; // actions: Up, Down, Left, Right
const int ay[] = {0, 0, -1, 1};
const char ac[] = {'^', 'v', '<', '>'}; // Char representation

struct cell {
    double reward;
    double value;
    char p; // Policy
};
cell grid[N][N];
//only english comments below

// function to initialize the grid with rewards and random policy
void init_grid(int R1, int R2) {
    // Seed for random policy
    srand(time(0)); 
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j].reward = 2 - j; // Default reward
            grid[i][j].value = 0;      // Start values at 0
            grid[i][j].p = ac[rand() % A]; // Random Policy 
        }
    }
    grid[0][0].reward = R1;
    grid[0][N - 1].reward = R2;
}

// Helper function to calculate expected value for a given action
// Bellman expectation for a specific action
double calc_q_value(int x, int y, int action_idx) {
    double ret = 0;
    // Transition model: 0.7 for intended, 0.1 for others
    for (int c = 0; c < A; c++) {
        int nx = min(max(x + ax[c], 0), N - 1);
        int ny = min(max(y + ay[c], 0), N - 1);
        
        double prob = (c == action_idx) ? 0.7 : 0.1;
        ret += prob * grid[nx][ny].value;
    }
    return grid[x][y].reward + F * ret;
}

// 1. Policy Evaluation
// Calculate cell values based on the current fixed policy
void policy_evaluation() {
    double theta = 1e-6; // Error threshold for stopping
    while (true) {
        double delta = 0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                double v = grid[i][j].value;
                
                // Identify the current action for the cell
                int current_action_idx = -1;
                for(int k=0; k<A; k++) if(ac[k] == grid[i][j].p) current_action_idx = k;
                
                // Update the value based on this action only
                grid[i][j].value = calc_q_value(i, j, current_action_idx);
                
                delta = max(delta, abs(v - grid[i][j].value));
            }
        }
        if (delta < theta) break;
    }
}

// 2. Policy Improvement
// Adjust the policy to choose the best direction based on calculated values
bool policy_improvement() {
    bool policy_stable = true;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            char old_action = grid[i][j].p;
            
            // Find the best action that currently yields the highest value
            int best_a = -1;
            double best_val = -1e9;
            
            for (int a = 0; a < A; a++) {
                double val = calc_q_value(i, j, a);
                if (val > best_val) {
                    best_val = val;
                    best_a = a;
                }
            }
            
            grid[i][j].p = ac[best_a];
            
            if (old_action != grid[i][j].p) {
                policy_stable = false;
            }
        }
    }
    return policy_stable;
}

void policy_iteration() {
    int iterations = 0;
    while (true) {
        iterations++;
        // step 1: evaluate current policy
        policy_evaluation();
        
        // step 2: improve policy
        bool stable = policy_improvement();
        
        // if policy didn't change, we've reached optimal solution
        if (stable) {
            cout << "Converged after " << iterations << " policy iterations.\n";
            break;
        }
    }
    
    // Print final results
    cout << "Values (via Policy Iteration):\n";
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            cout << grid[i][j].value << "\t\n"[j + 1 == N];

    cout << "Optimal Policy:\n";
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            cout << grid[i][j].p << " \n"[j + 1 == N];
    cout << "\n";
}

int main() {
    cout << fixed << setprecision(2);
    vector<array<int, 2>> R = {{100, 110}, {10, 100}, {1, 10}, {10, 15}};
    
    for (auto [R1, R2] : R) {
        cout << "========================================\n";
        cout << "Case: R1 = " << R1 << " R2 = " << R2 << "\n";
        init_grid(R1, R2);
        policy_iteration();
        cout << "\n";
    }
    return 0;
}