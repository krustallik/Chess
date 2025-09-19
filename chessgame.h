#ifndef CHESSGAME_H
#define CHESSGAME_H

#include "mainwindow.h"

// Клас, що представляє шахову гру
class ChessGame {
public:
    ChessGame(); // Конструктор для створення шахової гри
    ~ChessGame(); // Деструктор для звільнення ресурсів
    void start(); // Запустити гру
    MainWindow* getMainWindow(); // Отримати головне вікно гри

private:
    MainWindow *mainWindow; // Головне вікно гри
};

#endif // CHESSGAME_H
