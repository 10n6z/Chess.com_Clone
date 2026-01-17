/**
 * @file: Chess / King
 * @author: Long Pham
 * Student number: 153176768
 * UserID: bfn799
 * E-Mail: long.pham@tuni.fi
 * Feedback language (fi/en): en
 *
 */
#include "king.hh"

King::King(ChessColor col): ChessPiece(col, KING, "king") {}

set<Coord> King::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves; // Initiate a set that will contain allowed moves
    auto [row, col] = get_position(); // Get the current position of the piece

    // King can move one square in any direction
    // Check all eight surrounding squares
    for(int dr = -1;dr <= 1;dr++){
        for(int dc = -1;dc <= 1;dc ++){
            // Skip the current position
            if(dr == 0 && dc == 0){
                continue;
            }

            check_move(board, {row + dr, col + dc}, moves);
        }
    }
    return moves;
}

void King::check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const
{
    // Add the move, if the square is in bounds, it's empty or there is an enemy piece
    if (board.coord_in_bounds(dest))
    {
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        if (piece == nullptr || piece->get_color() != get_color())
        {
            moves.insert(dest);
        }
    }
}
