#include "widget.h"
#include "ui_widget.h"
#include <QMessageBox>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget),
    currentPlayer('X')
{
    ui->setupUi(this);

    ui->gridLayout->setSpacing(10);
    ui->gridLayout->setContentsMargins(20,20,20,20);

    buttons[0][0] = ui->pushButton_1;
    buttons[0][1] = ui->pushButton_2;
    buttons[0][2] = ui->pushButton_3;
    buttons[1][0] = ui->pushButton_4;
    buttons[1][1] = ui->pushButton_5;
    buttons[1][2] = ui->pushButton_6;
    buttons[2][0] = ui->pushButton_7;
    buttons[2][1] = ui->pushButton_8;
    buttons[2][2] = ui->pushButton_9;

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            buttons[i][j]->setMinimumSize(100,100);
        }
    }

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            board[i][j] = ' ';
            connect(buttons[i][j], SIGNAL(clicked()),
                    this, SLOT(handleButton()));
        }
    }
}

Widget::~Widget()
{
    delete ui;
}

void Widget::handleButton()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());

    btn->setText(QString(currentPlayer));

    if(currentPlayer == 'X') {
        btn->setStyleSheet("color: #ff4d4d;"); // vermelho
    } else {
        btn->setStyleSheet("color: #4da6ff;"); // azul
    }

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(buttons[i][j] == btn && board[i][j] == ' ')
            {
                board[i][j] = currentPlayer;
                btn->setText(QString(currentPlayer));
                //currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

                //board[i][j] = 'X';
                //btn->setText("X");

                checkWinner();

                // jogada da IA
                computerMove();

                checkWinner();
                return;
            }
        }
    }
}

void Widget::checkWinner()
{
    for(int i=0;i<3;i++){
        if(board[i][0] != ' ' &&
           board[i][0] == board[i][1] &&
           board[i][1] == board[i][2]){

            //QMessageBox::information(this,"Fim","Vitória!");
            QMessageBox msg;
            msg.setWindowTitle("Fim do jogo");
            msg.setText("Jogador venceu!");
            msg.setStyleSheet("QLabel{color:white;} QPushButton{min-width:80px;}");
            msg.exec();

            resetGame();
            return;
        }

        if(board[0][i] != ' ' &&
           board[0][i] == board[1][i] &&
           board[1][i] == board[2][i]){

            //QMessageBox::information(this,"Fim","Vitória!");
            QMessageBox msg;
            msg.setWindowTitle("Fim do jogo");
            msg.setText("Jogador venceu!");
            msg.setStyleSheet("QLabel{color:white;} QPushButton{min-width:80px;}");
            msg.exec();

            resetGame();
            return;
        }
    }

    if(board[0][0] != ' ' &&
       board[0][0] == board[1][1] &&
       board[1][1] == board[2][2]){

        //QMessageBox::information(this,"Fim","Vitória!");
        QMessageBox msg;
        msg.setWindowTitle("Fim do jogo");
        msg.setText("Jogador venceu!");
        msg.setStyleSheet("QLabel{color:white;} QPushButton{min-width:80px;}");
        msg.exec();

        resetGame();
        return;
    }

    if(board[0][2] != ' ' &&
       board[0][2] == board[1][1] &&
       board[1][1] == board[2][0]){

        //QMessageBox::information(this,"Fim","Vitória!");
        QMessageBox msg;
        msg.setWindowTitle("Fim do jogo");
        msg.setText("Jogador venceu!");
        msg.setStyleSheet("QLabel{color:white;} QPushButton{min-width:80px;}");
        msg.exec();

        resetGame();
        return;
    }
}

void Widget::resetGame()
{
    currentPlayer = 'X';

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            board[i][j] = ' ';
            buttons[i][j]->setText("");
        }
    }
}

int Widget::evaluate()
{
    // linhas
    for(int i=0;i<3;i++){
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2]){
            if(board[i][0]=='O') return +10;
            if(board[i][0]=='X') return -10;
        }
    }

    // colunas
    for(int i=0;i<3;i++){
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i]){
            if(board[0][i]=='O') return +10;
            if(board[0][i]=='X') return -10;
        }
    }

    // diagonais
    if(board[0][0]==board[1][1] && board[1][1]==board[2][2]){
        if(board[0][0]=='O') return +10;
        if(board[0][0]=='X') return -10;
    }

    if(board[0][2]==board[1][1] && board[1][1]==board[2][0]){
        if(board[0][2]=='O') return +10;
        if(board[0][2]=='X') return -10;
    }

    return 0;
}

bool Widget::movesLeft()
{
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]==' ')
                return true;

    return false;
}

int Widget::minimax(bool isMax)
{
    int score = evaluate();

    if(score == 10 || score == -10)
        return score;

    if(!movesLeft())
        return 0;

    if(isMax){ // computador
        int best = -1000;

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j]==' '){
                    board[i][j] = 'O';
                    best = std::max(best, minimax(false));
                    board[i][j] = ' ';
                }
            }
        }
        return best;
    } else { // jogador
        int best = 1000;

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j]==' '){
                    board[i][j] = 'X';
                    best = std::min(best, minimax(true));
                    board[i][j] = ' ';
                }
            }
        }
        return best;
    }
}

void Widget::computerMove()
{
    int bestVal = -1000;
    int bestRow = -1, bestCol = -1;

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j]==' '){
                board[i][j] = 'O';

                int moveVal = minimax(false);

                board[i][j] = ' ';

                if(moveVal > bestVal){
                    bestRow = i;
                    bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }

    if(bestRow != -1 && bestCol != -1){
        board[bestRow][bestCol] = 'O';
        buttons[bestRow][bestCol]->setText("O");
    }
}
