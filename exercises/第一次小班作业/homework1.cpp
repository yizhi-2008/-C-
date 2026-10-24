#include <iostream>
using namespace std;

int main() {
    char c;
    cin.get(c);  // 读取一个字符，包括空格等字符

    if (c >= '0' && c <= '9') {
        const char* words[] = {
            "Zero", "One", "Two", "Three", "Four",
            "Five", "Six", "Seven", "Eight", "Nine"
        };
        cout << words[c - '0'] << endl;
    } else {
        cout << "Other" << endl;
    }

    return 0;
}