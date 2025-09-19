#ifndef MAINMENU_H
#define MAINMENU_H

#include <QWidget>

namespace Ui {
class MainMenu;
}

// Клас, що представляє головне меню гри
class MainMenu : public QWidget {
    Q_OBJECT

public:
    explicit MainMenu(QWidget *parent = nullptr); // Конструктор для створення головного меню
    ~MainMenu(); // Деструктор для звільнення ресурсів

private slots:
    void on_playerVsBotButton_clicked(); // Обробка події натискання кнопки "Гравець проти бота"
    void on_playerVsPlayerButton_clicked(); // Обробка події натискання кнопки "Гравець проти гравця"
    void startGame(); // Запуск гри

private:
    Ui::MainMenu *ui; // Вказівник на інтерфейс користувача
    bool playAsWhite; // Чи грати за білих
    bool vsBot; // Чи грати проти бота
};

#endif // MAINMENU_H
