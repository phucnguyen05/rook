#include <bits/stdc++.h>
using namespace std;

class FriendlyRooks {
public:
    int getMinFriendlyColoring(vector<string> board) {
        int R = board.size();
        if (R == 0) return 0;
        int C = board[0].size();
        vector<vector<int>> row_to_cols(R);
        vector<vector<int>> col_to_rows(C);
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (board[i][j] == 'R') {
                    row_to_cols[i].push_back(j);
                    col_to_rows[j].push_back(i);
                }
            }
        }
        vector<bool> vis_row(R, false);
        vector<bool> vis_col(C, false);
        int comp = 0;
        for (int r = 0; r < R; r++) {
            if (!row_to_cols[r].empty() && !vis_row[r]) {
                comp++;
                queue<int> rowq, colq;
                rowq.push(r);
                vis_row[r] = true;
                while (!rowq.empty() || !colq.empty()) {
                    if (!rowq.empty()) {
                        int cr = rowq.front(); rowq.pop();
                        for (int cc : row_to_cols[cr]) {
                            if (!vis_col[cc]) {
                                vis_col[cc] = true;
                                colq.push(cc);
                            }
                        }
                    }
                    if (!colq.empty()) {
                        int cc = colq.front(); colq.pop();
                        for (int cr : col_to_rows[cc]) {
                            if (!vis_row[cr]) {
                                vis_row[cr] = true;
                                rowq.push(cr);
                            }
                        }
                    }
                }
            }
        }
        return comp;
    }
};