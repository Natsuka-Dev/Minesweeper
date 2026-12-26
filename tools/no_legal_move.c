# include "../all.h"

bool no_legal_move(t_game *game, t_color color) {
    for (int x = 0; x < 8; x++) {
        for (int y = 0; y < 8; y++) {
            if (game->board[x][y].type && game->board[x][y].color == color) {
                if (game->board[x][y].type == PAWN) {
                    if (display_pawn_info(game, (t_pos){x, y}))
                        return (false);
                }
                if (game->board[x][y].type == BISHOP) {
                    if (display_bishop_info(game, (t_pos){x, y}))
                        return (false);
                }
                if (game->board[x][y].type == KING) {
                    if (display_king_info(game, (t_pos){x, y}))
                        return (false);
                }
                if (game->board[x][y].type == KNIGHT) {
                    if (display_knight_info(game, (t_pos){x, y}))
                        return (false);
                }
                if (game->board[x][y].type == QUEEN) {
                    if (display_queen_info(game, (t_pos){x, y}))
                        return (false);
                }
                if (game->board[x][y].type == ROOK) {
                    if (display_rook_info(game, (t_pos){x, y}))
                        return (false);
                }
            }
        }
    }
    if (game->status == CHECK)
        game->status = CHECKMATE;
    else
        game->status = STALEMATE;
    return (true);
}
