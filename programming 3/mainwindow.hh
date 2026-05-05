#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukorttien paluu / Return of Flashcards                    #
# File: mainwindow.hh                                                       #
# Description: Declares the MainWindow class interface.                     #
#                                                                           #
# Notes: * Main window of the application.                                  #
#        * Handles all user interaction via the graphical interface.        #
#        * Uses DeckManager to manage decks and cards.                      #
#                                                                           #
# Author: Leevi Kesti                                                        #
#                                                                           #
#############################################################################
*/

#include <QMainWindow>
#include <QListWidget>
#include <QLabel>
#include "deckmanager.hh"
#include <QPushButton>
#include "cardwidget.hh"
#include <QBoxLayout>
using namespace std;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);


signals:
private slots:

    /* adds a deck to  deck_list_ if
    the user has given fields and deck name.
    adding happens by pressing the add_deck button in UI.
    */
    void add_deck();
    /* removes a deck from  deck_list_ if
    the user has chosen a deck by clicking existing deck in UI.
    removing happens by pressing the remove deck button in UI.
    */
    void remove_deck();
    /* displays the cards of a selected deck in ui.
     *
    */
    void display_cards();
    /* reads the command line in ui when pressed Enter button in UI.
     * Executes then the command line and reads for example a file
     * and adds the decks and cards
     * to data structures.
    */
    void read_command_line();
    /*  Card can be studied by clicking it and the card flipping can
     *  start.
     *  Calls the cardwidget class to show the card in ui if the clicked
     *  card exists.
    */
    void card_clicked();
    /* Removes the card selected in UI by pressing the remove
     * selected card button.
    */
    void remove_card_clicked();
    /* User can add more cards to a deck by giving definitions
     * to fields of the selected deck in UI.
     * Adding happens when the user presses add_card button.
    */
    void add_card_to_existing_deck(vector<string> values);
    /* Updates the card fields for adding a card when a new deck
     * is selected.
     * The ui shows the fields the user needs to give in order to
    */
    void update_add_card_fields();


private:

    // Sets up the main window by calling all setup functions.
    void setup();

    // Creates and arranges all layouts used in the main window.
    void setup_layouts();

    // Sets up the command line input field and its button.
    void setup_commandline_layout();

    // Sets up the deck and card list widgets and their labels.
    void setup_lists_layout();

    // Sets up the remove deck, remove card and quit buttons.
    void setup_buttons_layout();

    // Sets up the input fields and button for adding a new deck via UI.
    void setup_add_deck_layout_ui();

    // Connects all signals and slots used in the main window.
    void setup_connections();

    // Clears and repopulates the deck list widget from deck_manager_.
    void update_deck_list();


    QListWidget* deck_list_; // list of added decks

    DeckManager deck_manager_; // deck_manager for accessing deck manager class

    QLineEdit* command_line_;

    CardWidget* cardwidget_;

    QListWidget* card_list_;
    QLabel* card_label_;

    QPushButton* remove_card_button_;
    QLineEdit* new_deck_name_;
    QLineEdit* new_field_types_;

    QWidget* central_;
    QVBoxLayout* vertical_;
    QHBoxLayout* lists_layout_;
    QVBoxLayout* deck_list_layout_;
    QVBoxLayout* card_list_layout_;

    QHBoxLayout* buttons_layout_;
    QHBoxLayout* add_deck_layout_ui_;
    QHBoxLayout* command_line_layout_;

    QPushButton* remove_deck_button_;
    QPushButton* add_deck_button_;
    QPushButton* command_line_Button_;

    QPushButton* quit_button_;
};

#endif // MAINWINDOW_HH
