#include "chessgame.h"

ChessGame::ChessGame() {
    mainWindow = new MainWindow();
}

ChessGame::~ChessGame() {
    delete mainWindow;
}

void ChessGame::start() {
    mainWindow->show();
}

MainWindow* ChessGame::getMainWindow() {
    return mainWindow;
}
