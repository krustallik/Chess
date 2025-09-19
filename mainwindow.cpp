#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "figureStates.h"
#include "position.h"
#include <QGridLayout>
#include <QString>
#include <QIcon>
#include <QMessageBox>
#include <QInputDialog>
#include <algorithm> // Для std::find

// Конструктор MainWindow
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , board()
    , isWhiteTurn(true)
    , vsBot(false)
{
    ui->setupUi(this);

    // Створення основного макета
    QVBoxLayout *mainLayout = new QVBoxLayout;

    // Додавання кнопок "Resign" і "Restart"
    resignButton = new QPushButton("Resign", this);
    restartButton = new QPushButton("Restart", this);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(resignButton);
    buttonLayout->addWidget(restartButton);

    // Підключення кнопок до відповідних слотів
    connect(resignButton, &QPushButton::clicked, this, &MainWindow::on_resignButton_clicked);
    connect(restartButton, &QPushButton::clicked, this, &MainWindow::on_restartButton_clicked);

    // Створення дошки
    boardLayout = new QVBoxLayout();
    setupBoard(board);

    // Додавання елементів до основного макета
    mainLayout->addLayout(buttonLayout);
    mainLayout->addLayout(boardLayout);

    // Створення центрального віджета
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
}

// Налаштування шахової дошки
void MainWindow::setupBoard(const Board& board) {
    QGridLayout *gridLayout = new QGridLayout;

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            // Створення кнопок для кожної клітинки дошки
            buttons[i][j] = new QPushButton(this);
            buttons[i][j]->setFixedSize(60, 60);

            // Встановлення кольору клітинок
            if ((i + j) % 2 == 0) {
                buttons[i][j]->setStyleSheet("background-color: #FFFFFF; border: none;");
            } else {
                buttons[i][j]->setStyleSheet("background-color: #808080; border: none;");
            }

            // Встановлення іконок для фігур
            FigureState state = board.getState(Position(i, j));
            if (state != EMPTY) {
                QString iconPath = QString::fromStdString(":/" + getStateString(state)) + ".png";
                buttons[i][j]->setIcon(QIcon(iconPath));
                buttons[i][j]->setIconSize(QSize(50, 50));
            }

            // Підключення обробника подій кліків на клітинках
            connect(buttons[i][j], &QPushButton::clicked, this, [this, i, j]() { onCellClicked(i, j); });

            // Додавання кнопок до сітки
            gridLayout->addWidget(buttons[i][j], i, j);
        }
    }

    // Створення віджета дошки та додавання його до макета
    QWidget *boardWidget = new QWidget(this);
    boardWidget->setLayout(gridLayout);
    boardLayout->addWidget(boardWidget);
}

// Деструктор MainWindow
MainWindow::~MainWindow() {
    delete ui;
}

// Обробка натискання кнопки "Resign"
void MainWindow::on_resignButton_clicked() {
    QString winner = isWhiteTurn ? "Black" : "White";
    QMessageBox::information(this, "Resign", winner + " wins by resignation!");
    close();
}

// Обробка натискання кнопки "Restart"
void MainWindow::on_restartButton_clicked() {
    // Скидання дошки та початок нової гри
    board = Board();  // Створення нової дошки
    isWhiteTurn = true;  // Білий хід першим

    // Очистка старої дошки
    QLayoutItem* item;
    while ((item = boardLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    // Налаштування нової дошки
    setupBoard(board);
    updateBoardView(board);
}

// Встановлення режиму гри (проти бота чи гравця)
void MainWindow::setVsBot(bool vsBot) {
    this->vsBot = vsBot;  // Встановлюємо режим гри
}

// Встановлення сторони гравця (білий чи чорний)
void MainWindow::setPlayerSide(bool isWhite) {
    playerIsWhite = isWhite;
    isWhiteTurn = isWhite;
}

// Обробка кліку на клітинку дошки
void MainWindow::onCellClicked(int row, int col) {
    if (selectedRow == -1 && selectedCol == -1) {
        FigureState state = board.getState(Position(row, col));
        if ((isWhiteTurn && isWhitePiece(state)) || (!isWhiteTurn && isBlackPiece(state))) {
            selectedRow = row;
            selectedCol = col;
            highlightMoves(row, col);
        }
    } else {
        Position clickedPos(row, col);
        auto it = std::find(highlightedCells.begin(), highlightedCells.end(), clickedPos);
        if (it != highlightedCells.end()) {
            // Форматування ходу у вигляді рядка
            QString move = QString("%1%2%3%4")
                               .arg(QChar('a' + selectedCol))
                               .arg(8 - selectedRow)
                               .arg(QChar('a' + col))
                               .arg(8 - row);
            handleMove(move);
            selectedRow = -1;
            selectedCol = -1;
            clearHighlights();

            // Викликаємо хід бота лише якщо граємо проти бота
            if (vsBot && isWhiteTurn != playerIsWhite && stockfish) {
                QString fen = QString::fromStdString(getFEN());
                QString bestMove = stockfish->getBestMove(fen);
                if (!bestMove.isEmpty()) {
                    performMove(bestMove);
                }
            }
        } else {
            // Очистити вибір, якщо натиснуто на недійсну клітку
            selectedRow = -1;
            selectedCol = -1;
            clearHighlights();
        }
    }
}

// Очистка виділень на дошці
void MainWindow::clearHighlights() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if ((i + j) % 2 == 0) {
                buttons[i][j]->setStyleSheet("background-color: #FFFFFF; border: none;");
            } else {
                buttons[i][j]->setStyleSheet("background-color: #808080; border: none;");
            }
        }
    }
    highlightedCells.clear();
}

// Оновлення вигляду дошки
void MainWindow::updateBoardView(const Board& board) {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            FigureState state = board.getState(Position(i, j));
            if (state != EMPTY) {
                QString iconPath = QString::fromStdString(":/" + getStateString(state)) + ".png";
                buttons[i][j]->setIcon(QIcon(iconPath));
                buttons[i][j]->setIconSize(QSize(50, 50));
            } else {
                buttons[i][j]->setIcon(QIcon());
            }
        }
    }
}

// Виділення можливих ходів для фігури
void MainWindow::highlightPossibleMoves(const Position& pos) {
    std::vector<Position> moves = board.getPossibleMoves(pos);
    FigureState state = board.getState(pos);

    // Додавання можливостей рокіровки
    if (state == WHITE_KING && pos.row == 7 && pos.col == 4) {
        if (board.canCastle(true, true)) {
            moves.push_back(Position(7, 6)); // Коротка рокіровка
        }
        if (board.canCastle(true, false)) {
            moves.push_back(Position(7, 2)); // Довга рокіровка
        }
    } else if (state == BLACK_KING && pos.row == 0 && pos.col == 4) {
        if (board.canCastle(false, true)) {
            moves.push_back(Position(0, 6)); // Коротка рокіровка
        }
        if (board.canCastle(false, false)) {
            moves.push_back(Position(0, 2)); // Довга рокіровка
        }
    }

    // Виділення можливих клітинок для ходу
    for (const auto& move : moves) {
        buttons[move.row][move.col]->setStyleSheet("background-color: #00FF00; border: none;");
        highlightedCells.push_back(move);
    }
}

// Виділення можливих ходів для вибраної клітинки
void MainWindow::highlightMoves(int row, int col) {
    clearHighlights();
    Position pos(row, col);
    highlightPossibleMoves(pos);
}

// Перевірка на мат, пат, недостатній матеріал для виграшу
void MainWindow::checkForCheckmate() {
    bool isWhite = !isWhiteTurn; // Перевіряємо для гравця, який зробив хід
    if (board.isCheckmate(isWhite)) {
        QString winner = isWhite ? "Black" : "White";
        QMessageBox::information(this, "Checkmate", winner + " wins!");
        close();
    } else if (board.isKingInCheck(isWhite)) {
        QString player = isWhite ? "White" : "Black";
        QMessageBox::information(this, "Check", player + " is in check!");
    } else if (board.isStalemate(isWhite)) {
        QMessageBox::information(this, "Stalemate", "The game is a draw by stalemate!");
        close();
    } else if (board.isInsufficientMaterial()) {
        QMessageBox::information(this, "Draw", "The game is a draw due to insufficient material!");
        close();
    }
}

// Встановлення інстанції Stockfish
void MainWindow::setStockfish(Stockfish* stockfishInstance) {
    stockfish = stockfishInstance;
    connect(stockfish, &Stockfish::moveReady, this, &MainWindow::onStockfishMove);
}

// Отримання поточного FEN (Forsyth-Edwards Notation) стану дошки
std::string MainWindow::getFEN() const {
    return board.toFEN().toStdString();
}

// Обробка ходу гравця
void MainWindow::handleMove(const QString &move) {
    // Виконуємо хід гравця на дошці
    performMove(move);

    // Перевіряємо на мат, пат та інші умови
    checkForCheckmate();

    // Викликаємо хід бота лише якщо граємо проти бота
    if (vsBot && isWhiteTurn != playerIsWhite && stockfish) {
        QString fen = QString::fromStdString(getFEN());
        qDebug() << "Current FEN for Stockfish:" << fen;
        QString bestMove = stockfish->getBestMove(fen);
        if (!bestMove.isEmpty()) {
            qDebug() << "Stockfish best move: " << bestMove;
            QString moveCoordinates = stockfish->parseMoveToCoordinates(bestMove);  // Оновлено виклик функції
            qDebug() << "Move coordinates: " << moveCoordinates;

            performMove(bestMove);
        } else {
            qDebug() << "Failed to get move from Stockfish.";
        }
    }
}

// Обробка ходу, який зробив Stockfish
void MainWindow::onStockfishMove(QString move) {
    performMove(move);

    // Додаткова логіка, якщо необхідно після ходу Stockfish
    // Наприклад, перевірка на мат, пат та інше.
}

// Виконання ходу на дошці
void MainWindow::performMove(const QString& move) {
    if (move.length() < 4) {
        qDebug() << "Invalid move string:" << move;
        return;
    }

    int startRow = 8 - (move[1].unicode() - '0');
    int startCol = move[0].unicode() - 'a';
    int endRow = 8 - (move[3].unicode() - '0');
    int endCol = move[2].unicode() - 'a';

    // Обробка промоції пішака (наприклад, e7e8q)
    if (move.length() == 5) {
        char promotion = move[4].toLatin1();
        moveFigure(startRow, startCol, endRow, endCol);
        // Промоція пішака
        FigureState newState;
        switch (promotion) {
        case 'q': newState = isWhiteTurn ? WHITE_QUEEN : BLACK_QUEEN; break;
        case 'r': newState = isWhiteTurn ? WHITE_ROOK : BLACK_ROOK; break;
        case 'b': newState = isWhiteTurn ? WHITE_BISHOP : BLACK_BISHOP; break;
        case 'n': newState = isWhiteTurn ? WHITE_KNIGHT : BLACK_KNIGHT; break;
        default: newState = isWhiteTurn ? WHITE_QUEEN : BLACK_QUEEN; break; // за замовчуванням - ферзь
        }
        board.promotePawn(Position(endRow, endCol), newState);
        updateBoardView(board);
    } else {
        if (startRow >= 0 && startRow < 8 && startCol >= 0 && startCol < 8 && endRow >= 0 && endRow < 8 && endCol >= 0 && endCol < 8) {
            moveFigure(startRow, startCol, endRow, endCol);
        } else {
            qDebug() << "Move out of bounds:" << move;
        }
    }
}

// Отримання списку доступних фігур для промоції
QStringList MainWindow::getPromotablePieces(bool isWhite) const {
    QStringList pieces;
    std::vector<FigureState> lostPieces = board.getLostPieces(isWhite);

    for (FigureState state : lostPieces) {
        switch (state) {
        case FigureState::WHITE_QUEEN:
        case FigureState::BLACK_QUEEN:
            pieces << "Queen";
            break;
        case FigureState::WHITE_ROOK:
        case FigureState::BLACK_ROOK:
            pieces << "Rook";
            break;
        case FigureState::WHITE_BISHOP:
        case FigureState::BLACK_BISHOP:
            pieces << "Bishop";
            break;
        case FigureState::WHITE_KNIGHT:
        case FigureState::BLACK_KNIGHT:
            pieces << "Knight";
            break;
        default:
            break;
        }
    }
    return pieces;
}

// Промоція пішака з вибором користувача
void MainWindow::promotePawn(const Position& pos, FigureState pawnState) {
    QStringList pieces = getPromotablePieces(isWhitePiece(pawnState));

    if (pieces.isEmpty()) {
        return; // Немає доступних фігур для промоції
    }

    bool ok;
    QString item = QInputDialog::getItem(this, tr("Pawn Promotion"),
                                         tr("Select piece:"), pieces, 0, false, &ok);
    if (ok && !item.isEmpty()) {
        FigureState newState;
        if (item == "Queen") {
            newState = isWhitePiece(pawnState) ? WHITE_QUEEN : BLACK_QUEEN;
        } else if (item == "Rook") {
            newState = isWhitePiece(pawnState) ? WHITE_ROOK : BLACK_ROOK;
        } else if (item == "Bishop") {
            newState = isWhitePiece(pawnState) ? WHITE_BISHOP : BLACK_BISHOP;
        } else if (item == "Knight") {
            newState = isWhitePiece(pawnState) ? WHITE_KNIGHT : BLACK_KNIGHT;
        }

        board.promotePawn(pos, newState);
        updateBoardView(board);
    }
}

// Переміщення фігури на дошці
void MainWindow::moveFigure(int startRow, int startCol, int endRow, int endCol) {
    FigureState startState = board.getState(Position(startRow, startCol));
    FigureState endState = board.getState(Position(endRow, endCol));

    // Перевірка на можливість ходу
    if ((isWhitePiece(startState) && isBlackPiece(endState)) ||
        (isBlackPiece(startState) && isWhitePiece(endState)) ||
        endState == EMPTY) {
        if (board.isMoveSafe(Position(startRow, startCol), Position(endRow, endCol))) {
            // Обробка рокіровки
            if (startState == WHITE_KING && startRow == 7 && startCol == 4) {
                if (endRow == 7 && endCol == 6 && board.canCastle(true, true)) {
                    board.performCastle(true, true);
                } else if (endRow == 7 && endCol == 2 && board.canCastle(true, false)) {
                    board.performCastle(true, false);
                } else {
                    board.setState(Position(endRow, endCol), startState);
                    board.setState(Position(startRow, startCol), EMPTY);
                    board.whiteKingMoved = true;
                }
            } else if (startState == BLACK_KING && startRow == 0 && startCol == 4) {
                if (endRow == 0 && endCol == 6 && board.canCastle(false, true)) {
                    board.performCastle(false, true);
                } else if (endRow == 0 && endCol == 2 && board.canCastle(false, false)) {
                    board.performCastle(false, false);
                } else {
                    board.setState(Position(endRow, endCol), startState);
                    board.setState(Position(startRow, startCol), EMPTY);
                    board.blackKingMoved = true;
                }
            } else {
                board.setState(Position(endRow, endCol), startState);
                board.setState(Position(startRow, startCol), EMPTY);
                if (startState == WHITE_ROOK && startRow == 7) {
                    board.whiteRookMoved[startCol == 0 ? 0 : 1] = true;
                } else if (startState == BLACK_ROOK && startRow == 0) {
                    board.blackRookMoved[startCol == 0 ? 0 : 1] = true;
                }
            }

            // Обробка промоції пішака
            if ((startState == WHITE_PAWN && endRow == 0) || (startState == BLACK_PAWN && endRow == 7)) {
                promotePawn(Position(endRow, endCol), startState);
            }

            // Оновлення вигляду дошки
            updateBoardView(board);
            checkForCheckmate();
            isWhiteTurn = !isWhiteTurn;
        } else {
            QMessageBox::warning(this, "Invalid Move", "Move puts or leaves king in check!");
        }
    }
}
