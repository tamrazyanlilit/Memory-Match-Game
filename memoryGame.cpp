#include "memoryGame.h"
#include "gameStyle.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <algorithm>
#include <random>
#include <QTimer>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QFrame>

MemoryGame::MemoryGame(QWidget* p)
    : QDialog(p)
{
    setWindowTitle("Memory Match Game");
    setFixedSize(630, 970);

    createWidgets();
    createCards();
    setupConnections();
    setupLayout();

    applyGameStyle(this, title, subtitle, attemptsLabel, pairsLabel, messageLabel,
                   startB, closeB, howToPlayB, statsFrame, cardsFrame, cardButtons);

    QTimer::singleShot(1000, this, [this]() {
        showRules();
    });
}
void MemoryGame::createWidgets(){
    title = new QLabel("Memory Match");
    subtitle = new QLabel("A game for your brain");
    startB = new QPushButton("Start Game");
    closeB = new QPushButton("Quit Game");
    howToPlayB = new QPushButton("How To Play");
    attemptsLabel = new QLabel("Attempts: 0 / 15");
    pairsLabel = new QLabel("Pairs found: 0 / 8");
    messageLabel = new QLabel("Ready to play? Good luck!");

    messageLabel->setAlignment(Qt::AlignCenter);
    //startB->setFocusPolicy(Qt::NoFocus);
    closeB->setFocusPolicy(Qt::NoFocus);
    howToPlayB->setFocusPolicy(Qt::NoFocus);

}
void MemoryGame::createCards(){
    cardsLayout = new QGridLayout;
    cardsLayout->setSpacing(15);

    cardValues = {
        "🌸", "⭐", "🍓", "🦋",
        "🍒", "🌙", "🎀", "💎",
        "🌸", "⭐", "🍓", "🦋",
        "🍒", "🌙", "🎀", "💎"
    };
   // matchedCards = QVector<bool>(16, false);

    for (int i = 0; i < 16; i++) {
        QPushButton* card = new QPushButton();
        card->setFixedSize(115, 115);
        card->setEnabled(false);

        cardButtons.push_back(card);

        int row = i / 4;
        int col = i % 4;

        cardsLayout->addWidget(card, row, col);

        connect(card, &QPushButton::clicked, this, [this, card, i]() {
            if (gameOver || memorizing || waiting || cardsSelected >= 2 /*|| matchedCards[i] */) {
                return;
            }

            card->setText(cardValues[i]);
            styleOpenCard(card);
            card->setEnabled(false);
            cardsSelected++;

            if(cardsSelected == 2){
                attempts++;
                attemptsLabel->setText("Attempts: " + QString::number(attempts)
                                       + " / " + QString::number(maxAttempts));
            }

            if (cardsSelected == 1) {
                firstCardIndex = i;
            }
            else {

                if (cardValues[firstCardIndex] == cardValues[i]) {
                   // matchedCards[firstCardIndex] = true;
                   // matchedCards[i] = true;
                    matchedPairs++;

                    if (matchedPairs == 8) {
                        messageLabel->setText("Amazing! You found every pair!");
                    } else if (matchedPairs == 4) {
                        messageLabel->setText("Halfway there! Keep going!");
                    } else {
                        messageLabel->setText("Perfect match!");
                    }

                    pairsLabel->setText(
                        "Pairs found: " + QString::number(matchedPairs) + " / 8"
                        );

                    cardsSelected = 0;
                    firstCardIndex = -1;

                    if (matchedPairs == 8) {
                        gameOver = true;
                        showVictoryMessage();
                    }
                    else if (!canStillWin()) {
                        gameOver = true;
                        showGameOverMessage();
                    }
                }
                else {
                    waiting = true;
                    startB->setEnabled(false);
                    int messageNumber = QRandomGenerator::global()->bounded(4);

                    if (messageNumber == 0) {
                        messageLabel->setText("Oops! Not a match.");
                    } else if (messageNumber == 1) {
                        messageLabel->setText("Keep going!");
                    } else if (messageNumber == 2) {
                        messageLabel->setText("No worries, you've got this!");
                    } else {
                        messageLabel->setText("Almost! Try another pair.");
                    }
                    secondCardIndex = i;

                    QTimer::singleShot(500, this, [this]() {
                        hideCard(firstCardIndex);
                        hideCard(secondCardIndex);

                        cardsSelected = 0;
                        firstCardIndex = -1;
                        secondCardIndex = -1;
                        waiting = false;
                        startB->setEnabled(true);
                        if (!canStillWin()) {
                            gameOver = true;
                            showGameOverMessage();
                        }
                    });
                }
            }
        });
    }

}
void MemoryGame::setupConnections()
{
    connect(startB, &QPushButton::clicked, this, [this]() {
        startB->setText("Restart Game");
        startGame();
    });

    connect(closeB, &QPushButton::clicked,
            this, &MemoryGame::quitGame);

    connect(howToPlayB, &QPushButton::clicked,
            this, &MemoryGame::showRules);
}
void MemoryGame::setupLayout()
{
    QVBoxLayout* mainLyt = new QVBoxLayout;
    mainLyt->setContentsMargins(20, 12, 20, 25);
    mainLyt->setSpacing(4);

    cardsLayout->setSpacing(30);

    QHBoxLayout* topLyt = new QHBoxLayout;
    QVBoxLayout* titleLyt = new QVBoxLayout;
    titleLyt->addWidget(title);
    titleLyt->addWidget(subtitle);

    topLyt->addLayout(titleLyt);
    topLyt->addStretch();
    topLyt->addWidget(howToPlayB);
    topLyt->addWidget(closeB);

    mainLyt->addLayout(topLyt);

    statsFrame = new QFrame;
    QHBoxLayout* statsLyt = new QHBoxLayout;
    statsLyt->addStretch();
    statsLyt->addWidget(attemptsLabel);
    statsLyt->addSpacing(120);
    statsLyt->addWidget(pairsLabel);
    statsLyt->addStretch();
    statsFrame->setLayout(statsLyt);

    mainLyt->addSpacing(50);
    mainLyt->addWidget(statsFrame);
    mainLyt->addSpacing(30);
    mainLyt->addWidget(startB, 0, Qt::AlignHCenter);
    startB->setFixedSize(200, 80);
    mainLyt->addWidget(messageLabel);
    messageLabel->setFixedHeight(25);
    mainLyt->addSpacing(15);

    cardsFrame = new QFrame;

    QVBoxLayout* frameLyt = new QVBoxLayout;
    frameLyt->setContentsMargins(25, 15, 30, 15);
    frameLyt->addLayout(cardsLayout);
    cardsFrame->setLayout(frameLyt);
    mainLyt->addWidget(cardsFrame, 1);
    cardsFrame->setFrameShape(QFrame::Box);
    cardsFrame->setLineWidth(3);

    setLayout(mainLyt);
}
void MemoryGame::hideCard(int index) {
    cardButtons[index]->setText("");
    styleClosedCard(cardButtons[index]);
    cardButtons[index]->setEnabled(true);
}
void MemoryGame::reset(){
    //matchedCards = QVector<bool>(16, false);
    cardsSelected = 0;
    firstCardIndex = -1;
    secondCardIndex = -1;

    matchedPairs = 0;
    attempts = 0;

    waiting = false;
    gameOver = false;
    memorizing = false;

    attemptsLabel->setText("Attempts: 0 / 15");
    pairsLabel->setText("Pairs found: 0 / 8");
    messageLabel->setText("Ready to play? Good luck!");

    for (int i = 0; i < cardButtons.size(); i++) {
        cardButtons[i]->setText("");
        styleClosedCard(cardButtons[i]);
        cardButtons[i]->setEnabled(false);
    }
}

void MemoryGame::startGame()
{
    reset();
    std::random_device rd;
    std::mt19937 generator(rd());

    std::shuffle(cardValues.begin(), cardValues.end(), generator);
    memorizing = true;
    startB->setEnabled(false);
    messageLabel->setText("Memorize the cards!");

    for (int i = 0; i < cardButtons.size(); i++) {
        cardButtons[i]->setText(cardValues[i]);
        styleOpenCard(cardButtons[i]);
    }

    QTimer::singleShot(2000, this, [this]() {
        for (int i = 0; i < cardButtons.size(); i++) {
            hideCard(i);
        }
        memorizing = false;
        startB->setEnabled(true);
        messageLabel->setText("Your turn! Find the matching pairs.");
    });
}


bool MemoryGame::canStillWin(){
    int remainingPairs = 8 - matchedPairs;
    int remainingAttempts = maxAttempts - attempts;

    return remainingPairs <= remainingAttempts;
}

void MemoryGame::showRules()
{
    QMessageBox rules(this);
    rules.setWindowTitle("How to Play");
    rules.setText(
        "Welcome to Memory Match!\n\n"
        "• Find all 8 matching pairs.\n"
        "• Click two cards per attempt.\n"
        "• Matching cards stay revealed.\n"
        "• You have 15 attempts to win.\n\n"
        "Good luck!"
        );

    styleMessageBox(&rules);
    rules.exec();
}
void MemoryGame::showVictoryMessage()
{
    QString message =
        "AMAZING! You found all 8 pairs!\n\n"
        "Attempts used: " + QString::number(attempts)
        + " / " + QString::number(maxAttempts)
        + "\n\n";

    if (attempts <= 9) {
        message += "Incredible memory! You're a genius!";
    } else if (attempts <= 12) {
        message += "Great job! You have a good memory!";
    } else {
        message += "You did it! Practice makes perfect!";
    }
    showResultDialog(this, "You Won!", message,
                     ":/images/win.png");

    askPlayAgain();
}
void MemoryGame::showGameOverMessage()
{
    QString message =
        "Oh no!\n"
        "There aren't enough attempts left to find all the pairs "
        "within your remaining attempts.\n\n"
        "You found " + QString::number(matchedPairs)
        + " out of 8 pairs.\n\n"
          "Don't worry! Every game is a new chance. "
          "Try again!";

    showResultDialog(this, "Game Over", message,
                     ":/images/lose.png");

    askPlayAgain();
}
void MemoryGame::quitGame()
{
    QMessageBox message(this);

    message.setWindowTitle("Quit Game");
    message.setText("Are you sure you want to quit?");
    message.setStandardButtons(
        QMessageBox::Yes | QMessageBox::No
        );

    message.setDefaultButton(QMessageBox::No);

    styleMessageBox(&message);

    if (message.exec() == QMessageBox::Yes) {
        close();
    }
}
void MemoryGame::askPlayAgain(){
    QMessageBox box(this);

    box.setWindowTitle("Play Again?");
    box.setText("Would you like to play another round?");
    box.setStandardButtons(
        QMessageBox::Yes | QMessageBox::No
        );
    box.setDefaultButton(QMessageBox::Yes);

    styleMessageBox(&box);

    if (box.exec() == QMessageBox::No) {
        close();
    } else {
        startB->setText("Start Again");
        reset();
    }
}