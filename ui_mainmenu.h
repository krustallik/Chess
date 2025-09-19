// ui_mainmenu.h
// This is a generated file from Qt Designer
#ifndef UI_MAINMENU_H
#define UI_MAINMENU_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

// Клас, що генерується Qt Designer для налаштування інтерфейсу головного меню
class Ui_MainMenu
{
public:
    QPushButton *playerVsBotButton;     // Кнопка для режиму "Гравець проти бота"
    QPushButton *playerVsPlayerButton;  // Кнопка для режиму "Гравець проти гравця"

    // Метод для налаштування інтерфейсу головного меню
    void setupUi(QWidget *MainMenu)
    {
        // Встановити ім'я об'єкта для MainMenu, якщо воно порожнє
        if (MainMenu->objectName().isEmpty())
            MainMenu->setObjectName(QString::fromUtf8("MainMenu"));

        // Встановити розмір головного меню
        MainMenu->resize(400, 300);

        // Створити кнопку "Гравець проти бота"
        playerVsBotButton = new QPushButton(MainMenu);
        playerVsBotButton->setObjectName(QString::fromUtf8("playerVsBotButton"));
        playerVsBotButton->setGeometry(QRect(100, 100, 200, 50));

        // Створити кнопку "Гравець проти гравця"
        playerVsPlayerButton = new QPushButton(MainMenu);
        playerVsPlayerButton->setObjectName(QString::fromUtf8("playerVsPlayerButton"));
        playerVsPlayerButton->setGeometry(QRect(100, 200, 200, 50));

        // Виклик методу для налаштування тексту кнопок і заголовка вікна
        retranslateUi(MainMenu);

        // Підключити слоти до сигналів за іменами об'єктів
        QMetaObject::connectSlotsByName(MainMenu);
    }

    // Метод для налаштування текстових значень елементів інтерфейсу
    void retranslateUi(QWidget *MainMenu)
    {
        // Встановити заголовок вікна
        MainMenu->setWindowTitle(QCoreApplication::translate("MainMenu", "Main Menu", nullptr));

        // Встановити текст для кнопки "Гравець проти бота"
        playerVsBotButton->setText(QCoreApplication::translate("MainMenu", "Player vs Bot", nullptr));

        // Встановити текст для кнопки "Гравець проти гравця"
        playerVsPlayerButton->setText(QCoreApplication::translate("MainMenu", "Player vs Player", nullptr));
    }
};

// Простір імен для полегшення використання класу Ui_MainMenu
namespace Ui {
class MainMenu: public Ui_MainMenu {};
}

QT_END_NAMESPACE

#endif // UI_MAINMENU_H
