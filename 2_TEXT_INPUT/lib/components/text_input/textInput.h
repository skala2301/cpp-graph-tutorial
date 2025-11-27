#ifndef TEXT_INPUT_H
#define TEXT_INPUT_H
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>
#include <iostream>

class TextInput{
    protected:
        std::unique_ptr<sf::Text> text;
    public:
        TextInput(std::string textStr,unsigned int size, sf::Font& font);

        const sf::Text& getText() const;
        void setCharacterSize(unsigned int size);
        sf::FloatRect getGlobalBounds() const;
        sf::FloatRect getLocalBounds() const;
        bool evaluateBoundaries(const sf::Vector2f& point, const sf::Vector2f& videoRatio) const;
};


#endif