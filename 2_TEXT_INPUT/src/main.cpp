#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
#include "../lib/components/text_input/textInput.h"

//FOR THIS EXAMPLE, YOU ADD TEXT INPUT INTO A TEXT COMPONENT

int main()
{
    sf::Vector2u videoDimensions{1920u, 1080u};
    unsigned int fontSize{videoDimensions.x};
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
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            
        }
        videoDimensions = window.getSize();
        fontSize = videoDimensions.x / 5;
        text.setCharacterSize(fontSize);
        window.clear();
        window.draw(text.getText());  // Mover aquí, fuera del bucle de eventos
        window.display();
    }
}
