#include "cardwidget.hh"
#include <QPushButton>

/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukorttien paluu / Return of Flashcards                    #
# File: cardwidget.cpp                                                      #
# Description: Implements the CardWidget class.                             #
#                                                                           #
# Notes: * Implements card flipping and card addition functionality.        #
#                                                                           #
# Author: Leevi Kesti                                                       #
#                                                                           #
#############################################################################
*/


CardWidget::CardWidget(QWidget *parent)
    : QWidget{parent}
{
    vertical_ = new QVBoxLayout(this);
    horisontal_ = new QHBoxLayout();
    add_card_button_ = new QPushButton("add_card", this);
    connect(add_card_button_, &QPushButton::clicked, this, &CardWidget::add_card);
    horisontal_->addWidget(add_card_button_);
    horisontal2_ = new QHBoxLayout();
    vertical_->addLayout(horisontal_);
    vertical_->addLayout(horisontal2_);

    next_definition_ = new QPushButton(next_definition_text_, this);
    current_card_definition_ = new QLabel(current_label_text_, this);
    horisontal2_->addWidget(next_definition_);
    horisontal2_->addWidget(current_card_definition_);

    connect(next_definition_, &QPushButton::clicked, this, &CardWidget::flip_card);
}

void CardWidget::update_fields(Fields fields)
{
    for(QLineEdit* line: line_defs_by_user_){
        horisontal_->removeWidget(line);
        delete line;
    }
    line_defs_by_user_.clear();

    fields_ = fields;
    for(size_t i = 0; i < fields_.size(); i++){
        QLineEdit* line = new QLineEdit(this);
        line->setPlaceholderText(QString::fromStdString(fields_.at(i)));
        line_defs_by_user_.push_back(line);
        horisontal_->addWidget(line);
    }
}

void CardWidget::update_definitions(Fields defs)
{
    current_card_iterator = -1;
    next_card_iterator = 0;
    defs_ = defs;

    for(QLineEdit* line: line_defs_by_user_){
        horisontal_->removeWidget(line);
        delete line;
    }

    line_defs_by_user_.clear();

    for(size_t i = 0; i < fields_.size(); i++){
        QLineEdit* line = new QLineEdit(this);
        line->setPlaceholderText(QString::fromStdString(fields_.at(i)));
        line_defs_by_user_.push_back(line);
        horisontal_->addWidget(line);
    }

    if(next_card_iterator < fields_.size()){
        string text = "Show " + fields_.at(next_card_iterator);
        next_definition_text_ = QString::fromStdString(text);
    }
    else{
        next_card_iterator = 0;
        string text = "Show " + fields_.at(next_card_iterator);
        next_definition_text_ = QString::fromStdString(text);
    }
    next_definition_->setText(next_definition_text_);

}

void CardWidget::add_card()
{
    vector<string> values;
    for(auto& line: line_defs_by_user_){
        values.push_back(line->text().toStdString());
    }
    emit add_card_signal(values);


}

void CardWidget::flip_card()
{
    current_card_iterator = current_card_iterator + 1;
    if(current_card_iterator == fields_.size()){
        current_card_iterator = 0;
    }
    next_card_iterator = next_card_iterator +1;
    if(next_card_iterator == fields_.size()){
        next_card_iterator = 0;
    }
    string c = defs_.at(current_card_iterator);
    current_label_text_ = QString::fromStdString(c);
    current_card_definition_->setText(current_label_text_);

    string text = "Show " + fields_.at(next_card_iterator);
    next_definition_text_ = QString::fromStdString(text);
    next_definition_->setText(next_definition_text_);
}

void CardWidget::reset_flip()
{
    current_card_iterator = -1;
    next_card_iterator = 0;
    current_card_definition_->clear();
    next_definition_->setText("");
}
