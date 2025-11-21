#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
    Point(int x, int y) : x(x), y(y) {}
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class MazeSolver {
private:
    vector<vector<int>> maze;
    Point start, exit;
    int n, m;
    
public:
    MazeSolver(const vector<vector<int>>& maze, Point start, Point exit) 
        : maze(maze), start(start), exit(exit) {
        n = maze.size();
        m = maze[0].size();
    }
    
    // BFS для кратчайшего пути
    vector<Point> solveBFS() {
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        vector<vector<Point>> parent(n, vector<Point>(m, Point(-1, -1)));
        queue<Point> q;
        
        q.push(start);
        visited[start.x][start.y] = true;
        
        vector<Point> directions = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        
        while (!q.empty()) {
            Point curr = q.front(); q.pop();
            
            if (curr == exit) {
                return reconstructPath(parent);
            }
            
            for (auto& dir : directions) {
                Point next(curr.x + dir.x, curr.y + dir.y);
                if (isValid(next) && !visited[next.x][next.y]) {
                    visited[next.x][next.y] = true;
                    parent[next.x][next.y] = curr;
                    q.push(next);
                }
            }
        }
        return {};
    }
    
    // DFS для любого пути
    vector<Point> solveDFS() {
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        vector<vector<Point>> parent(n, vector<Point>(m, Point(-1, -1)));
        stack<Point> s;
        
        s.push(start);
        visited[start.x][start.y] = true;
        
        vector<Point> directions = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        
        while (!s.empty()) {
            Point curr = s.top(); s.pop();
            
            if (curr == exit) {
                return reconstructPath(parent);
            }
            
            for (auto& dir : directions) {
                Point next(curr.x + dir.x, curr.y + dir.y);
                if (isValid(next) && !visited[next.x][next.y]) {
                    visited[next.x][next.y] = true;
                    parent[next.x][next.y] = curr;
                    s.push(next);
                }
            }
        }
        return {};
    }
    
private:
    bool isValid(const Point& p) {
        return p.x >= 0 && p.x < n && p.y >= 0 && p.y < m && maze[p.x][p.y] == 1;
    }
    
    vector<Point> reconstructPath(vector<vector<Point>>& parent) {
        vector<Point> path;
        Point curr = exit;
        
        while (!(curr == start)) {
            path.push_back(curr);
            curr = parent[curr.x][curr.y];
        }
        path.push_back(start);
        reverse(path.begin(), path.end());
        return path;
    }
};

// Быстрые тесты
void runQuickTest() {
    cout << "БЫСТРЫЕ ТЕСТЫ ЛАБИРИНТА\n";
    cout << "=======================\n\n";
    
    // Тест 1: Простой лабиринт
    vector<vector<int>> maze1 = {
        {1,0,1,1},
        {1,0,1,1}, 
        {1,1,1,1},
        {0,0,1,1}
    };
    
    MazeSolver solver1(maze1, Point(0,0), Point(3,3));
    
    auto bfsPath = solver1.solveBFS();
    auto dfsPath = solver1.solveDFS();
    
    cout << "ТЕСТ 1: Простой лабиринт 4x4\n";
    cout << "BFS путь: " << bfsPath.size() << " шагов\n";
    cout << "DFS путь: " << dfsPath.size() << " шагов\n";
    cout << "BFS нашел кратчайший путь: " << (bfsPath.size() <= dfsPath.size() ? "ДА" : "НЕТ") << "\n\n";
    
    // Тест 2: Лабиринт с обходом
    vector<vector<int>> maze2 = {
        {1,1,1,0,1},
        {0,0,1,0,1},
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,1,1,1,1}
    };
    
    MazeSolver solver2(maze2, Point(0,0), Point(4,4));
    
    bfsPath = solver2.solveBFS();
    dfsPath = solver2.solveDFS();
    
    cout << "ТЕСТ 2: Лабиринт с обходом 5x5\n";
    cout << "BFS путь: " << bfsPath.size() << " шагов\n";
    cout << "DFS путь: " << dfsPath.size() << " шагов\n";
    cout << "BFS нашел кратчайший путь: " << (bfsPath.size() <= dfsPath.size() ? "ДА" : "НЕТ") << "\n\n";
    
    // Тест 3: Комплексный лабиринт
    vector<vector<int>> maze3 = {
        {1,0,1,1,1},
        {1,0,1,0,1},
        {1,1,1,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1}
    };
    
    MazeSolver solver3(maze3, Point(0,0), Point(4,4));
    
    bfsPath = solver3.solveBFS();
    dfsPath = solver3.solveDFS();
    
    cout << "ТЕСТ 3: Комплексный лабиринт 5x5\n";
    cout << "BFS путь: " << bfsPath.size() << " шагов\n";
    cout << "DFS путь: " << dfsPath.size() << " шагов\n";
    cout << "BFS нашел кратчайший путь: " << (bfsPath.size() <= dfsPath.size() ? "ДА" : "НЕТ") << "\n";
}

int main() {
    runQuickTest();
    return 0;
}

// Сравнительная таблица:
// Критерий	BFS	DFS
// Кратчайший путь	✓ Гарантирует	✗ Не гарантирует
// Скорость (выход близко)	Медленнее	Быстрее
// Скорость (выход далеко)	Быстрее	Медленнее
// Память	O(n²)	O(n)
// Тупики	Эффективно обходит	Может зацикливаться
