#include "Input.h"

namespace Input {
    bool keys[sf::Keyboard::KeyCount] = {false};

    void setKey(sf::Keyboard::Key key, bool pressed) {
        if (key >= 0 && key < sf::Keyboard::KeyCount) {
            keys[key] = pressed;
        }
    }

    bool isKeyPressed(sf::Keyboard::Key key) {
        if (key >= 0 && key < sf::Keyboard::KeyCount) {
            return keys[key];
        }
        return false;
    }
}
