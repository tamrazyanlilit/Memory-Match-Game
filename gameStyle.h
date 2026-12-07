#ifndef GAMESTYLE_H
#define GAMESTYLE_H

#include <QVector>
#include <QWidget>
#include <QString>

class QWidget;
class QLabel;
class QPushButton;
class QFrame;
class QMessageBox;

void applyGameStyle(
    QWidget* window,
    QLabel* title,
    QLabel* subtitle,
    QLabel* attemptsLabel,
    QLabel* pairsLabel,
    QLabel* messageLabel,
    QPushButton* startB,
    QPushButton* closeB,
    QPushButton* howToPlayB,
    QFrame* statsFrame,
    QFrame* cardsFrame,
    const QVector<QPushButton*>& cards
);
void styleClosedCard(QPushButton* card);
void styleOpenCard(QPushButton* card);
void styleMessageBox(QMessageBox* message);
void showResultDialog(QWidget* parent,
                      const QString& title,
                      const QString& message,
                      const QString& imagePath);
#endif // GAMESTYLE_H
