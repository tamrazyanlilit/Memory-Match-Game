#include <QApplication>
#include "memoryGame.h"

int main(int argc, char* argv[]){
    QApplication app(argc, argv);

    MemoryGame game;
    game.show();

    return app.exec();

}