#ifndef CARDWIDGET_HH
#define CARDWIDGET_HH
/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukorttien paluu / Return of Flashcards                    #
# File: cardwidget.hh                                                       #
# Description: Declares the CardWidget class interface.                     #
#                                                                           #
# Notes: * Inherits from QWidget.                                           #
#        * Used for adding cards and flipping through card definitions.     #
#                                                                           #
# Author: Leevi Kesti                                                        #
#                                                                           #
#############################################################################
*/



#include <QWidget>
#include "card.hh"
#include <QBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
class CardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CardWidget(QWidget *parent = nullptr);

    // Updates the input fields shown to the user based on the given field names.
    // @param fields Field names of the selected deck.
    void update_fields(Fields fields);

    // Updates the widget to show card definitions for flipping.
    // Clears existing input fields and prepares the flip button.
    // @param defs Definition values matching the current card's fields.
    void update_definitions(Fields defs);

    // Collects user input from line edits and emits add_card_signal.
    void add_card();

    // Shows the next definition of the current card one field at a time.
    // Cycles through all fields when the next button is pressed.
    void flip_card();
    // Updates the flip definitions after a card has been removed.
    void reset_flip();

private:
    Fields defs_;
    Fields fields_;
    size_t current_card_iterator = 0;
    QHBoxLayout* horisontal_;
    vector<QLineEdit*> line_defs_by_user_;
    QPushButton* add_card_button_;
    QVBoxLayout* vertical_;
    QHBoxLayout* horisontal2_;
    QPushButton* next_definition_;
    size_t next_card_iterator = 1;
    QString next_definition_text_;
    QLabel* current_card_definition_;
    QString current_label_text_;



signals:
    void add_card_signal(vector<string> values);
};

#endif // CARDWIDGET_HH
