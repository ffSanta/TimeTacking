#include "ui.h"
#include <iostream>

UI::UI(sf::Vector2f size, sf::Vector2f pos)
    : _size(size), _pos(pos), text(font) {

  box = new sf::RectangleShape(_size);
  box->setPosition(_pos);
  if (!font.openFromFile("../fonts/OS-LI.ttf")) {
    std::cout << "CANT LOAD FONT!!\n";
  }
  text.setString("TEST");
  text.setCharacterSize(24);
  textSetPos();
}

UI::~UI() { delete this->box; }

void UI::draw(sf::RenderTarget &window) {
  window.draw(*box);
  window.draw(text);
}

void UI::textSetPos() {
  text.setOrigin(
      {text.getLocalBounds().size.x / 2.0f, text.getLocalBounds().size.y});
  text.setPosition(
      {_pos.x + box->getSize().x / 2.0f, _pos.y + box->getSize().y / 2.0f});
}

void UI::setColor(sf::Color c) {
  box->setFillColor(c);
  _color = c;
}

sf::FloatRect UI::getBound() const { return this->box->getGlobalBounds(); }

void UI::setText(std::string s) {
  text.setString(s);
  textSetPos();
}

void UI::hover() { box->setFillColor(sf::Color(66, 66, 66)); }
