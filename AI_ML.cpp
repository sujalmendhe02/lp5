#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

void regression(vector<int> &x, vector<int> &y){
    int n = x.size();
    double sum_x = 0;
    double sum_y = 0;
    double sum_xy = 0;
    double sum_x2 = 0;
    
    #pragma omp reduction for(+:sum_x, sum_y, sum_xy, sum_x2)
    for(int i = 0; i < x.size(); i++){
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_x2 += x[i] * x[i];
    }
    
    double beta1 = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);
    
    double beta0 = (sum_y - beta1 * sum_x) / n;
    
    cout << "y = " << beta1 << "x + " << beta0 << endl; 
}

int main(){
    vector<int> x{1, 2, 3, 4, 5};
    vector<int> y{2, 4, 5, 4, 5};
    
    regression(x, y);
}