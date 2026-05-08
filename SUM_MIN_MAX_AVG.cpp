#include <iostream>
#include <omp.h>
#include <vector>
#include <climits>
using namespace std;

int main(){
    int n; 
    cin >> n;
    vector<int> vec(n);
    
    for(int i = 0; i < n; i++){
        cin >> vec[i];
    }
    
    int sum = 0;
    #pragma omp reduction for(+:sum)
    for(int i = 0; i < n; i++){
        sum += vec[i];
    }
    
    int minimum = INT_MAX;
    #pragma omp reduction for(min:minimum)
    for(int i = 0; i < n; i++){
        if(vec[i] < minimum){
            minimum = vec[i];
        }
    }
    
    int maximum = INT_MIN;
    #pragma omp reduction for(max:maximum)
    for(int i = 0; i < n; i++){
        if(vec[i] > maximum){
            maximum = vec[i];
        }
    }
    
    double avg = (double)sum / n;
    
    cout << sum << endl;
    cout << minimum << endl;
    cout << maximum << endl;
    cout << avg << endl;
}