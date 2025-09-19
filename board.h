#ifndef BOARD_H
#define BOARD_H

#include "figureStates.h"
#include "position.h"
#include <vector>
#include <QString>

// Клас, що представляє шахову дошку
class Board {
public:
    Board(); // Конструктор для ініціалізації дошки
    FigureState getState(const Position& pos) const; // Отримати стан фігури в заданій позиції
    void setState(const Position& pos, FigureState state); // Встановити стан фігури в заданій позиції
    std::vector<Position> getPossibleMoves(const Position& pos) const; // Отримати можливі ходи для фігури в заданій позиції
    bool isPawnPromotion(const Position& pos) const; // Перевірити, чи можливе перетворення пішака
    void promotePawn(const Position& pos, FigureState newState); // Перетворити пішака в іншу фігуру
    std::vector<FigureState> getLostPieces(bool isWhite) const; // Отримати список втрачених фігур для певного кольору
    bool isKingInCheck(bool isWhite) const; // Перевірити, чи знаходиться король в шаху
    bool isCheckmate(bool isWhite) const; // Перевірити, чи знаходиться король в маті
    bool isStalemate(bool isWhite) const; // Перевірити, чи знаходиться король в паті
    bool isInsufficientMaterial() const; // Перевірити, чи недостатньо матеріалу для перемоги
    std::vector<std::pair<Position, Position>> getAllPossibleMoves(bool isWhite) const; // Отримати всі можливі ходи для певного кольору

    bool canCastle(bool isWhite, bool isKingSide) const; // Перевірити, чи можлива рокіровка
    void performCastle(bool isWhite, bool isKingSide); // Виконати рокіровку
    QString toFEN() const; // Отримати позицію дошки у форматі FEN
    bool isPositionEmpty(const Position& pos) const; // Перевірити, чи пуста позиція
    bool isPositionValid(const Position& pos) const; // Перевірити, чи дійсна позиція
    bool isOpponentPiece(FigureState piece, FigureState other) const; // Перевірити, чи є фігура супротивника
    bool isWhitePiece(FigureState state) const; // Перевірити, чи біла фігура
    bool isBlackPiece(FigureState state) const; // Перевірити, чи чорна фігура
    bool whiteToMove; // Чи білий хід
    bool whiteKingMoved; // Чи рухався білий король
    bool blackKingMoved; // Чи рухався чорний король
    bool whiteRookMoved[2]; // Чи рухались білі тури
    bool blackRookMoved[2]; // Чи рухались чорні тури
    bool whiteKingSideCastling; // Чи можлива коротка рокіровка білих
    bool whiteQueenSideCastling; // Чи можлива довга рокіровка білих
    bool blackKingSideCastling; // Чи можлива коротка рокіровка чорних
    bool blackQueenSideCastling; // Чи можлива довга рокіровка чорних
    QString enPassant; // Позиція для взяття на проході
    int halfMoveClock; // Лічильник півходів
    bool isMoveSafe(const Position& startPos, const Position& endPos) const; // Перевірити, чи безпечний хід
private:
    FigureState board[8][8]; // Дошка 8x8
    std::vector<FigureState> whiteLostPieces; // Втрачені фігури білих
    std::vector<FigureState> blackLostPieces; // Втрачені фігури чорних
    char figureStateToChar(FigureState state) const; // Перетворення стану фігури в символ
    void initializeBoard(); // Ініціалізація дошки
    bool isKingInCheck(const Position& kingPos, bool isWhite) const; // Перевірити, чи знаходиться король в шаху

    void capturePiece(FigureState state); // Захопити фігуру
    Position enPassantSquare; // Позиція для взяття на проході
    bool isWhiteTurn; // Чи білий хід
    bool castlingRights[4]; // Права на рокіровку
    int halfMoveNumber; // Лічильник півходів
    int fullMoveNumber; // Лічильник повних ходів
};

#endif // BOARD_H
