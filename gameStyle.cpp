#include "gameStyle.h"
#include <QWidget>
#include <QPalette>
#include <QLabel>
#include <QPushButton>
#include <QFont>
#include <QColor>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QDialog>
#include <QPixmap>
#include <QObject>
#include <QDialogButtonBox>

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
    )
{
    QPalette windowPalette = window->palette();
    windowPalette.setColor(QPalette::Window, QColor(252, 238, 250));
    window->setPalette(windowPalette);
    window->setAutoFillBackground(true);

    QPalette titlePallete = title->palette();
    titlePallete.setColor(QPalette::WindowText, QColor(67, 9, 46));
    title->setPalette(titlePallete);

    QFont titleFont("Noteworthy", 48, QFont::Bold);
    title->setFont(titleFont);

    QPalette subtitlePallete = subtitle->palette();
    subtitlePallete.setColor(QPalette::WindowText, QColor(67, 9, 46));
    subtitle->setPalette(subtitlePallete);

    QFont subtitleFont("Georgia", 18);
    subtitle->setFont(subtitleFont);

    QPalette counterPalette = attemptsLabel->palette();
    counterPalette.setColor(QPalette::WindowText, QColor(67, 9, 46));

    attemptsLabel->setPalette(counterPalette);
    pairsLabel->setPalette(counterPalette);

    QFont counterFont("Georgia", 18, QFont::Bold);
    attemptsLabel->setFont(counterFont);
    pairsLabel->setFont(counterFont);

    QPalette messagePalette = messageLabel->palette();
    messagePalette.setColor(QPalette::WindowText, QColor(108, 67, 94));
    messageLabel->setPalette(messagePalette);

    QFont messageFont("Georgia", 12, QFont::Bold);
    messageLabel->setFont(messageFont);

    for(int i = 0; i < cards.size(); i++){
        styleClosedCard(cards[i]);

        QFont cardFont("Georgia", 24);
        cards[i]->setFont(cardFont);
    }

    startB->setFont(QFont("Georgia", 17, QFont::Bold));

    startB->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(94, 71, 119);"
        "color: rgb(250, 250, 250);"
        "border: 2px solid #42275C;"
        "border-radius: 8px;"
        "padding: 6px;"
        "}"
        );

    // QPalette smallButtonP = howToPlayB->palette();
    // smallButtonP.setColor(QPalette::Button, QColor(39, 9, 32));
    // smallButtonP.setColor(QPalette::ButtonText, QColor(240, 240, 240));

    // howToPlayB->setPalette(smallButtonP);
    // closeB->setPalette(smallButtonP);

    //howToPlayB->setAutoFillBackground(true);
    //closeB->setAutoFillBackground(true);



    //QFont smallButtonFont("Georgia", 10);
    //howToPlayB->setFont(smallButtonFont);
    //closeB->setFont(smallButtonFont);

    howToPlayB->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(39, 9, 32);"
        "color: rgb(250, 250, 250);"
        "border: 2px solid #1C0419;"
        "border-radius: 8px;"
        "padding: 6px;"
        "}"
        );
    closeB->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(39, 9, 32);"
        "color: rgb(250, 250, 250);"
        "border: 2px solid #1C0419;"
        "border-radius: 8px;"
        "padding: 6px;"
        "}"
        );
    cardsFrame->setStyleSheet(
        "QFrame {"
        "background-color: rgb(250, 225, 242);"
        "border: 2px solid #D8CADB;"
        "border-radius: 8px;"
        "padding: 6px;"
        "}"
        );

    QPalette statsPalette = statsFrame->palette();
    statsPalette.setColor(QPalette::Window, QColor(230, 226, 250));

    statsFrame->setPalette(statsPalette);
    statsFrame->setAutoFillBackground(true);
}
void styleClosedCard(QPushButton* card){
    // QPalette cardPalette = card->palette();
    // cardPalette.setColor(QPalette::Button, QColor(160, 95, 155));

    // card->setPalette(cardPalette);
    // card->setAutoFillBackground(true);
    card->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(160, 95, 155);"
        "color: rgb(250, 250, 250);"
        "border: 2px solid #592054;"
        "border-radius: 10px;"
        "padding: 6px;"
        "}"
        );
}
void styleOpenCard(QPushButton* card)
{
    // QPalette cardPalette = card->palette();
    // cardPalette.setColor(QPalette::Button, QColor(243, 177, 225));

    // card->setPalette(cardPalette);
    // card->setAutoFillBackground(true);
    card->setStyleSheet(
        "QPushButton {"
        "font-size: 38px;"
        "background-color: rgb(243, 177, 225);"
        "color: rgb(250, 250, 250);"
        "border: 2px solid #A35084;"
        "border-radius: 10px;"
        "padding: 6px;"
        "}"
        );

}
void styleMessageBox(QMessageBox* message)
{
    message->setStyleSheet(
        "QMessageBox {"
        "    background-color: rgb(230, 226, 250);"
        "}"
        "QLabel {"
        "    color: rgb(73, 52, 92);"
        "    font-family: Georgia;"
        "    font-size: 14px;"
        "}"
        "QPushButton {"
        "    background-color: rgb(160, 95, 155);"
        "    color: white;"
        "    font-family: Georgia;"
        "}"
        "QPushButton:default {"
        "    background-color: rgb(200, 95, 170);"
        "}"
        );

    QLabel* label = message->findChild<QLabel*>();

    if (label) {
        label->setAlignment(Qt::AlignCenter);
        label->setMinimumWidth(300);
    }

    QDialogButtonBox* buttonBox =
        message->findChild<QDialogButtonBox*>();

    if (buttonBox) {
        buttonBox->setCenterButtons(true);
    }
}

void showResultDialog(QWidget* parent,
                      const QString& title,
                      const QString& message,
                      const QString& imagePath)
{
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setFixedSize(600, 600);

    QLabel* imageLabel = new QLabel;
    QPixmap image(imagePath);

    imageLabel->setPixmap(
        image.scaled(400, 400,
                     Qt::IgnoreAspectRatio,
                     Qt::SmoothTransformation)
        );
    imageLabel->setAlignment(Qt::AlignCenter);

    QLabel* messageLabel = new QLabel(message);
    messageLabel->setAlignment(Qt::AlignCenter);
    messageLabel->setWordWrap(true);

    QPushButton* okB = new QPushButton("OK");
    okB->setFixedSize(100, 38);

    QVBoxLayout* layout = new QVBoxLayout;
    layout->addWidget(imageLabel);
    layout->addWidget(messageLabel);
    layout->addWidget(okB, 0, Qt::AlignCenter);

    dialog.setLayout(layout);

    dialog.setStyleSheet(
        "QDialog { background-color: rgb(255, 255, 255); }"
        "QLabel {"
        " color: rgb(73, 52, 92);"
        " font-family: Georgia;"
        " font-size: 14px;"
        "}"
        "QPushButton {"
        " background-color: rgb(160, 95, 155);"
        " color: white;"
        " font-family: Georgia;"
        " padding: 8px 20px;"
        " border: none;"
        " border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        " background-color: rgb(133, 75, 131);"
        "}"
        );

    QObject::connect(okB, &QPushButton::clicked,
            &dialog, &QDialog::accept);

    dialog.exec();
}
