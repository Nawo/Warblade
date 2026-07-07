#ifndef INPUT_H
#define INPUT_H

#include <SFML/Window/Keyboard.hpp>

namespace Input {
    extern bool keys[sf::Keyboard::KeyCount];
    void setKey(sf::Keyboard::Key key, bool pressed);
    bool isKeyPressed(sf::Keyboard::Key key);
}

#endif
