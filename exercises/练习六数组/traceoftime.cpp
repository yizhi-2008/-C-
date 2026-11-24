#include <iostream>
#include <vector>
using namespace std;

// 判断是否是闰年
bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // 平年每个月的基础天数（下标 1 到 12）
    int m_days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    vector<int> calendar;

    // 生成一个 200 年的超级日历（包含平年、闰年、世纪年等所有情况）
    for (int y = 2000; y <= 2200; y++) {
        for (int m = 1; m <= 12; m++) {
            if (m == 2 && isLeap(y)) {
                calendar.push_back(29); // 闰年 2 月
            } else {
                calendar.push_back(m_days[m]); // 普通月份
            }
        }
    }

    // 在这个日历中滑动寻找，看有没有和输入一模一样的子串
    bool found = false;
    for (int i = 0; i <= calendar.size() - n; i++) {
        bool match = true;
        for (int j = 0; j < n; j++) {
            if (a[j] != calendar[i + j]) {
                match = false;
                break;
            }
        }
        if (match) {
            found = true;
            break;
        }
    }

    if (found) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}