#ifndef CHESSPIECE_H
#define CHESSPIECE_H

#include<QString>
#include "figureStates.h"

// Клас, що представляє шахову фігуру
class ChessPiece {
public:
    ChessPiece(FigureState state = FigureState::EMPTY); // Конструктор для створення шахової фігури з початковим станом

    FigureState getState() const; // Отримати стан фігури
    void setState(FigureState state); // Встановити стан фігури
    QString getStateString() const; // Отримати рядкове представлення стану фігури

private:
    FigureState state; // Стан фігури
};

#endif // CHESSPIECE_H
