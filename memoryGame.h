#ifndef MEMORYGAME_H
#define MEMORYGAME_H
#include <QDialog>
#include <QVector>

class QLabel;
class QPushButton;
class QGridLayout;
class QFrame;

class MemoryGame : public QDialog {
public:
    MemoryGame(QWidget* p = nullptr);
private:
    void createWidgets();
    void createCards();
    void setupLayout();
    void setupConnections();

    void reset();
    void startGame();
    bool canStillWin();
    void hideCard(int index);

    void showRules();
    void quitGame();
    void askPlayAgain();

    void showVictoryMessage();
    void showGameOverMessage();
private:
    QLabel* title;
    QLabel* subtitle;
    QLabel* attemptsLabel;
    QLabel* pairsLabel;
    QLabel* messageLabel;
    QFrame* statsFrame;
    QFrame* cardsFrame;
    QPushButton* startB;
    QPushButton* closeB;
    QPushButton* howToPlayB;
    QGridLayout* cardsLayout;
    QVector<QPushButton*> cardButtons;
    QVector<QString> cardValues;
    //QVector<bool> matchedCards;

    int firstCardIndex = -1;
    int secondCardIndex = -1;
    int cardsSelected = 0;
    int matchedPairs = 0;
    int attempts = 0;
    int maxAttempts = 15;

    bool waiting = false;
    bool gameOver = false;
    bool memorizing = false;
};

#endif // MEMORYGAME_H
