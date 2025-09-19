#ifndef STOCKFISHINTERFACE_H
#define STOCKFISHINTERFACE_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QDir>
#include <QThread>

// Клас для взаємодії з движком Stockfish
class Stockfish : public QObject {
    Q_OBJECT

public:
    Stockfish(); // Конструктор для створення інтерфейсу Stockfish
    ~Stockfish(); // Деструктор для звільнення ресурсів
    QString getBestMove(const QString& fen); // Отримати найкращий хід для даної позиції у форматі FEN
    void setSide(const QString &side); // Встановити сторону (білий або чорний)
    void makeMove(const QString &move); // Здійснити хід
    void readOutput(); // Читати вихідні дані від Stockfish
    QString parseMoveToCoordinates(const QString& move); // Парсити хід у координати

signals:
    void moveReady(const QString &move); // Сигнал про готовність ходу

private slots:
    void handleReadyRead(); // Обробка готових даних для читання

private:
    void startStockfish(); // Запуск Stockfish
    QProcess* process; // Процес для взаємодії зі Stockfish
    QString bestMove; // Найкращий хід
    int timeout; // Тривалість тайм-ауту в мілісекундах
    QString side; // Сторона (білий або чорний)
};

#endif // STOCKFISHINTERFACE_H
