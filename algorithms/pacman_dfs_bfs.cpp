// ============================================================
// 吃豆人迷宫寻路：BFS / DFS 对比（C++17）
// 地图符号：
//   #  墙，不能通过
//   .  豆子，可以通过
//   P  吃豆人起点
//   G  目标（大能量豆）
//
// 说明：地图是平坦网格，每走一格代价都是 1，所以 BFS 找到的是最短路。
// 编译：g++ -std=c++17 -Wall -Wextra -O2 pacman_dfs_bfs.cpp -o pacman
// 运行：./pacman
// ============================================================

#include <algorithm>   // reverse
#include <iostream>    // cout
#include <queue>       // queue，BFS 用
#include <stdexcept>   // runtime_error
#include <string>      // string
#include <vector>      // vector

using namespace std;

// 四个方向：上、下、左、右。
// DFS 会按这个固定顺序尝试，所以换顺序可能得到不同的 DFS 路径。
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

// 网格坐标。
struct Point {
    int r = -1;  // 行号，从 0 开始
    int c = -1;  // 列号，从 0 开始

    // 判断两个坐标是否相同，BFS/DFS 中要频繁比较。
    bool operator==(const Point& other) const {
        return r == other.r && c == other.c;
    }

    // 判断两个坐标是否不同，路径回溯时用来判断是否到起点。
    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
};

// 把地图、起点、终点和两种搜索封装在一起。
class MazeSolver {
public:
    // 构造函数：保存地图，并找出 P 和 G。
    explicit MazeSolver(const vector<string>& map) : maze_(map) {
        rows_ = static_cast<int>(maze_.size());  // 行数
        cols_ = rows_ > 0 ? static_cast<int>(maze_[0].size()) : 0;  // 列数

        // 遍历整张地图，记录起点和终点。
        for (int r = 0; r < rows_; ++r) {
            for (int c = 0; c < cols_; ++c) {
                if (maze_[r][c] == 'P') start_ = {r, c};
                if (maze_[r][c] == 'G') goal_ = {r, c};
            }
        }

        // 地图必须同时有起点和终点，否则后面的搜索没有意义。
        if (start_.r == -1 || goal_.r == -1) {
            throw runtime_error("地图中必须各有一个 P 和 G");
        }
    }

    // BFS：广度优先搜索，返回从 start_ 到 goal_ 的最短路径。
    vector<Point> bfs() {
        visitedCount_ = 0;

        // seen[r][c] 表示这个格子是否已经被发现，防止重复入队。
        vector<vector<bool>> seen(rows_, vector<bool>(cols_, false));

        // parent[r][c] 记录“是谁走到 (r,c) 的”，用于最后倒推路径。
        vector<vector<Point>> parent(rows_, vector<Point>(cols_));

        queue<Point> q;  // BFS 的队列：先进先出
        seen[start_.r][start_.c] = true;  // 起点已经发现
        ++visitedCount_;                  // 起点算访问 1 个格子
        q.push(start_);                   // 起点入队

        // 队列不空，就继续向外一圈一圈扩展。
        while (!q.empty()) {
            Point cur = q.front();  // 取出队头
            q.pop();                // 队头出队

            // 第一次取出终点时，路径一定已经是最短的。
            if (cur == goal_) break;

            // 尝试四个方向。
            for (int d = 0; d < 4; ++d) {
                Point next{cur.r + DR[d], cur.c + DC[d]};

                // 越界、撞墙、或者已经访问过，都不能走。
                if (!isWalkable(next) || seen[next.r][next.c]) continue;

                seen[next.r][next.c] = true;   // 标记已发现
                parent[next.r][next.c] = cur;  // 记录前驱
                ++visitedCount_;               // 访问格子数加一
                q.push(next);                  // 新格子入队
            }
        }

        // 终点没被访问到，说明起点和终点不连通。
        if (!seen[goal_.r][goal_.c]) return {};

        // 从终点沿着 parent 一路倒推到起点。
        vector<Point> path;
        for (Point cur = goal_; cur != Point{-1, -1}; cur = parent[cur.r][cur.c]) {
            path.push_back(cur);
        }

        // 倒推得到的是 G -> ... -> P，反转后才是 P -> ... -> G。
        reverse(path.begin(), path.end());
        return path;
    }

    // DFS：深度优先搜索，返回它找到的第一条路径（不保证最短）。
    vector<Point> dfs() {
        visitedCount_ = 0;  // 重置访问计数

        // visited[r][c] 表示这个格子是否已经走过，防止绕圈。
        vector<vector<bool>> visited(rows_, vector<bool>(cols_, false));

        // path 保存当前递归栈上的路径。
        vector<Point> path;

        // 从起点开始递归搜索。
        dfsVisit(start_, visited, path);
        return path;
    }

    int visitedCount() const { return visitedCount_; }

private:
    // 判断一个格子是否在地图内，并且不是墙。
    bool isWalkable(const Point& p) const {
        return p.r >= 0 && p.r < rows_ &&
               p.c >= 0 && p.c < cols_ &&
               maze_[p.r][p.c] != '#';
    }

    // DFS 的递归函数：找到一条路就返回 true。
    bool dfsVisit(const Point& cur, vector<vector<bool>>& visited,
                  vector<Point>& path) {
        visited[cur.r][cur.c] = true;  // 标记当前格子已访问
        ++visitedCount_;               // 访问格子数加一
        path.push_back(cur);           // 把当前格子压入当前路径

        // 递归出口：走到终点。
        if (cur == goal_) return true;

        // 按“上、下、左、右”的顺序尝试每个邻居。
        for (int d = 0; d < 4; ++d) {
            Point next{cur.r + DR[d], cur.c + DC[d]};

            // 只走没越界、不是墙、且没访问过的格子。
            if (!isWalkable(next) || visited[next.r][next.c]) continue;

            // 如果从 next 出发能找到终点，当前路径就是答案的一部分。
            if (dfsVisit(next, visited, path)) return true;
        }

        // 四个方向都走不通：回溯，把当前格子从路径里删掉。
        path.pop_back();
        return false;
    }

    vector<string> maze_;   // 地图
    int rows_ = 0;          // 行数
    int cols_ = 0;          // 列数
    Point start_{-1, -1};   // 起点 P
    Point goal_{-1, -1};    // 终点 G
    int visitedCount_ = 0;  // 本次搜索访问了多少个格子
};

// 打印普通地图。
void printMaze(const vector<string>& maze) {
    for (const string& row : maze) {
        cout << row << '\n';
    }
}

// 打印带路径的地图：路径经过的豆子显示成 '*'。
void printMazeWithPath(const vector<string>& maze, const vector<Point>& path) {
    vector<string> display = maze;  // 复制一份，避免修改原地图

    for (const Point& p : path) {
        // 只把路径上的豆子改成 '*'，P 和 G 保持原样。
        if (display[p.r][p.c] == '.') display[p.r][p.c] = '*';
    }

    printMaze(display);
}

// 统计路径上经过了多少颗豆子。
int countDotsOnPath(const vector<string>& maze, const vector<Point>& path) {
    int count = 0;
    for (const Point& p : path) {
        if (maze[p.r][p.c] == '.') ++count;
    }
    return count;
}

// 统一打印一种算法的结果。
void printResult(const string& title, const vector<string>& maze,
                 const vector<Point>& path, int visitedCount) {
    cout << "\n=== " << title << " ===\n";

    if (path.empty()) {
        cout << "找不到从 P 到 G 的路径。\n";
        return;
    }

    // path 中包含起点，所以步数 = 格子数 - 1。
    cout << "路径长度：" << path.size() - 1 << " 步\n";
    cout << "搜索访问：" << visitedCount << " 个格子\n";
    cout << "路上吃掉：" << countDotsOnPath(maze, path) << " 颗豆子\n";
    cout << "路径图（* 表示走过的格子）：\n";
    printMazeWithPath(maze, path);
}

int main() {
    // 地图设计：
    // 上方有一条从 P 到 G 的直路；
    // 下方是一条很长的绕路，DFS 会先向下钻，因此会走远路。
    const vector<string> maze = {
        "###############",
        "#P...........G#",
        "#.###########.#",
        "#.#.........#.#",
        "#.#.#######.#.#",
        "#.#.#.....#.#.#",
        "#.#.#.###.#.#.#",
        "#.............#",
        "###############"
    };

    cout << "原始地图（P=吃豆人，G=目标，.=豆子，#=墙）：\n";
    printMaze(maze);

    // 先运行 BFS，并保存它访问的格子数。
    MazeSolver bfsSolver(maze);
    vector<Point> bfsPath = bfsSolver.bfs();
    int bfsVisited = bfsSolver.visitedCount();

    // 再运行 DFS，两个算法互不影响。
    MazeSolver dfsSolver(maze);
    vector<Point> dfsPath = dfsSolver.dfs();
    int dfsVisited = dfsSolver.visitedCount();

    // 分别打印两种算法的结果。
    printResult("BFS（广度优先搜索）", maze, bfsPath, bfsVisited);
    printResult("DFS（深度优先搜索）", maze, dfsPath, dfsVisited);

    // 最后做一个简单对比。
    cout << "\n=== 对比结论 ===\n";
    if (!bfsPath.empty() && !dfsPath.empty()) {
        int bfsSteps = static_cast<int>(bfsPath.size()) - 1;
        int dfsSteps = static_cast<int>(dfsPath.size()) - 1;
        cout << "BFS 走了 " << bfsSteps << " 步，DFS 走了 " << dfsSteps << " 步。\n";
        if (dfsSteps > bfsSteps) {
            cout << "DFS 比 BFS 多走了 " << dfsSteps - bfsSteps << " 步。\n";
        }
        cout << "BFS 在无权网格上保证最短路；DFS 只保证能找到一条路。\n";
        cout << "DFS 的具体路线受方向尝试顺序影响。\n";
    }

    return 0;
}
