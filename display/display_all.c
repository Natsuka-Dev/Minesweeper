#include <ncursesw/curses.h>

#include "../all.h"

void display_pieces(t_game *game) {
    unsigned int    count = 0;
    unsigned int    x = 0;
    unsigned int    y = 0;

    for (int k = 0; k < 8; k++) { /* All of the pieces */
        for (int i = 0; i < 8; i++) {
            for (int z = 0; z < 5; z++) {
                y = k * 5 + z + 3;
                x = i * 13 + 7;
                int pair = (!(count & 1)) + 1;
                if (k == game->selected.row && i == game->selected.col)
                    pair += 9;
                attron(COLOR_PAIR(pair) | A_BOLD);
                mvaddnwstr(y, x, drawings[game->board[k][i].color][game->board[k][i].type][z], 13);
                attroff(COLOR_PAIR(pair) | A_BOLD);
            }
            count++;
        }
        count++;
    }
}

void board_display(t_game *game, wint_t key) {
    selected(game, key);
    move_all_pieces(game, key);
    is_check(game, game->turn, (t_pos){-1, -1}); // status = CHECK or ONGOING for the side to move
    no_legal_move(game, game->turn); // turns it into CHECKMATE or STALEMATE (its drawings are erased by display_pieces)
    display_pieces(game);
    display_pawn_info(game, (t_pos){-1, -1});
    display_rook_info(game, (t_pos){-1, -1});
    display_bishop_info(game, (t_pos){-1, -1});
    display_queen_info(game, (t_pos){-1, -1});
    display_knight_info(game, (t_pos){-1, -1});
    display_king_info(game, (t_pos){-1, -1});
    move_cursor(game, key);
    display_menu(game);
    if (game->status == CHECKMATE) // after display_menu, which would erase it
        mvprintw(16, 120, "CHECKMATE: %s wins, press 'Q' to quit", (game->turn == C_WHITE) ? "BLACK" : "WHITE");
    else if (game->status == STALEMATE)
        mvprintw(16, 120, "STALEMATE: draw, press 'Q' to quit");
    refresh();
}
