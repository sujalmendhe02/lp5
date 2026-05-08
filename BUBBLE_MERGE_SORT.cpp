#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

void bubble_sort(vector<int>&vec){
    
    for(int i = 0; i < vec.size(); i++){
        
        #pragma omp parallel for
            for(int j = 0; j < vec.size()-1; j+=2){
                if(vec[j] > vec[j+1]){
                    swap(vec[j], vec[j+1]);
                }
            }
        
        #pragma omp parallel for
            for(int j = 1; j < vec.size()-1; j+=2){
                if(vec[j] > vec[j+1]){
                    swap(vec[j], vec[j+1]);
                }
            }
    }
    
}

void merge(int s, int e, int mid, vector<int>& vec){
    int n1 = mid-s+1, n2 = e-mid;
    vector<int> arr1(n1);
    vector<int> arr2(n2);
    
    for(int i = 0; i < n1; i++){
        arr1[i] = vec[i+s];
    }
    
    for(int i = 0; i < n2; i++){
        arr2[i] = vec[i+mid+1];
    }
    
    int i = 0, j = 0, k = s;
    while(i < n1 && j < n2){
        if(arr1[i] < arr2[j]){
            vec[k++] = arr1[i++]; 
        }
        else{
            vec[k++] = arr2[j++];
        }
    }
    
    while(i < n1){
        vec[k++] = arr1[i++]; 
    }
    
    while(j < n2){
        vec[k++] = arr2[j++];
    }
}

void merge_sort(int s, int e, vector<int>& vec){
    if(s >= e){
        return;
    }
    
    int mid = (s + e)/2;
    #pragma omp parallel sections
    {
        #pragma omp section
        {
            merge_sort(s, mid, vec);
        }
        
        #pragma omp section
        {
            merge_sort(mid+1, e, vec);
        }
    }
    
    merge(s, e, mid, vec);
}

int main(){
    int n; 
    cin >> n;
    
    vector<int> vec(n);
    
    for(int i = 0; i < n; i++){
        cin >> vec[i];
    }
    
    bubble_sort(vec);
    merge_sort(0, n-1, vec);
    
    for(int i = 0; i < n; i++){
        cout << vec[i] << " ";
    }
}