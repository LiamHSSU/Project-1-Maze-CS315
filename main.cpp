#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;
// directional rows
struct Dir {
    int dRow;
    int dCol;
};

vector<Dir> directions = {
        {-1, 0}, // up
        {+1, 0}, // down
        {0, -1}, // left
        {0, +1}  // right
};
// class for defining the data structure of the maze itself
class Maze {
private:
    vector<int> grid;
    vector<bool> visited;
    vector<int> parent;
    vector<bool> onPath;
    int numRows, numCols;
    int start = -1;
    int end = -1;

public:
    Maze() {
        numRows = 0;
        numCols = 0;
    }

    bool loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file) {
            cerr << "Failed to open file.\n";
            return false;
        }

        string line;
        numCols = -1;

        while (getline(file, line)) {
            if (numCols == -1) {
                numCols = line.size();
            } else if (line.size() != numCols) {
                cerr << "Inconsistent row lengths in maze input.\n";
                return false;
            }

            for (char ch : line) {
                if (ch != '0' && ch != '1') {
                    cerr << "Invalid character in maze. Only '0' and '1' allowed.\n";
                    return false;
                }
                grid.push_back(ch - '0');
            }
        }

        numRows = grid.size() / numCols;
        visited.resize(grid.size(), false);
        parent.resize(grid.size(), -1);
        onPath.resize(grid.size(), false);

        return findOpenings();
    }

    void printMaze() const {
        for (int i = 0; i < numRows * numCols; ++i) {
            if (grid[i] == 1) {
                cout << '1';
            } else if (onPath[i]) {
                cout << ' ';
            } else {
                cout << '0';
            }

            if ((i + 1) % numCols == 0) {
                cout << '\n';
            }
        }
    }

    bool solve() {
        if (start == -1 || end == -1) {
            cerr << "Maze must have only two openings on the boundary.\n";
            return false;
        }

        vector<int> stack;
        stack.push_back(start);
        visited[start] = true;

        while (!stack.empty()) {
            int current = stack.back();

            if (current == end) {
                reconstructPath();
                return true;
            }

            int row, col;
            getRowCol(current, row, col);
            bool moved = false;
            // if else then operation
            for (const Dir& dir : directions) {
                int newRow = row + dir.dRow;
                int newCol = col + dir.dCol;

                if (isInBounds(newRow, newCol)) {
                    int neighbor = getIndex(newRow, newCol);
                    if (grid[neighbor] == 0 && !visited[neighbor]) {
                        visited[neighbor] = true;
                        parent[neighbor] = current;
                        stack.push_back(neighbor);
                        moved = true;
                        break;
                    }
                }
            }

            if (!moved) {
                stack.pop_back();
            }
        }

        cout << "No possible solutions.\n";
        return false;
    }

private:
    int getIndex(int row, int col) const {
        return row * numCols + col;
    }

    void getRowCol(int index, int& row, int& col) const {
        row = index / numCols;
        col = index % numCols;
    }

    bool isInBounds(int row, int col) const {
        return row >= 0 && row < numRows && col >= 0 && col < numCols;
    }

    bool isBoundary(int row, int col) const {
        return row == 0 || col == 0 || row == numRows - 1 || col == numCols - 1;
    }
    //
    bool findOpenings() {
        for (int r = 0; r < numRows; ++r) {
            for (int c = 0; c < numCols; ++c) {
                int idx = getIndex(r, c);
                if (grid[idx] == 0 && isBoundary(r, c)) {
                    if (start == -1) {
                        start = idx;
                    } else if (end == -1) {
                        end = idx;
                    } else {
                        cerr << "WRONG AMOUNT OF OPENINGS\n";
                        return false;
                    }
                }
            }
        }

        if (start == -1 || end == -1) {
            cerr << "Maze must have exactly 2 boundary openings.\n";
            return false;
        }

        return true;
    }

    void reconstructPath() {
        int at = end;
        while (at != -1) {
            onPath[at] = true;
            at = parent[at];
        }
    }
};
// had AI help with this since I'm a little unfamiliar with it
int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: ./a.out <inputfile.txt>\n";
        return 1;
    }

    Maze maze;

    if (!maze.loadFromFile(argv[1])) {
        return 1;
    }

    if (maze.solve()) {
        maze.printMaze();
    }

    return 0;
}
