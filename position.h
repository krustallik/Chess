#ifndef POSITION_H
#define POSITION_H

// Структура для представлення позиції на шаховій дошці
struct Position {
    int row; // Рядок
    int col; // Колонка

    Position() : row(-1), col(-1) {} // Конструктор за замовчуванням
    Position(int r, int c) : row(r), col(c) {} // Конструктор з параметрами

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }

    bool isValid() const { // Перевірити, чи дійсна позиція
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }
};

#endif // POSITION_H
