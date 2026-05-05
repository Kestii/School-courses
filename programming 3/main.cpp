
/*
 * Author: Leevi Kesti
 * Student number: 153109162
 * Email: leevi.kesti@tuni.fi
 *
 * The program uses a graphical user interface
 * which can be used for studying added decks
 * and cards.
 * Cards and decks can be added by the user and more
 * thorough instructions can be found
 * from: instructions.txt
 */

#include "mainwindow.hh"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
