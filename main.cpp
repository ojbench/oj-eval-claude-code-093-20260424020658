#include <iostream>
#include <vector>

using namespace std;

const int ROWS = 10;
const int COLS = 10;

// Directions: 0: UP, 1: RIGHT, 2: DOWN, 3: LEFT
int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

int main() {
    vector<vector<int>> grid(ROWS, vector<int>(COLS));
    int start_r = -1, start_c = -1;
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (!(cin >> grid[i][j])) break;
            if (grid[i][j] == 4) {
                start_r = i;
                start_c = j;
            }
        }
    }

    if (start_r == -1) return 0;

    int curr_r = start_r;
    int curr_c = start_c;
    int curr_dir = 0; // UP
    int score = 0;

    // visited[r][c][dir]
    vector<vector<vector<bool>>> visited(ROWS, vector<vector<bool>>(COLS, vector<bool>(4, false)));

    while (true) {
        if (visited[curr_r][curr_c][curr_dir]) {
            cout << "Silly Pacman" << endl;
            return 0;
        }
        visited[curr_r][curr_c][curr_dir] = true;

        // Try directions in priority: Right, Straight, Left, Back
        int next_r = -1, next_c = -1, next_dir = -1;
        int priorities[] = {1, 0, 3, 2}; // Relative to current_dir

        bool moved = false;
        for (int p : priorities) {
            int d = (curr_dir + p) % 4;
            int nr = curr_r + dr[d];
            int nc = curr_c + dc[d];

            // Check if nr, nc is a wall
            bool is_wall = false;
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS || grid[nr][nc] == 0) {
                is_wall = true;
            }

            if (!is_wall) {
                next_r = nr;
                next_c = nc;
                next_dir = d;
                moved = true;
                break;
            }
        }

        if (!moved) {
            // Should not happen as he can always go back unless surrounded by walls
            cout << score << endl;
            return 0;
        }

        curr_r = next_r;
        curr_c = next_c;
        curr_dir = next_dir;

        if (grid[curr_r][curr_c] == 2) {
            score += 2;
            grid[curr_r][curr_c] = 1; // Eat dot
            // Reset visited because map state changed
            for(int i=0; i<ROWS; ++i)
                for(int j=0; j<COLS; ++j)
                    for(int k=0; k<4; ++k)
                        visited[i][j][k] = false;
        } else if (grid[curr_r][curr_c] == 3) {
            score -= 500;
            cout << score << endl;
            return 0;
        }
    }

    return 0;
}
