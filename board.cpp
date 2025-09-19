#include "board.h"

// Конструктор для ініціалізації дошки та початкових станів фігур
Board::Board() {
    initializeBoard();
    whiteKingMoved = false; // Чи рухався білий король
    blackKingMoved = false; // Чи рухався чорний король
    whiteRookMoved[0] = false; // Чи рухалася біла тура (ліва)
    whiteRookMoved[1] = false; // Чи рухалася біла тура (права)
    blackRookMoved[0] = false; // Чи рухалася чорна тура (ліва)
    blackRookMoved[1] = false; // Чи рухалася чорна тура (права)
}

// Ініціалізація дошки з початковими позиціями фігур
void Board::initializeBoard() {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            board[row][col] = EMPTY; // Встановлюємо порожні клітинки
        }
    }

    // Розміщення білих пішаків
    for (int col = 0; col < 8; ++col) {
        board[6][col] = WHITE_PAWN;
    }

    // Розміщення чорних пішаків
    for (int col = 0; col < 8; ++col) {
        board[1][col] = BLACK_PAWN;
    }

    // Розміщення білих фігур
    board[7][0] = board[7][7] = WHITE_ROOK;
    board[7][1] = board[7][6] = WHITE_KNIGHT;
    board[7][2] = board[7][5] = WHITE_BISHOP;
    board[7][3] = WHITE_QUEEN;
    board[7][4] = WHITE_KING;

    // Розміщення чорних фігур
    board[0][0] = board[0][7] = BLACK_ROOK;
    board[0][1] = board[0][6] = BLACK_KNIGHT;
    board[0][2] = board[0][5] = BLACK_BISHOP;
    board[0][3] = BLACK_QUEEN;
    board[0][4] = BLACK_KING;
}

// Отримання стану фігури в заданій позиції
FigureState Board::getState(const Position& pos) const {
    return board[pos.row][pos.col];
}

// Встановлення стану фігури в заданій позиції
void Board::setState(const Position& pos, FigureState state) {
    FigureState currentState = getState(pos);
    if (currentState != EMPTY && currentState != state) {
        capturePiece(currentState); // Захоплення фігури, якщо вона є
    }
    board[pos.row][pos.col] = state;
}

// Додавання фігури до списку втрачених фігур
void Board::capturePiece(FigureState state) {
    if (isWhitePiece(state)) {
        whiteLostPieces.push_back(state); // Додавання до втрачених фігур білих
    } else {
        blackLostPieces.push_back(state); // Додавання до втрачених фігур чорних
    }
}

// Отримання списку втрачених фігур для певного кольору
std::vector<FigureState> Board::getLostPieces(bool isWhite) const {
    return isWhite ? whiteLostPieces : blackLostPieces;
}

// Перевірка, чи король знаходиться під шахом
bool Board::isKingInCheck(const Position& kingPos, bool isWhite) const {
    // Лямбда-функція для перевірки, чи є фігура суперника
    auto isOpponent = [&](FigureState state) {
        return isWhite ? isBlackPiece(state) : isWhitePiece(state);
    };

    // Перевірка на атаки від тур, ферзів та слонів по прямих лініях і діагоналях
    int directions[8][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}
    };
    for (auto& dir : directions) {
        int newRow = kingPos.row + dir[0];
        int newCol = kingPos.col + dir[1];
        while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
            FigureState state = getState(Position(newRow, newCol));
            if (state != EMPTY) {
                if (isOpponent(state) &&
                    ((abs(dir[0]) + abs(dir[1]) == 1 && (state == WHITE_ROOK || state == BLACK_ROOK || state == WHITE_QUEEN || state == BLACK_QUEEN)) ||
                     (abs(dir[0]) + abs(dir[1]) == 2 && (state == WHITE_BISHOP || state == BLACK_BISHOP || state == WHITE_QUEEN || state == BLACK_QUEEN)))) {
                    return true;
                }
                break;
            }
            newRow += dir[0];
            newCol += dir[1];
        }
    }

    // Перевірка на атаки від коней
    int knightMoves[8][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1}, {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };
    for (auto& move : knightMoves) {
        int newRow = kingPos.row + move[0];
        int newCol = kingPos.col + move[1];
        if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8 && isOpponent(getState(Position(newRow, newCol))) &&
            (getState(Position(newRow, newCol)) == WHITE_KNIGHT || getState(Position(newRow, newCol)) == BLACK_KNIGHT)) {
            return true;
        }
    }

    // Перевірка на атаки від пішаків
    int pawnMoves[2][2];
    if (isWhite) {
        pawnMoves[0][0] = -1; pawnMoves[0][1] = -1;
        pawnMoves[1][0] = -1; pawnMoves[1][1] = 1;
    } else {
        pawnMoves[0][0] = 1; pawnMoves[0][1] = -1;
        pawnMoves[1][0] = 1; pawnMoves[1][1] = 1;
    }
    for (auto& move : pawnMoves) {
        int newRow = kingPos.row + move[0];
        int newCol = kingPos.col + move[1];
        if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8 && isOpponent(getState(Position(newRow, newCol))) &&
            (getState(Position(newRow, newCol)) == WHITE_PAWN || getState(Position(newRow, newCol)) == BLACK_PAWN)) {
            return true;
        }
    }

    return false;
}

// Перевірка, чи безпечний хід
bool Board::isMoveSafe(const Position& startPos, const Position& endPos) const {
    FigureState startState = getState(startPos);
    FigureState endState = getState(endPos);
    bool isWhite = isWhitePiece(startState);

    // Імітація ходу
    const_cast<Board*>(this)->setState(endPos, startState);
    const_cast<Board*>(this)->setState(startPos, EMPTY);

    // Пошук позиції короля
    Position kingPos;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (getState(Position(i, j)) == (isWhite ? WHITE_KING : BLACK_KING)) {
                kingPos = Position(i, j);
                break;
            }
        }
    }

    // Перевірка, чи король знаходиться під шахом після ходу
    bool inCheck = isKingInCheck(kingPos, isWhite);

    // Скасування ходу
    const_cast<Board*>(this)->setState(startPos, startState);
    const_cast<Board*>(this)->setState(endPos, endState);

    return !inCheck;
}

// Отримання можливих ходів для фігури в заданій позиції
std::vector<Position> Board::getPossibleMoves(const Position& pos) const {
    std::vector<Position> moves;
    FigureState state = getState(pos);

    auto addMoveIfValid = [&](int newRow, int newCol) {
        if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
            FigureState destState = getState(Position(newRow, newCol));
            if (destState == EMPTY || isOpponentPiece(state, destState)) {
                moves.push_back(Position(newRow, newCol));
            }
        }
    };

    if (state == BLACK_PAWN || state == WHITE_PAWN ) {
        int direction = (state == BLACK_PAWN) ? 1 : -1;
        int startRow = (state == BLACK_PAWN) ? 1 : 6;

        // Хід вперед
        if (pos.row + direction >= 0 && pos.row + direction < 8 && getState(Position(pos.row + direction, pos.col)) == EMPTY) {
            moves.push_back(Position(pos.row + direction, pos.col));
            if (pos.row == startRow && getState(Position(pos.row + 2 * direction, pos.col)) == EMPTY) {
                moves.push_back(Position(pos.row + 2 * direction, pos.col));
            }
        }

        // Взяття по діагоналі
        if (pos.row + direction >= 0 && pos.row + direction < 8) {
            if (pos.col - 1 >= 0 && isOpponentPiece(state, getState(Position(pos.row + direction, pos.col - 1)))) {
                moves.push_back(Position(pos.row + direction, pos.col - 1));
            }
            if (pos.col + 1 < 8 && isOpponentPiece(state, getState(Position(pos.row + direction, pos.col + 1)))) {
                moves.push_back(Position(pos.row + direction, pos.col + 1));
            }
        }
    } else if (state == WHITE_ROOK || state == BLACK_ROOK || state == WHITE_QUEEN || state == BLACK_QUEEN) {
        int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (auto& dir : directions) {
            int newRow = pos.row + dir[0];
            int newCol = pos.col + dir[1];
            while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                if (getState(Position(newRow, newCol)) == EMPTY) {
                    moves.push_back(Position(newRow, newCol));
                } else {
                    if (isOpponentPiece(state, getState(Position(newRow, newCol)))) {
                        moves.push_back(Position(newRow, newCol));
                    }
                    break;
                }
                newRow += dir[0];
                newCol += dir[1];
            }
        }
    }
    if (state == WHITE_BISHOP || state == BLACK_BISHOP || state == WHITE_QUEEN || state == BLACK_QUEEN) {
        int directions[4][2] = {{1, 1}, {-1, -1}, {1, -1}, {-1, 1}};
        for (auto& dir : directions) {
            int newRow = pos.row + dir[0];
            int newCol = pos.col + dir[1];
            while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                if (getState(Position(newRow, newCol)) == EMPTY) {
                    moves.push_back(Position(newRow, newCol));
                } else {
                    if (isOpponentPiece(state, getState(Position(newRow, newCol)))) {
                        moves.push_back(Position(newRow, newCol));
                    }
                    break;
                }
                newRow += dir[0];
                newCol += dir[1];
            }
        }
    }
    if (state == WHITE_KNIGHT || state == BLACK_KNIGHT) {
        int knightMoves[8][2] = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1}, {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};
        for (auto& move : knightMoves) {
            addMoveIfValid(pos.row + move[0], pos.col + move[1]);
        }
    }
    if (state == WHITE_KING || state == BLACK_KING) {
        int kingMoves[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}};
        for (auto& move : kingMoves) {
            int newRow = pos.row + move[0];
            int newCol = pos.col + move[1];
            if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                Position newPos(newRow, newCol);
                if ((getState(newPos) == EMPTY || isOpponentPiece(state, getState(newPos))) && isMoveSafe(pos, newPos)) {
                    moves.push_back(newPos);
                }
            }
        }
    }
    return moves;
}

// Перевірка, чи є мат
bool Board::isCheckmate(bool isWhite) const {
    if (!isKingInCheck(isWhite)) {
        return false;
    }

    // Отримання всіх можливих ходів для поточного гравця
    std::vector<std::pair<Position, Position>> allMoves = getAllPossibleMoves(isWhite);

    // Перевірка, чи може якийсь хід запобігти шаху
    for (const auto& move : allMoves) {
        if (isMoveSafe(move.first, move.second)) {
            return false;
        }
    }

    return true;
}

// Перевірка, чи достатньо матеріалу для перемоги
bool Board::isInsufficientMaterial() const {
    int whitePieces = 0, blackPieces = 0;
    bool whiteHasBishop = false, blackHasBishop = false;
    bool whiteHasKnight = false, blackHasKnight = false;
    bool whiteBishopColor = false, blackBishopColor = false;

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            FigureState state = getState(Position(i, j));
            if (state != EMPTY) {
                if (isWhitePiece(state)) {
                    whitePieces++;
                    if (state == WHITE_BISHOP) {
                        whiteHasBishop = true;
                        whiteBishopColor = (i + j) % 2; // визначення кольору клітинки слона
                    } else if (state == WHITE_KNIGHT) {
                        whiteHasKnight = true;
                    }
                } else {
                    blackPieces++;
                    if (state == BLACK_BISHOP) {
                        blackHasBishop = true;
                        blackBishopColor = (i + j) % 2; // визначення кольору клітинки слона
                    } else if (state == BLACK_KNIGHT) {
                        blackHasKnight = true;
                    }
                }
            }
        }
    }

    // Король проти короля
    if (whitePieces == 1 && blackPieces == 1) {
        return true;
    }

    // Король і слон/кінь проти короля
    if ((whitePieces == 2 && (whiteHasBishop || whiteHasKnight) && blackPieces == 1) ||
        (blackPieces == 2 && (blackHasBishop || blackHasKnight) && whitePieces == 1)) {
        return true;
    }

    // Король і слон проти короля і слона одного кольору
    if (whitePieces == 2 && blackPieces == 2 && whiteHasBishop && blackHasBishop && whiteBishopColor == blackBishopColor) {
        return true;
    }

    return false;
}

// Перевірка на пат
bool Board::isStalemate(bool isWhite) const {
    if (isKingInCheck(isWhite)) {
        return false;
    }

    // Отримання всіх можливих ходів для поточного гравця
    std::vector<std::pair<Position, Position>> allMoves = getAllPossibleMoves(isWhite);

    // Перевірка, чи є якийсь хід дійсним (тобто не ставить короля під шах)
    for (const auto& move : allMoves) {
        if (isMoveSafe(move.first, move.second)) {
            return false;
        }
    }

    return true;
}



// Отримання всіх можливих ходів для певного кольору
std::vector<std::pair<Position, Position>> Board::getAllPossibleMoves(bool isWhite) const {
    std::vector<std::pair<Position, Position>> allMoves;

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            Position startPos(i, j);
            if (isWhitePiece(getState(startPos)) == isWhite) {
                std::vector<Position> possibleMoves = getPossibleMoves(startPos);
                for (const Position& endPos : possibleMoves) {
                    allMoves.push_back(std::make_pair(startPos, endPos));
                }
            }
        }
    }

    return allMoves;
}

// Перевірка, чи король під шахом
bool Board::isKingInCheck(bool isWhite) const {
    Position kingPos;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (getState(Position(i, j)) == (isWhite ? WHITE_KING : BLACK_KING)) {
                kingPos = Position(i, j);
                break;
            }
        }
    }
    return isKingInCheck(kingPos, isWhite);
}

// Отримання позиції дошки у форматі FEN
QString Board::toFEN() const {
    QString fen;
    for (int i = 0; i < 8; ++i) {
        int emptyCount = 0;
        for (int j = 0; j < 8; ++j) {
            FigureState state = getState(Position(i, j));
            char c = figureStateToChar(state);

            if (state == EMPTY) {
                ++emptyCount;
            } else {
                if (emptyCount > 0) {
                    fen.append(QString::number(emptyCount));
                    emptyCount = 0;
                }
                fen.append(QChar(c));
            }
        }
        if (emptyCount > 0) {
            fen.append(QString::number(emptyCount));
        }
        if (i < 7) {
            fen.append('/');
        }
    }

    fen.append(isWhiteTurn ? " w " : " b ");
    // Права на рокіровку
    QString castling;
    if (whiteKingSideCastling) castling.append('K');
    if (whiteQueenSideCastling) castling.append('Q');
    if (blackKingSideCastling) castling.append('k');
    if (blackQueenSideCastling) castling.append('q');
    if (castling.isEmpty()) castling.append('-');
    fen.append(castling + " ");

    // Взяття на проході
    if (enPassantSquare.isValid()) {
        fen.append(QChar(enPassantSquare.col + 'a') + QString::number(8 - enPassantSquare.row));
    } else {
        fen.append('-');
    }

    fen.append(' ');
    fen.append(QString::number(halfMoveClock) + " ");
    fen.append(QString::number(fullMoveNumber));

    return fen;
}

// Перетворення стану фігури в символ
char Board::figureStateToChar(FigureState state) const {
    switch (state) {
    case WHITE_KING: return 'K';
    case WHITE_QUEEN: return 'Q';
    case WHITE_ROOK: return 'R';
    case WHITE_BISHOP: return 'B';
    case WHITE_KNIGHT: return 'N';
    case WHITE_PAWN: return 'P';
    case BLACK_KING: return 'k';
    case BLACK_QUEEN: return 'q';
    case BLACK_ROOK: return 'r';
    case BLACK_BISHOP: return 'b';
    case BLACK_KNIGHT: return 'n';
    case BLACK_PAWN: return 'p';
    case EMPTY: return ' ';
    default: return ' ';
    }
}

// Функція перевірки, чи пуста позиція
bool Board::isPositionEmpty(const Position& pos) const {
    return isPositionValid(pos) && getState(pos) == EMPTY;
}

// Функція перевірки, чи дійсна позиція (в межах дошки)
bool Board::isPositionValid(const Position& pos) const {
    return pos.row >= 0 && pos.row < 8 && pos.col >= 0 && pos.col < 8;
}

// Функція перевірки, чи належить фігура супротивнику
bool Board::isOpponentPiece(FigureState piece, FigureState other) const {
    return (isWhitePiece(piece) && isBlackPiece(other)) || (isBlackPiece(piece) && isWhitePiece(other));
}

// Функція перевірки, чи біла фігура
bool Board::isWhitePiece(FigureState state) const {
    return state == WHITE_PAWN || state == WHITE_ROOK || state == WHITE_KNIGHT ||
           state == WHITE_BISHOP || state == WHITE_QUEEN || state == WHITE_KING;
}

// Функція перевірки, чи чорна фігура
bool Board::isBlackPiece(FigureState state) const {
    return state == BLACK_PAWN || state == BLACK_ROOK || state == BLACK_KNIGHT ||
           state == BLACK_BISHOP || state == BLACK_QUEEN || state == BLACK_KING;
}

// Перевірка можливості рокіровки
bool Board::canCastle(bool isWhite, bool isKingSide) const {
    if (isWhite) {
        if (whiteKingMoved) return false;
        if (isKingSide) {
            if (whiteRookMoved[1]) return false;
            for (int i = 5; i < 7; ++i) {
                if (board[7][i] != EMPTY) return false;  // Використовуємо [7] для верхнього ряду
            }
        } else {
            if (whiteRookMoved[0]) return false;
            for (int i = 1; i < 4; ++i) {
                if (board[7][i] != EMPTY) return false;  // Використовуємо [7] для верхнього ряду
            }
        }
    } else {
        if (blackKingMoved) return false;
        if (isKingSide) {
            if (blackRookMoved[1]) return false;
            for (int i = 5; i < 7; ++i) {
                if (board[0][i] != EMPTY) return false;  // Використовуємо [0] для нижнього ряду
            }
        } else {
            if (blackRookMoved[0]) return false;
            for (int i = 1; i < 4; ++i) {
                if (board[0][i] != EMPTY) return false;  // Використовуємо [0] для нижнього ряду
            }
        }
    }
    return true;
}

// Виконання рокіровки
void Board::performCastle(bool isWhite, bool isKingSide) {
    if (isWhite) {
        if (isKingSide) {
            board[7][6] = WHITE_KING;
            board[7][5] = WHITE_ROOK;
            board[7][4] = EMPTY;
            board[7][7] = EMPTY;
        } else {
            board[7][2] = WHITE_KING;
            board[7][3] = WHITE_ROOK;
            board[7][4] = EMPTY;
            board[7][0] = EMPTY;
        }
        whiteKingMoved = true;
        whiteRookMoved[0] = true;
        whiteRookMoved[1] = true;
    } else {
        if (isKingSide) {
            board[0][6] = BLACK_KING;
            board[0][5] = BLACK_ROOK;
            board[0][4] = EMPTY;
            board[0][7] = EMPTY;
        } else {
            board[0][2] = BLACK_KING;
            board[0][3] = BLACK_ROOK;
            board[0][4] = EMPTY;
            board[0][0] = EMPTY;
        }
        blackKingMoved = true;
        blackRookMoved[0] = true;
        blackRookMoved[1] = true;
    }
}

// Перевірка можливості промоції пішака
bool Board::isPawnPromotion(const Position& pos) const {
    FigureState state = getState(pos);
    return (state == WHITE_PAWN && pos.row == 0) || (state == BLACK_PAWN && pos.row == 7);  // Зміна: перевіряємо верхній рядок для білих і нижній для чорних
}

// Виконання промоції пішака
void Board::promotePawn(const Position& pos, FigureState newState) {
    setState(pos, newState);
}
