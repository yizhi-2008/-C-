using namespace std;
#include <iostream>

void PrintBlank(int num){
	for(int j=0;j<num;j++){
		std::cout <<" ";
	}
}

long long f(int);

void PrintCombine(int n){
	if(n==1){
		cout<<1<<" ";
		return;
	}
	for(int j=0;j<n;j++){
		if(j==0||j==n-1) cout<<1<<" ";
		else std::cout<<f(n-1)/(f(j)*f(n-1-j))<<" ";
		}
	}




long long f(int i){
	return i*(i==1? 1:f(i-1));
}