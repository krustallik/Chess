#ifndef FIGURE_STATES_H
#define FIGURE_STATES_H

#include <string>

// Перелічуваний тип для представлення станів фігур
enum FigureState {
    EMPTY, // Порожня клітина
    WHITE_KING, // Білий король
    WHITE_QUEEN, // Біла королева
    WHITE_ROOK, // Біла тура
    WHITE_BISHOP, // Білий слон
    WHITE_KNIGHT, // Білий кінь
    WHITE_PAWN, // Білий пішак
    BLACK_KING, // Чорний король
    BLACK_QUEEN, // Чорна королева
    BLACK_ROOK, // Чорна тура
    BLACK_BISHOP, // Чорний слон
    BLACK_KNIGHT, // Чорний кінь
    BLACK_PAWN // Чорний пішак
};

std::string getStateString(FigureState state); // Отримати рядкове представлення стану фігури

bool isWhitePiece(FigureState state); // Перевірити, чи біла фігура
bool isBlackPiece(FigureState state); // Перевірити, чи чорна фігура
bool isOpponentPiece(FigureState state1, FigureState state2); // Перевірити, чи є фігура супротивника

#endif // FIGURE_STATES_H
