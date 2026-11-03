#include "stockfishinterface.h"
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QProcess>

// Конструктор класу Stockfish
Stockfish::Stockfish() : QObject(nullptr), bestMove(""), timeout(10000) { // Встановлюємо таймаут 10 секунд
    process = new QProcess(this); // Створення процесу
    connect(process, &QProcess::errorOccurred, this, [](QProcess::ProcessError error) {
        qDebug() << "QProcess Error:" << error; // Виведення помилки процесу
    });

    connect(process, &QProcess::readyRead, this, &Stockfish::handleReadyRead); // Підключення обробника для зчитування даних з процесу
    startStockfish(); // Запуск Stockfish
}

// Деструктор класу Stockfish
Stockfish::~Stockfish() {
    process->close(); // Закриття процесу
    delete process; // Видалення процесу
}

// Функція для запуску процесу Stockfish
void Stockfish::startStockfish() {
    QString stockfishPath;
#if defined(Q_OS_WIN)
    stockfishPath = QDir(QCoreApplication::applicationDirPath())
                        .filePath("stockfish-windows-x86-64-sse41-popcnt.exe");
#elif defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
    stockfishPath = QDir(QCoreApplication::applicationDirPath()).filePath("stockfish/stockfish");
#else
#error "Unsupported platform" // Повідомлення про непідтримувану платформу
#endif

    QFileInfo fileInfo(stockfishPath);
    if (!fileInfo.exists() || !fileInfo.isFile()) {
        qDebug() << "Stockfish executable not found at path:" << stockfishPath; // Перевірка наявності файлу Stockfish
        return;
    }

    qDebug() << "Stockfish path:" << stockfishPath;
    process->start(stockfishPath); // Запуск процесу Stockfish

    if (!process->waitForStarted()) {
        qDebug() << "Failed to start Stockfish!"; // Повідомлення про помилку запуску Stockfish
        qDebug() << process->errorString();
        return;
    }

    qDebug() << "Stockfish started!";
    process->write("uci\n"); // Надсилання команди uci до Stockfish
}

// Обробник для зчитування даних з процесу Stockfish
void Stockfish::handleReadyRead() {
    QString output = process->readAllStandardOutput(); // Зчитування даних з виходу процесу
    qDebug() << "Stockfish output:" << output;

    if (output.contains("bestmove")) { // Перевірка наявності команди bestmove в вихідних даних
        QStringList lines = output.split("\n");
        for (const QString& line : lines) {
            if (line.startsWith("bestmove")) {
                bestMove = line.split(" ")[1].trimmed(); // Збереження найкращого ходу
                qDebug() << "Best move found:" << bestMove;
                emit moveReady(bestMove);  // Викидаємо сигнал коли хід готовий
                break;
            }
        }
    }
}

// Функція для отримання найкращого ходу на основі FEN
QString Stockfish::getBestMove(const QString& fen) {
    qDebug() << "Sending position to Stockfish: position fen" << fen;
    process->write("position fen " + fen.toUtf8() + "\n"); // Надсилання позиції FEN до Stockfish
    process->write("go depth 20\n"); // Надсилання команди для обчислення найкращого ходу

    bestMove.clear();

    if (!process->waitForReadyRead(timeout)) { // Очікування відповіді від Stockfish
        qDebug() << "Timeout while waiting for move from Stockfish"; // Повідомлення про таймаут
    }

    qDebug() << "Best move received:" << bestMove;

    if (!bestMove.isEmpty()) {
        QString moveCoordinates = parseMoveToCoordinates(bestMove); // Конвертація ходу у координати
        qDebug() << "Move coordinates:" << moveCoordinates;
    }

    return bestMove.trimmed(); // Повертаємо найкращий хід
}

// Функція для конвертації ходу у форматі "e2e4" у читабельний формат
QString Stockfish::parseMoveToCoordinates(const QString& move) {
    // хід у форматі "e2e4" (приклад)
    if (move.length() != 4) {
        return "Invalid move format"; // Перевірка довжини ходу
    }

    QChar file1 = move[0];
    QChar rank1 = move[1];
    QChar file2 = move[2];
    QChar rank2 = move[3];

    QString startSquare = QString("%1%2").arg(file1).arg(rank1); // Формування початкової клітини
    QString endSquare = QString("%1%2").arg(file2).arg(rank2); // Формування кінцевої клітини

    return QString("From %1 to %2").arg(startSquare).arg(endSquare); // Повертаємо хід у читабельному форматі
}
