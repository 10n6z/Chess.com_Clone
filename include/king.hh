/**
 * @file: Chess / King
 * @author: Long Pham
 * Student number: 153176768
 * UserID: bfn799
 * E-Mail: long.pham@tuni.fi
 * Feedback language (fi/en): en
 *
 * For this class, beside the template, a check_move function
 * is added to verify the movement's validity.
 */

#ifndef KING_HH
#define KING_HH

#include "chesspiece.hh"

/**
 * @brief The King class
 * The king moves one square in any direction, horizontally, vertically, or diagonally.
 */
class King : public ChessPiece
{
public:
    King(ChessColor col);
    virtual ~King() = default;

    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

private:
    /**
     * @brief check_move Check and add a move if it is valid
     * @param board The current state of the chess board
     * @param dest The destination of the move
     * @param moves The set of current moves to add to
     * @return true if the (valid) move is added succesfully, and false otherwise
     */
    void check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const;
};

#endif // KING_HH
