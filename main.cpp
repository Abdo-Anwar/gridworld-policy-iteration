#include <bits/stdc++.h>
using namespace std;
const int N = 5, A = 4; //size of grid, number of actions
const double F = 0.95; // discount factor
const int ax[] = {-1, 1, 0, 0}; //actions
const int ay[] = {0, 0, -1, 1};
const char ac[] = {'^', 'v', '<', '>'};

struct cell{
	double reward;
	double value;
	char p;
};
cell grid[N][N];

int get_action(char c){
	return find(ac, ac + A, c) - ac;
}

void init_grid(int R1, int R2){ //initialize cells
	for(int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			grid[i][j].reward = 2 - j;
			grid[i][j].value = 0;
			grid[i][j].p = 'v';
		}
		}
	grid[0][0].reward = grid[0][0].value = R1;
	grid[0][N - 1].reward = grid[0][N - 1].value = R2;
	grid[0][0].p = grid[0][N - 1].p = '.';
}

double calc(int x, int y, int a){ //bellman equation
	double ret = 0;
	for(int c = 0; c < A; c++){
		int nx = min(max(x + ax[c], 0), N - 1), ny = min(max(y + ay[c], 0), N - 1);
		ret += (c == a ? 0.7 : 0.1) * grid[nx][ny].value;
	}
	return grid[x][y].reward + F * ret;
}

void value_iteration(bool print = false){
	int max_iterations = 1000000;
	bool converged = 0;
	while(!converged && max_iterations > 0){
		converged = 1, max_iterations--;
		double newvals[N][N];
		for(int i = 0; i < N; i++){
			for(int j = 0; j < N; j++){
				if(i == 0 && (j == 0 || j == N - 1)){
					newvals[i][j] = grid[i][j].value;
					continue;
				}
				newvals[i][j] = calc(i, j, 0);
				for(int a = 1; a < A; a++)
					newvals[i][j] = max(newvals[i][j], calc(i, j, a));
			}
		}
		
		for(int i = 0; i < N; i++)
			for(int j = 0; j < N; j++)
				if(newvals[i][j] != grid[i][j].value){
					converged = 0;
					grid[i][j].value = newvals[i][j];
				}
	}
	if(print){
		cout << "Values:\n";
		for(int i = 0; i < N; i++)
			for(int j = 0; j < N; j++)
				cout << grid[i][j].value << "\t\n"[j + 1 == N];
		cout << "\n";
	}
}

void extract_policy(bool print = false){
	for(int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			if(i == 0 && (j == 0 || j == N - 1))
				continue;
			for(int a = 0; a < A; a++){
				if(calc(i, j, a) > calc(i, j, get_action(grid[i][j].p))){
					grid[i][j].p = ac[a];
				}
			}
		}
	}
	if(print){
		cout << "Policy:\n";
		for(int i = 0; i < N; i++)
			for(int j = 0; j < N; j++)
				cout << grid[i][j].p << " \n"[j + 1 == N];
		cout << "\n";
	}
}


void policy_iteration(bool print = false){ // make policy evaluation and improvement
	srand(time(NULL));
	for(int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			if(i == 0 && (j == 0 || j == N - 1))
				continue;
			grid[i][j].p = ac[rand() % 4];
		}
	}
	int max_iterations = 1000;
	bool policy_converged = 0;
	while(!policy_converged && max_iterations > 0){  //policy iteration loop
		policy_converged = 1, max_iterations--;
		for(int i = 0; i < N; i++){
			for(int j = 0; j < N; j++){
				if(i == 0 && (j == 0 || j == N - 1)){
					grid[i][j].value = grid[i][j].reward;
					continue;
				}
				grid[i][j].value = 0;
			}
		}
		int value_max_iterations = 100000;
		bool value_converged = 0;
		while(!value_converged && value_max_iterations > 0){ //ev
			value_converged = 1, value_max_iterations--;
			double newvalue[N][N];
			for(int i = 0; i < N; i++){
				for(int j = 0; j < N; j++){
					if(i == 0 && (j == 0 || j == N - 1)){
						newvalue[i][j] = grid[i][j].value;
						continue;
					}
					newvalue[i][j] = calc(i, j, get_action(grid[i][j].p));
				}
			}
			for(int i = 0; i < N; i++){ 
				for(int j = 0; j < N; j++){
					if(newvalue[i][j] != grid[i][j].value){
						value_converged = 0;
						grid[i][j].value = newvalue[i][j];
					}
				}
			}
		}
		for(int i = 0; i < N; i++){ //imp
			for(int j = 0; j < N; j++){
				if(i == 0 && (j == 0 || j == N - 1))
					continue;
				for(int a = 0; a < A; a++){
					if(calc(i, j, a) > calc(i, j, get_action(grid[i][j].p))){
						grid[i][j].p = ac[a];
						policy_converged = 0;
					}
				}
			}
		}
	}
	if(print){
		cout << "Policy:\n";
		for(int i = 0; i < N; i++)
			for(int j = 0; j < N; j++)
				cout << grid[i][j].p << " \n"[j + 1 == N];
		cout << "\n";
	}
}

int main(){
	cout << fixed << setprecision(2);
	vector<array<int, 2>> R = {{100, 110}, {10, 100}, {1, 10}, {10, 15}};
	for(auto [R1, R2] : R){
		cout << "Case: R1 = " << R1 << " R2 = " << R2 << "\n\n";
	    init_grid(R1, R2);
	    
	    value_iteration(true);
	    extract_policy(true);
	    policy_iteration(true);
	    cout << "\n";
    }
    return 0;
}
