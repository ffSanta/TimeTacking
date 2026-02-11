#include <SFML/Graphics.hpp>
#include <mui.h>

int main() {
  sf::RenderWindow window(sf::VideoMode({200, 50}), "clm");
  window.setFramerateLimit(144);
  sf::RectangleShape mouseDot({2.0f, 2.0f});
  mouseDot.setOrigin(
      {mouseDot.getSize().x / 2.0f, mouseDot.getSize().y / 2.0f});

  MUI mui;

  while (window.isOpen()) {
    mouseDot.setPosition(
        {static_cast<float>(sf::Mouse::getPosition(window).x),
         static_cast<float>(sf::Mouse::getPosition(window).y)});
    mui.update();
    mui.hover(mouseDot.getGlobalBounds());

    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>())
        window.close();
      else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
          window.close();
      } else if (const auto *MouseRelease =
                     event->getIf<sf::Event::MouseButtonReleased>()) {
        if (MouseRelease->button == sf::Mouse::Button::Left) {
          mui.event(mouseDot.getGlobalBounds());
        }
      }
    }

    window.clear();
    window.draw(mouseDot);
    mui.draw(window);
    window.display();
  }
}
