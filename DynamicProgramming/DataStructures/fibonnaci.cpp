#include<bits/stdc++.h>
using namespace std;

int fibcalc(int n , vector<int>&dynamicP){
    if(n<=1){
        return n;
    }

    if(dynamicP[n]!=-1){
        return dynamicP[n];
    }

    dynamicP[n]=fibcalc(n-1,dynamicP)+fibcalc(n-2,dynamicP);
    return dynamicP[n];
}

int fib(int n){
    vector<int>dynamicP(n+1,-1);
    return fibcalc(n,dynamicP);
   
}

int main(){

    int n ;
    cout<<"Enter value of n: ";
    cin>>n;
    cout<<"Fibbonoci number is : "<<fib(n)<<endl;

    return 0;
}