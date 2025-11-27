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

bool TextInput::evaluateBoundaries(const sf::Vector2f& point, const sf::Vector2f& videoRatio) const {
    sf::FloatRect textBounds = this->text->getLocalBounds();
    sf::Transform textInvTransform = this->text->getInverseTransform();
    const sf::Vector2f currentPoint{point.x*videoRatio.x, point.y*videoRatio.y};
    const float* matrix = textInvTransform.getMatrix();
    constexpr size_t MATRIX_SIZE = 16;
    for (size_t i = 0; i < MATRIX_SIZE; i++) {
        std::cout << matrix[i] << " ";
    }
    return textBounds.contains(currentPoint);
}