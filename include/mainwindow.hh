/**
 * @file: Chess / MainWindow
 * @author: Long Pham
 * Student number: 153176768
 * UserID: bfn799
 * E-Mail: long.pham@tuni.fi
 * Feedback language (fi/en): en
 */

#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QPixmap>
#include <QWidget>

#include "chess.hh"

/**
 * @brief The MainWindow class
 * This class implements the graphical user interface for the chess game.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    /**
     * @brief MainWindow Constructor
     * @param parent The parent widget
     */
    explicit MainWindow(QWidget *parent = nullptr);

    /**
     * @brief ~MainWindow Destructor
     */
    ~MainWindow();

private slots:
    /**
     * @brief resetGame Resets the game state and starts a new game
     */
    void resetGame();

    /**
     * @brief quitGame Closes the application
     */
    void quitGame();

    /**
     * @brief handleSquareClicks Handler for when a chess square is clicked
     * @param row The row of the clicked square
     * @param col The column of the clicked square
     */
    void handleSquareClicks(int row, int col);

private:

    // Size of the main window
    const int WINDOW_HEIGHT = 500;
    const int WINDOW_WIDTH = 600;
    // Size of the squares of the chessboard
    const int SQUARE_SIZE = 60;
    // Info text label size
    const int LABEL_HEIGHT = 60;
    // Buttons size
    const int BUTTONS_HEIGHT = 60;

    // _____ SETUP FUNCTIONS _____

    /**
     * @brief initiateUI Initializes the user interface
     */
    void initiateUI();

    /**
     * @brief updateBoard Updates the visual representation of the board
     */
    void updateBoard();

    /**
     * @brief updateInfoText Updates the info text based on the game state
     */
    void updateInfoText();

    /**
     * @brief highlightAllowedMoves Highlights the allowed moves for the selected piece
     */
    void highlightAllowedMoves();

    /**
     * @brief clearHighlights Clears all highlighted squares
     */
    void clearHighlights();

    /**
     * @brief setSquareColor Gets the color of a square based on its coordinates
     * @param row The row of the square
     * @param col The column of the square
     * @return The color of the square (WHITE or BLACK)
     */
    ChessColor setSquareColor(int row, int col) const;

    // _____ GAME LOGIC _____
    Chess chess_;

    // UI elements
    QWidget *centralWidget_;
    QGridLayout *boardLayout_;
    QGridLayout *mainLayout_;
    QLabel *infoLabel_;
    QPushButton *resetButton_;
    QPushButton *quitButton_;

    // Store the board squares as buttons
    std::vector<std::vector<QPushButton*>> board_;

    // Currently selected piece
    shared_ptr<ChessPiece> selectedPiece_;
    set<Coord> allowedMoves_;

};

#endif // MAINWINDOW_HH
