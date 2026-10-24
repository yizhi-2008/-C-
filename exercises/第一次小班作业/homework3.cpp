#include <iostream>
using namespace std;

int main() {
    int n;
    // 读取请求数量
    if (cin >> n) {
        int current_floor = 0; // 电梯当前所在楼层
        int total_time = 0;    // 总耗时

        // 循环读取 n 个目标楼层
        for (int i = 0; i < n; i++) {
            int target_floor;
            cin >> target_floor;

            // 判断是上楼还是下楼
            if (target_floor > current_floor) {
                total_time += (target_floor - current_floor) * 6; // 每上一层 6 秒
            } else if (target_floor < current_floor) {
                total_time += (current_floor - target_floor) * 4; // 每下一层 4 秒
            }
            
            // 每次到达目标楼层，都要停靠 5 秒
            total_time += 5;

            // 更新当前楼层为刚刚到达的楼层
            current_floor = target_floor;
        }

        // 输出总耗时
        cout << total_time << endl;
    }
    
    return 0;
}