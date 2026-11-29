#include <vector>
#include <utility>

using namespace std;

class Solution {
private:
    int rows[9] = {0};
    int cols[9] = {0};
    int boxes[9] = {0};
    vector<pair<int, int>> emptyCells;

    inline int getBoxIndex(int r, int c) {
        return (r / 3) * 3 + (c / 3);
    }

    bool backtrack(vector<vector<char>>& board, int idx) {
        // Base case: all empty cells have been filled
        if (idx == emptyCells.size()) {
            return true;
        }

        int r = emptyCells[idx].first;
        int c = emptyCells[idx].second;
        int b = getBoxIndex(r, c);

        // Combined mask of digits already used in the row, column, and 3x3 box
        int used = rows[r] | cols[c] | boxes[b];

        for (int num = 1; num <= 9; ++num) {
            int bit = 1 << num;
            
            // Check if 'num' is available
            if (!(used & bit)) {
                // Place digit and update bitmasks
                board[r][c] = num + '0';
                rows[r] |= bit;
                cols[c] |= bit;
                boxes[b] |= bit;

                // Recurse to the next empty cell
                if (backtrack(board, idx + 1)) {
                    return true;
                }

                // Backtrack: undo the placement
                board[r][c] = '.';
                rows[r] &= ~bit;
                cols[c] &= ~bit;
                boxes[b] &= ~bit;
            }
        }

        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        // Initialize bitmasks with pre-filled numbers and record empty cells
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') {
                    emptyCells.push_back({r, c});
                } else {
                    int bit = 1 << (board[r][c] - '0');
                    rows[r] |= bit;
                    cols[c] |= bit;
                    boxes[getBoxIndex(r, c)] |= bit;
                }
            }
        }

        backtrack(board, 0);
    }
};