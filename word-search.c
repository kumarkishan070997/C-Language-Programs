#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define ROWS 3
#define COLS 4

// Function declarations
bool exist(char board[ROWS][COLS], char *word);
bool dfs(char board[ROWS][COLS], int i, int j, char *word, int index, bool visited[ROWS][COLS]);

int main() {
    char board[ROWS][COLS] = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };

    char word[] = "ABCCED"; // try "SEE" or "ABCB"

    if (exist(board, word))
        printf("Word '%s' exists in the board.\n", word);
    else
        printf("Word '%s' does NOT exist in the board.\n", word);

    return 0;
}

// Main function to check if word exists
bool exist(char board[ROWS][COLS], char *word) {
    bool visited[ROWS][COLS] = { false };
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (dfs(board, i, j, word, 0, visited))
                return true;
        }
    }
    return false;
}

// Depth-first search recursive helper
bool dfs(char board[ROWS][COLS], int i, int j, char *word, int index, bool visited[ROWS][COLS]) {
    if (word[index] == '\0') // all characters matched
        return true;

    if (i < 0 || i >= ROWS || j < 0 || j >= COLS)
        return false;

    if (board[i][j] != word[index] || visited[i][j])
        return false;

    visited[i][j] = true;

    bool found =
        dfs(board, i + 1, j, word, index + 1, visited) ||
        dfs(board, i - 1, j, word, index + 1, visited) ||
        dfs(board, i, j + 1, word, index + 1, visited) ||
        dfs(board, i, j - 1, word, index + 1, visited);

    visited[i][j] = false;
    return found;
}
