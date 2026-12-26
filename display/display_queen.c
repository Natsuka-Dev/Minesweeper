#include <ncursesw/curses.h>

#include "../all.h"

int display_queen_info(t_game *game, t_pos pos) {
    int         row = game->selected.row;
    int         col = game->selected.col;
    const int   sign[2] = {1, -1};
    int         solutions = 0;

    if (pos.col >= 0) {
        row = pos.row;
        col = pos.col;
    }
    if (row < 0 || col < 0 || !(game->board[row][col].type == QUEEN)) // nothing selected
        return (solutions);
    attron(COLOR_PAIR(12 + !((row + col) & 1)));
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            for (int i = 1; i < 8; i++) { // diagonals
                t_game copy = *game;
                if (row + sign[a] * i > 7 || row + sign[a] * i < 0 || col + sign[b] * i > 7 || col + sign[b] * i < 0 || (game->board[row + sign[a] * i][col + sign[b] * i].type && game->board[row + sign[a] * i][col + sign[b] * i].color == game->turn))
                    break ;
                copy.board[row + sign[a] * i][col + sign[b] * i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
                copy.board[row + sign[a] * i][col + sign[b] * i].type = BISHOP;
                copy.board[row][col].type = NONE;
                if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && !game->board[row + sign[a] * i][col + sign[b] * i].type) {
                    solutions++;
                    mvaddnwstr((row + sign[a] * i) * 5 + 5, (col + sign[b] * i) * 13 + 7 + 6, CIRCLE, 1);
                }
                else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[row + sign[a] * i][col + sign[b] * i].type && game->board[row + sign[a] * i][col + sign[b] * i].color != game->turn) {
                    for (int k = 0; k < 5; k++)
                        mvchgat((row + sign[a] * i) * 5 + k + 3, (col + sign[b] * i) * 13 + 7, 13, A_BOLD, 17 - (((row + sign[a] * i) + (col + sign[b] * i)) & 1), NULL);
                    solutions++;
                    break ;
                }
                if (game->board[row + sign[a] * i][col + sign[b] * i].type) // a piece stops the diagonal
                    break ;
            }
        }
    }
    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
    for (int i = 1; i < 8; i++) { // going down
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (row + i > 7)
            break ;
        copy.board[row + i][col].type = QUEEN;
        copy.board[row + i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[row + i][col].type && game->board[row + i][col].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((row + i) * 5 + k + 3, (col) * 13 + 7, 13, A_BOLD, 17 - (((row + i) + (col)) & 1), NULL);
            solutions++;
            break ;
        }
        if (row + i > 7 || game->board[row + i][col].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1})) {
            mvaddnwstr((row + i) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
            solutions++;
        }
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going up
        attron(COLOR_PAIR(12 + !((row + col - i) & 1)));
        t_game  copy = *game;
        if (row - i < 0)
            break ;
        copy.board[row - i][col].type = QUEEN;
        copy.board[row - i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[row - i][col].type && game->board[row - i][col].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((row - i) * 5 + k + 3, (col) * 13 + 7, 13, A_BOLD, 17 - (((row - i) + (col)) & 1), NULL);
            solutions++;
            break ;
        }
        if (row - i < 0 || game->board[row - i][col].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1})) {
            mvaddnwstr((row - i) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
            solutions++;
        }
        attroff(COLOR_PAIR(12 + !((row + col - i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going right
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (col + i > 7)
            break ;
        copy.board[row][col + i].type = QUEEN;
        copy.board[row][col + i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[row][col + i].type && game->board[row][col + i].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((row) * 5 + k + 3, (col + i) * 13 + 7, 13, A_BOLD, 17 - (((row) + (col + i)) & 1), NULL);
            solutions++;
            break ;
        }
        if (game->board[row][col + i].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1})) {
            mvaddnwstr((row) * 5 + 5, (col + i) * 13 + 7 + 6, CIRCLE, 1);
            solutions++;
        }
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going left
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (col - i < 0)
            break ;
        copy.board[row][col - i].type = QUEEN;
        copy.board[row][col - i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[row][col - i].type && game->board[row][col - i].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((row) * 5 + k + 3, (col - i) * 13 + 7, 13, A_BOLD, 17 - (((row) + (col - i)) & 1), NULL);
            solutions++;    
            break ;
        }
        if (game->board[row][col - i].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1})) {
            mvaddnwstr((row) * 5 + 5, (col - i) * 13 + 7 + 6, CIRCLE, 1);
            solutions++;
        }
        attroff(COLOR_PAIR(12 + !((row + col - i) & 1)));
    }
    return (solutions);
}
