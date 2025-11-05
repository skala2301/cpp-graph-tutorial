#include "textInput.h"


TextInput::TextInput(std::string textStr, unsigned int size, sf::Font& font)
{
    this->text = std::make_unique<sf::Text>(font);
    this->text->setString(textStr);
    this->text->setCharacterSize(size); 
    this->text->setFillColor(sf::Color::Red);
    
}

const sf::Text& TextInput::getText() const {
    return *text;
}


void TextInput::setCharacterSize(unsigned int size) {
    this->text->setCharacterSize(size);
}