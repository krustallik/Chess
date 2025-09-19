#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QMessageBox>
#include <QVBoxLayout>
#include "board.h"
#include "figureStates.h"
#include "position.h"
#include <vector>
#include "stockfishinterface.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Клас, що представляє головне вікно гри
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr); // Конструктор для створення головного вікна
    ~MainWindow(); // Деструктор для звільнення ресурсів
    void setStockfish(Stockfish* stockfish); // Встановити інтерфейс для взаємодії зі Stockfish
    void setPlayerSide(bool isWhite); // Встановити сторону гравця
    void setVsBot(bool vsBot); // Встановити режим гри (проти бота або іншого гравця)
    std::string getFEN() const; // Отримати позицію дошки у форматі FEN

private slots:
    void on_resignButton_clicked(); // Обробка події натискання кнопки "Здатися"
    void on_restartButton_clicked(); // Обробка події натискання кнопки "Почати заново"

private:
    Ui::MainWindow *ui; // Вказівник на інтерфейс користувача
    Board board; // Шахова дошка
    QPushButton *buttons[8][8]; // Кнопки для кожної клітинки дошки
    QPushButton *resignButton; // Кнопка "Здатися"
    QPushButton *restartButton; // Кнопка "Почати заново"
    QVBoxLayout *boardLayout; // Макет для шахової дошки
    int selectedRow = -1; // Вибраний рядок
    int selectedCol = -1; // Вибрана колонка
    bool isWhiteTurn; // Чи білий хід
    bool playerIsWhite; // Чи грає гравець за білих
    bool vsBot; // Чи грати проти бота
    std::vector<Position> highlightedCells; // Виділені клітинки
    void highlightPossibleMoves(const Position& pos); // Виділити можливі ходи
    void setupBoard(const Board& board); // Налаштувати дошку
    void updateBoardView(const Board& board); // Оновити вигляд дошки
    void onCellClicked(int row, int col); // Обробка події натискання на клітинку
    void moveFigure(int startRow, int startCol, int endRow, int endCol); // Здійснити хід фігурою
    void highlightMoves(int row, int col); // Виділити можливі ходи для обраної фігури
    void clearHighlights(); // Очистити виділення
    QStringList getPromotablePieces(bool isWhite) const; // Отримати список фігур для промоції пішака
    void checkForCheckmate(); // Перевірити, чи є мат
    Stockfish* stockfish; // Вказівник на інтерфейс Stockfish
    void performMove(const QString& move); // Виконати хід
    void onPlayerMove(QString move); // Обробка ходу гравця
    void onStockfishMove(QString move); // Обробка ходу Stockfish
    void handleMove(const QString &move); // Обробка ходу
    void promotePawn(const Position& pos, FigureState pawnState); // Перетворити пішака
    void performCastling(bool isWhite, bool isKingSide); // Виконати рокіровку
};

#endif // MAINWINDOW_H
