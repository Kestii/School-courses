#include "mainwindow.hh"
#include <QVBoxLayout>
#include <QBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>

/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukorttien paluu / Return of Flashcards                    #
# File: mainwindow.cpp                                                      #
# Description: Implements the MainWindow class.                             #
#                                                                           #
# Notes: * Implements the graphical user interface for the flashcard        #
#          application.                                                     #
#        * Connects UI elements to DeckManager operations.                  #
#          * Connects UI elements to the cardwidget class.                  #
#                                                                           #
# Author: Leevi Kesti                                                       #
#                                                                           #
#############################################################################
*/

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
{
    setup();

}


void MainWindow::add_deck()
{
    string fields = new_field_types_->text().toStdString();
    vector<string> fieldss = split(fields, ' ');
    string name = new_deck_name_->text().toStdString();

    if(name == ""){
        return;
    }
    if(fields.empty()){
        return;
    }
    deck_manager_.add_deck(name, fieldss);
    update_deck_list();
}


void MainWindow::setup()
{
    cardwidget_ = new CardWidget(this);
    cardwidget_->hide();
    setup_layouts();

    setup_commandline_layout();
    setup_add_deck_layout_ui();
    setup_buttons_layout();
    setup_lists_layout();
    setup_connections();
}

void MainWindow::setup_layouts()
{

    // setup the main layout to the centre.
    central_ = new QWidget(this);
    setCentralWidget(central_);
    // create the main layout vertical_ for the elements to use later.
    vertical_ = new QVBoxLayout(central_);

    // create layout for using the command line (uploading files)
    command_line_layout_ = new QHBoxLayout();

    // create the layout for decks and cards to be shown in this (left = decks, right = cards)
    lists_layout_ = new QHBoxLayout();
    deck_list_layout_ = new QVBoxLayout();
    card_list_layout_ = new QVBoxLayout();

    // create the layout for the remove deck and remove card and quit buttons.
    buttons_layout_ = new QHBoxLayout();

    // create the layout for adding a new deck from ui.
    add_deck_layout_ui_ = new QHBoxLayout();

    lists_layout_->addLayout(deck_list_layout_);
    lists_layout_->addLayout(card_list_layout_);

    // add the layouts.
    vertical_->addLayout(command_line_layout_);
    vertical_->addLayout(lists_layout_);
    vertical_->addLayout(buttons_layout_);
    vertical_->addLayout(add_deck_layout_ui_);
    vertical_->addWidget(cardwidget_);

}

void MainWindow::setup_commandline_layout()
{
    command_line_ = new QLineEdit(this);
    command_line_->setPlaceholderText("Command_line");
    command_line_Button_ = new QPushButton("Enter", this);
    command_line_layout_->addWidget(command_line_);
    command_line_layout_->addWidget(command_line_Button_);
}

void MainWindow::setup_lists_layout()
{

    deck_list_ = new QListWidget(this); // create the list for decks
    QLabel* deck_list_label = new QLabel(this);
    deck_list_label->setText("Decks:");
    update_deck_list(); // updates the deck list to be displayed

    card_label_ = new QLabel(this);
    card_list_layout_->addWidget(card_label_);

    card_list_ = new QListWidget(this);
    card_list_layout_->addWidget(card_list_);

    deck_list_layout_->addWidget(deck_list_label);
    deck_list_layout_->addWidget(deck_list_);

}

void MainWindow::setup_buttons_layout()
{

    remove_deck_button_ = new QPushButton("Remove selected deck", this);
    quit_button_ = new QPushButton("Quit", this);
    remove_card_button_ = new QPushButton("Remove selected card", this);


    buttons_layout_->addWidget(remove_deck_button_);
    buttons_layout_->addWidget(remove_card_button_);
    buttons_layout_->addWidget(quit_button_);

}

void MainWindow::setup_add_deck_layout_ui()
{

    add_deck_button_ = new QPushButton("Add new deck", this);

    new_deck_name_ = new QLineEdit(this);
    new_deck_name_->setPlaceholderText("Enter the decks name");

    new_field_types_ = new QLineEdit(this);
    new_field_types_->setPlaceholderText("Enter the field types separated by ' '");


    add_deck_layout_ui_->addWidget(new_deck_name_);
    add_deck_layout_ui_->addWidget(new_field_types_);
    add_deck_layout_ui_->addWidget(add_deck_button_);

}

void MainWindow::setup_connections()
{
    connect(remove_deck_button_, &QPushButton::clicked, this, &MainWindow::remove_deck);
    connect(add_deck_button_, &QPushButton::clicked, this, &MainWindow::add_deck);
    connect(command_line_Button_, &QPushButton::clicked,this, &MainWindow::read_command_line);
    connect(deck_list_, &QListWidget::itemClicked, this, &MainWindow::display_cards);
    connect(card_list_, &QListWidget::itemClicked, this, &MainWindow::card_clicked);
    connect(cardwidget_, &CardWidget::add_card_signal, this, &MainWindow::add_card_to_existing_deck);
    connect(remove_card_button_, &QPushButton::clicked, this, &MainWindow::remove_card_clicked);
    connect(deck_list_, &QListWidget::itemClicked, this, &MainWindow::update_add_card_fields);
    connect(quit_button_, &QPushButton::clicked, this, &MainWindow::close);

}

void MainWindow::update_deck_list()
{
    deck_list_->clear();
    for(const string& name : deck_manager_.get_deck_names()){
        deck_list_->addItem(QString::fromStdString(name));
    }
}

void MainWindow::add_card_to_existing_deck(vector<string> values)
{
    QListWidgetItem* selected_deck = deck_list_->currentItem();
    if(selected_deck == nullptr){
        return;
    }
    else{
        string selected_deck_name = selected_deck->text().toStdString();
        shared_ptr<Deck> deck = deck_manager_.get_deck(selected_deck_name);

        Fields defs;
        shared_ptr<Fields> fields;
        fields = deck->get_fields();
        vector<string> fields_ = *fields.get();
        deck->add_card(fields_, values);
        display_cards(); // update the card_list
    }
}

void MainWindow::update_add_card_fields()
{
    QListWidgetItem* selected_deck = deck_list_->currentItem();
    string d = selected_deck->text().toStdString();
    shared_ptr<Deck> deck = deck_manager_.get_deck(d);
    Fields f = *deck->get_fields().get();
    cardwidget_->update_fields(f);

}

void MainWindow::remove_deck()
{

    QListWidgetItem* selected_deck = deck_list_->currentItem();
    if(selected_deck == nullptr){
        return;
    }
    else{
        cardwidget_->hide();
        string selected_deck_name = selected_deck->text().toStdString();
        deck_manager_.remove_deck(selected_deck_name);
        update_deck_list();
        card_list_->clear();
        card_label_->clear();
    }
}

// displays the cards of the selected deck.
void MainWindow::display_cards()
{

    QListWidgetItem* selected_deck = deck_list_->currentItem();
    if(selected_deck == nullptr){
        return;
    }
    else{
        cardwidget_->show();
        string deck_name = selected_deck->text().toStdString();
        const QString label_text = QString::fromStdString("Showing cards from deck: " + deck_name);
        card_label_->setText(label_text);

        card_list_->clear();
        shared_ptr<Deck> deck = deck_manager_.get_deck(deck_name);
        vector<shared_ptr<Card>> cards = deck->get_cards();

        for(auto& card : cards)
        {
            Fields field_names = card->get_fields();
            Fields values;
            card->get_definitions(field_names, values);

            string card_text = "";
            for(unsigned int i = 0; i < field_names.size(); i++)
            {
                if(i > 0) card_text += " - ";
                card_text += values.at(i);
            }
            card_list_->addItem(QString::fromStdString(card_text));
        }
    }
}

void MainWindow::read_command_line()
{
    string file_name = command_line_->text().toStdString();
    deck_manager_.read_file(file_name);
    update_deck_list();
}

void MainWindow::card_clicked()
{
    QListWidgetItem* selected_card = card_list_->currentItem();
    if(selected_card == nullptr){
        return;
    }
    else{
        int index_of_current_card = card_list_->currentRow();
        shared_ptr<Deck> current_deck = deck_manager_.get_deck(
            deck_list_->currentItem()->text().toStdString()
            );
        vector<shared_ptr<Card>> cards = current_deck->get_cards();
        shared_ptr<Card> card = cards.at(index_of_current_card);
        Fields card_fields = card->get_fields();
        Fields defs;
        card->get_definitions(card_fields, defs);
        cardwidget_->update_fields(card_fields);
        cardwidget_->update_definitions(defs);
        cardwidget_->flip_card();
    }

}

void MainWindow::remove_card_clicked()
{
    QListWidgetItem* selected_card = card_list_->currentItem();
    if(selected_card == nullptr){
        return;
    }
    else{
        int index_of_current_card = card_list_->currentRow();
        shared_ptr<Deck> current_deck = deck_manager_.get_deck(
            deck_list_->currentItem()->text().toStdString()
            );
        vector<shared_ptr<Card>> cards = current_deck->get_cards();
        shared_ptr<Card> card = cards.at(index_of_current_card);
        int id = card->get_id();
        current_deck->remove_card(id);
        display_cards();
        cardwidget_->reset_flip();
    }
}
