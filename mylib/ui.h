#pragma once
#include <SFML/Graphics.hpp>

class UI {
  sf::RectangleShape *box;
  sf::Vector2f _size;
  sf::Vector2f _pos;
  sf::Font font;
  sf::Text text;
  sf::Color _color;
  bool _b;
  void textSetPos();

public:
  UI(sf::Vector2f size = {100.0f, 25.0f}, sf::Vector2f pos = {0.0f, 0.0f});
  ~UI();
  void draw(sf::RenderTarget &window);
  void setColor(sf::Color c);
  sf::Color getColor() { return _color; }
  sf::FloatRect getBound() const;
  void setText(std::string s);
  std::string getText() { return text.getString(); }
  bool getBool() { return _b; }
  void setBool(bool b) { _b = b; }
  void hover();
};
