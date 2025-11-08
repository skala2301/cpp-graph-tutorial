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

sf::FloatRect TextInput::getGlobalBounds() const {
    return this->text->getGlobalBounds();
}

sf::FloatRect TextInput::getLocalBounds() const {
    return this->text->getLocalBounds();
}

bool TextInput::evaluateBoundaries(const sf::Vector2f& point) const {
    sf::FloatRect textBounds = this->text->getLocalBounds();
    sf::Transform textInvTransform = this->text->getInverseTransform();
    return textBounds.contains(point);
}