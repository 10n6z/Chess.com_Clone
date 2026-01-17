/**
 * @file: Chess / Bishop
 * @author: Long Pham
 * Student number: 153176768
 * UserID: bfn799
 * E-Mail: long.pham@tuni.fi
 * Feedback language (fi/en): en
 *
 */

#include "bishop.hh"

Bishop::Bishop(ChessColor col): ChessPiece(col, BISHOP, "bishop") {}

set<Coord> Bishop::get_allowed_moves(ChessBoard const& board) const
{
    set<Coord> moves; // Initiate a set that will contain allowed moves
    auto [row, col] = get_position(); // Get the current position of the piece

    // Check diagonal moves in all four directions
    const int directions[4][2] = {
        {1, 1}, // Down-right
        {1, -1}, // Down-left
        {-1, 1}, // Up-right
        {-1, -1} // Up-left
    };

    for (const auto& dir : directions) {
        int dr = dir[0];
        int dc = dir[1];

        // Check squares along this diagonal until hitting a piece or the edge of the board
        for (int i = 1; i < BOARD_SIZE; ++i) {
            Coord dest = {row + i * dr, col + i * dc};

            // Stop if going off the board
            if (!board.coord_in_bounds(dest)) {
                break;
            }

            // Check if there any piece at this position
            shared_ptr<ChessPiece> piece = board.get_piece_at(dest);

            if (piece == nullptr) {
                // Empty square, can move here
                moves.insert(dest);
            } else {
                // Hit a piece
                if (piece->get_color() != get_color()) {
                    // Hit an enemy piece, can capture it
                    moves.insert(dest);
                }
                // Can't move any further in this direction
                break;
            }
        }
    }

    return moves;
}

