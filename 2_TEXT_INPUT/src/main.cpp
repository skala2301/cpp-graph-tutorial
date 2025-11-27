#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
#include "../lib/components/text_input/textInput.h"
#include <iostream>

//FOR THIS EXAMPLE, YOU ADD TEXT INPUT INTO A TEXT COMPONENT

int main()
{
    sf::Vector2u initialVideoDimensions{920u, 600u};
    sf::Vector2u videoDimensions{initialVideoDimensions};
    sf::RectangleShape testRect({0.f,0.f});
    testRect.setOutlineColor(sf::Color::Red);
    testRect.setOutlineThickness(5);
    testRect.setFillColor(sf::Color::Transparent);
    unsigned int fontSize{videoDimensions.x/5};
    auto window = sf::RenderWindow(sf::VideoMode(videoDimensions), "CMake SFML Project");
    
    window.setFramerateLimit(144);
    sf::Font font;
    if (!font.openFromFile("../src/fonts/Alterday.otf"))
    {
        // error...
        return -1;
    }

    TextInput text("Hello World",fontSize, font);

    // sf::Text text(font);
    // text.setString("Hello world");
    // text.setCharacterSize(fontSize); // in pixels, not points!
    // text.setFillColor(sf::Color::Red);

    while (window.isOpen())
    {
        videoDimensions = window.getSize();
        sf::Vector2f videoRatio{videoDimensions.x / static_cast<float>(initialVideoDimensions.x),
                                videoDimensions.y / static_cast<float>(initialVideoDimensions.y)};
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>())
            {
                if (textEntered->unicode < 128)
                    std::cout << "ASCII character typed: " << static_cast<char>(textEntered->unicode) << std::endl;
            }

            if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouseButtonPressed->button == sf::Mouse::Button::Left)
                {

                    sf::Vector2f mousePos{mouseButtonPressed->position};
                    std::cout << "the right button was pressed" << std::endl;
                    std::cout << "mouse x: " << mousePos.x << std::endl;
                    std::cout << "mouse y: " << mousePos.y << std::endl;
                    sf::FloatRect textBounds = text.getGlobalBounds();
                    sf::FloatRect textLocalBounds = text.getLocalBounds();
                    sf::Vector2f textPosition = textBounds.position;
                    sf::Vector2f textSize = textBounds.size;
                    sf::Vector2f textLPosition = textLocalBounds.position;
                    sf::Vector2f textLSize = textLocalBounds.size;
                    testRect.setSize(textLSize);
                    testRect.setPosition(textLPosition);
                    bool isContained = text.evaluateBoundaries(mousePos, videoRatio);
                    std::cout << "is contained: " << isContained << std::endl;
                    std::cout << "text x: " << textPosition.x << std::endl;
                    std::cout << "text y: " << textPosition.y << std::endl;
                    std::cout << "text width: " << textSize.x << std::endl;
                    std::cout << "text height: " << textSize.y << std::endl;
                    std::cout << "text local x: " << textLPosition.x << std::endl;
                    std::cout << "text local y: " << textLPosition.y << std::endl;
                    std::cout << "text local width: " << textLSize.x << std::endl;
                    std::cout << "text local height: " << textLSize.y << std::endl;
                }
            }
            
        }
        
        
        fontSize = videoDimensions.x / 5;
        //text.setCharacterSize(fontSize);
        window.clear();
        window.draw(text.getText());  // Mover aquí, fuera del bucle de eventos
        window.draw(testRect);
        window.display();
    }
}
