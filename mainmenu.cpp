#include "mainmenu.h"
#include "ui_mainmenu.h"
#include "chessgame.h"

MainMenu::MainMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainMenu)
{
    ui->setupUi(this);

    // Завантаження зображення і масштабування до розміру вікна
    QPixmap background(":/how-to-play-chess-in.tgrgmi..jpg");
    QPixmap scaledBackground = background.scaled(400, 300, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    // Встановлення фону для головного меню
    QPalette palette;
    palette.setBrush(this->backgroundRole(), QBrush(scaledBackground));
    this->setPalette(palette);
    this->setAutoFillBackground(true);

    // Встановлення стилів для кнопок, щоб вони мали прозорий фон, рамочку та тіні
    QString buttonStyle = R"(
        QPushButton {
            background: transparent;
            border: 2px solid #5A5A5A;
            border-radius: 10px;
            padding: 10px;
        }
        QPushButton:hover {
            border-color: #2A2A2A;
        }
        QPushButton:pressed {
            border-color: #1A1A1A;
        }
        QPushButton {
            box-shadow: 5px 5px 10px #888888;
        }
    )";

    ui->playerVsBotButton->setStyleSheet(buttonStyle);
    ui->playerVsPlayerButton->setStyleSheet(buttonStyle);

    connect(ui->playerVsBotButton, &QPushButton::clicked, this, &MainMenu::on_playerVsBotButton_clicked);
    connect(ui->playerVsPlayerButton, &QPushButton::clicked, this, &MainMenu::on_playerVsPlayerButton_clicked);
}

MainMenu::~MainMenu()
{
    delete ui;
}

void MainMenu::on_playerVsBotButton_clicked() {
    playAsWhite = true;
    vsBot = true;  // Встановлюємо режим гри на "бот проти гравця"
    startGame();
}

void MainMenu::on_playerVsPlayerButton_clicked() {
    playAsWhite = true;
    vsBot = false;  // Встановлюємо режим гри на "гравець проти гравця"
    startGame();
}

void MainMenu::startGame() {
    ChessGame *game = new ChessGame();
    game->start();
    game->getMainWindow()->setPlayerSide(playAsWhite);
    game->getMainWindow()->setVsBot(vsBot);  // Передаємо режим гри в головне вікно
    if (vsBot) {
        game->getMainWindow()->setStockfish(new Stockfish());
    }
    this->close();
}

