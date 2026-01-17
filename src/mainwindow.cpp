/**
 * @file: Chess / MainWindow
 * @author: Long Pham
 * Student number: 153176768
 * UserID: bfn799
 * E-Mail: long.pham@tuni.fi
 * Feedback language (fi/en): en
 */

#include "mainwindow.hh"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
{
    // Initialize UI components
    initiateUI();

    // Start a new game with white going first
    resetGame();
}

MainWindow::~MainWindow()
{
    // Clear UI elements
    for(auto& row : board_){
        for(auto& square : row){
            delete square;
        }
    }

    delete infoLabel_;
    delete resetButton_;
    delete quitButton_;
    delete boardLayout_;
    delete mainLayout_;
    delete centralWidget_;
}

void MainWindow::resetGame()
{
    // Start a new game with white going first
    chess_.start_game(WHITE);

    // Reset selection
    selectedPiece_ = nullptr;
    allowedMoves_.clear();

    // Update the board
    updateBoard();
}

void MainWindow::quitGame()
{
    QApplication::quit();
}

void MainWindow::handleSquareClicks(int row, int col)
{
    ChessBoard board = chess_.get_board();
    shared_ptr<ChessPiece> clickedPiece = board.get_piece_at(row, col);

    // If the game is over, do nothing
    if (chess_.get_game_state() != IN_PROGRESS) {
        return;
    }

    // If a piece is already selected
    if (selectedPiece_) {
        // Check if the clicked square is in the allowed moves
        Coord dest = {row, col};
        if (allowedMoves_.find(dest) != allowedMoves_.end()) {
            // Make the move
            if (chess_.make_move(selectedPiece_, dest)) {
                // Move was successful
                selectedPiece_ = nullptr;
                allowedMoves_.clear();
                updateBoard();
            }
        } else if (clickedPiece && clickedPiece->get_color()
                                       == chess_.get_current_turn()) {
            // User clicked on another of their pieces, select it instead
            selectedPiece_ = clickedPiece;
            allowedMoves_ = selectedPiece_->get_allowed_moves(board);
            updateBoard();
        } else {
            // User clicked elsewhere, deselect
            selectedPiece_ = nullptr;
            allowedMoves_.clear();
            updateBoard();
        }
    } else if (clickedPiece && clickedPiece->get_color()
                                   == chess_.get_current_turn()) {
        // Select the clicked piece if it belongs to the current player
        selectedPiece_ = clickedPiece;
        allowedMoves_ = selectedPiece_->get_allowed_moves(board);
        updateBoard();
    }
}

void MainWindow::initiateUI()
{
    // Set up central widget
    centralWidget_ = new QWidget(this);
    setCentralWidget(centralWidget_);

    // Create main layout
    mainLayout_ = new QGridLayout(centralWidget_);

    // Create chess board layout (8x8 grid)
    boardLayout_ = new QGridLayout();
    boardLayout_->setSpacing(0);

    // Create squares for the chess board
    board_.resize(BOARD_SIZE, std::vector<QPushButton*>(BOARD_SIZE));

    // Initialize basic features of chessboard squares
    // For each square on the board,
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            // Initialize the square as a new push button
            QPushButton *square = new QPushButton();
            square->setFixedSize(60, 60);
            square->setStyleSheet("QPushButton { border: none; }");
            // Use a lambda to connect the clicked signal with the row and column information
            connect(square, &QPushButton::clicked, this, [this, row, col]() {
                handleSquareClicks(row, col);
            });

            boardLayout_->addWidget(square, BOARD_SIZE - 1 - row, col); // Invert rows for proper chess orientation
            board_[row][col] = square;

        }
    }

    // Create info label
    infoLabel_ = new QLabel("New game started. White's turn.");
    infoLabel_->setAlignment(Qt::AlignCenter);
    infoLabel_->setStyleSheet("QLabel { font-size: 16pt; }");
    infoLabel_->setMinimumHeight(LABEL_HEIGHT);

    // Create buttons
    resetButton_ = new QPushButton("Restart");
    resetButton_->setStyleSheet("QPushButton { font-size: 16pt; }");
    resetButton_->setMinimumHeight(BUTTONS_HEIGHT);
    connect(resetButton_, &QPushButton::clicked, this, &MainWindow::resetGame);

    quitButton_ = new QPushButton("Quit");
    quitButton_->setStyleSheet("QPushButton { font-size: 16pt; }");
    quitButton_->setMinimumHeight(BUTTONS_HEIGHT);
    connect(quitButton_, &QPushButton::clicked, this, &MainWindow::quitGame);

    // Set up button layout
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(resetButton_);
    buttonLayout->addWidget(quitButton_);

    // Add all elements to main layout
    mainLayout_->addLayout(boardLayout_, 0, 0);
    mainLayout_->addWidget(infoLabel_, 1, 0);
    mainLayout_->addLayout(buttonLayout, 2, 0);

    // Set main window properties
    setWindowTitle("Chess Game");
    setMinimumSize(WINDOW_HEIGHT, WINDOW_WIDTH);

}

void MainWindow::updateBoard()
{
    ChessBoard board = chess_.get_board();

    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            QPushButton *square = board_[row][col];

            // Determine square color
            ChessColor squareColor = setSquareColor(row, col);
            QString squareColorStr = (squareColor == WHITE) ? "wt" : "bl";

            // Get piece at this location
            shared_ptr<ChessPiece> piece = board.get_piece_at(row, col);

            QPixmap pixmap;
            if (piece) {
                // Load piece image
                QString pieceColorStr = (piece->get_color() == WHITE) ? "wt" : "bl";
                QString imagePath = QString(":pieces/%1-%2-on-%3.png")
                                        .arg(pieceColorStr)
                                        .arg(QString::fromStdString(piece->get_name()))
                                        .arg(squareColorStr);
                pixmap.load(imagePath);
            } else {
                // Load empty square image
                pixmap.load(QString(":pieces/empty-%1.png").arg(squareColorStr));
            }

            // Set the image as the button's icon
            square->setIcon(pixmap);
            square->setIconSize(QSize(58, 58));

            // Reset button style to default (no highlight)
            square->setStyleSheet("QPushButton { border: none; }");
        }
    }

    // Highlight selected piece and allowed moves
    highlightAllowedMoves();

    // Update info text
    updateInfoText();
}

void MainWindow::updateInfoText()
{
    GameState state = chess_.get_game_state();

    if(state == IN_PROGRESS){
        ChessColor currentTurn = chess_.get_current_turn();
        infoLabel_->setText(
            (currentTurn == WHITE) ? "White's turn" : "Black's turn");
    }else if(state == WHITE_WIN){
        infoLabel_->setText("White won!");
    }else if(state == BLACK_WIN){
        infoLabel_->setText("Black won!");
    }
}

void MainWindow::highlightAllowedMoves()
{
    if(!selectedPiece_){
        return;
    }

    // Highlight the selected piece
    Coord selectedPos = selectedPiece_->get_position();
    board_[selectedPos.row][selectedPos.col]->setStyleSheet(
        "QPushButton { border: 3px solid yellow; }");

    // Highlight allowed moves
    for (const Coord &move : allowedMoves_) {
        board_[move.row][move.col]->setStyleSheet(
            "QPushButton { border: 3px solid red; }");
    }
}

void MainWindow::clearHighlights()
{
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            board_[row][col]->setStyleSheet(
                "QPushButton { border: none; }");
        }
    }
}

ChessColor MainWindow::setSquareColor(int row, int col) const
{
    // Chess board has alternating colors
    // If row + col is even, the square is white, otherwise it's black
    return ((row + col) % 2 == 0) ? WHITE : BLACK;
}
