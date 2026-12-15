#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const long double e=1e-20;
long double a,b,c,d;

double bs(long double L,long double R,int i){//代表左边的值是大还是小于零
    if(i>=100){
        return L;//如果是精度问题就调整e
    }
   long double l=a*pow(L,3)+b*pow(L,2)+c*L+d;
     long double r=a*pow(R,3)+b*pow(R,2)+c*R+d;
long double Mid=(L+R)/2.0;
    //cout<<Mid<<"\n";
  long  double mid=a*pow(Mid,3)+b*pow(Mid,2)+c*Mid+d;
    //cout<<l<<" "<<r<<" "<<mid<<"\n";
    if(abs(mid)<e){return Mid;}
    if(l*mid>e){
        return bs(Mid,R,i+1);
    }else{
       return bs(L,Mid,i+1);
    }
    
}


int main(){
    cin>>a>>b>>c>>d;
 //   cout<<a<<" "<<b<<" "<<c<<" "<<d<<"\n";
   // cout<<a*pow(-2.00,3)<<" "<<b*pow(-2.00,2)<<" "<<-2*c<<"\n";
    double l=a*pow(-2.00,3)+b*pow(-2.00,2)-2*c+d;
    //cout<<l<<"\n";
    cout<<fixed<<setprecision(2);
    for(int i=-100;i<=100;i++){
       long double k=i;
        long double l=a*pow(k,3)+b*pow(k,2)+c*k+d;
        long double r=a*pow(k+1,3)+b*pow(k+1,2)+c*(k+1)+d;
        //cout<<fixed<<setprecision(2)<<l<<"\n";
        if(abs(l)<e){
            cout<<(double)i<<" ";
        }else if(l*r<0){
            long double x=bs(i,i+1,0);
            //if(x<0.01)x=0.00;
            cout<<x<<" ";
        }
    }

}
// #include <iostream>
// #include <iomanip>
// #include <cmath>
// #include <algorithm>
// using namespace std;

// long double a, b, c, d;

// long double f(long double x) {
//     return ((a * x + b) * x + c) * x + d;
// }

// long double solve(long double L, long double R) {
//     long double fL = f(L);

//     for (int i = 0; i < 100; ++i) {
//         long double M = (L + R) / 2.0L;
//         long double fM = f(M);

//         if (fM == 0.0L) return M;

//         if ((fL > 0.0L) == (fM > 0.0L)) {
//             L = M;
//             fL = fM;
//         } else {
//             R = M;
//         }
//     }

//     return (L + R) / 2.0L;
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     cin >> a >> b >> c >> d;

//     // 导数：3a*x^2 + 2b*x + c
//     long double disc = b * b - 3.0L * a * c;
//     long double s = sqrt(disc);

//     long double p1 = (-b - s) / (3.0L * a);
//     long double p2 = (-b + s) / (3.0L * a);

//     if (p1 > p2) swap(p1, p2);

//     long double ans[3];

//     ans[0] = solve(-101.0L, p1);
//     ans[1] = solve(p1, p2);
//     ans[2] = solve(p2, 101.0L);

//     cout << fixed << setprecision(2);

//     for (int i = 0; i < 3; ++i) {
//         if (fabs(ans[i]) < 0.005L) ans[i] = 0.0L;
//         cout << ans[i] << ' ';
//     }

//     cout << '\n';
//     return 0;
// }