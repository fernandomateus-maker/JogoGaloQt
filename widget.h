#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <algorithm>

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();

private slots:
    void handleButton();

    int minimax(bool isMax);
    int evaluate();
    bool movesLeft();
    void computerMove();

private:
    Ui::Widget *ui;
    QPushButton *buttons[3][3];
    char board[3][3];
    char currentPlayer;

    void checkWinner();
    void resetGame();
};

#endif
