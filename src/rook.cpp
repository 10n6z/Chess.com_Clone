/**
 * @file: Chess / Rook
 * @author: Long Pham
 * Student number: 153176768
 * UserID: bfn799
 * E-Mail: long.pham@tuni.fi
 * Feedback language (fi/en): en
 *
 */
#include "rook.hh"

Rook::Rook(ChessColor col): ChessPiece(col, ROOK, "rook") {}

set<Coord> Rook::get_allowed_moves(ChessBoard const& board) const
{
    set<Coord> moves; // Initiate a set that will contain allowed moves
    auto [row, col] = get_position(); // Get the current position of the piece

    // Check horizontal and vertical moves in all four directions
    const int directions[4][2] = {
        {0, 1},    // Right
        {0, -1},   // Left
        {1, 0},    // Down
        {-1, 0}    // Up
    };

    for (const auto& dir : directions) {
        int dr = dir[0];
        int dc = dir[1];

        // Check squares along this horizontal and vertical until we hit a piece or the edge of the board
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

