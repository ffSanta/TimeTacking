#pragma once
#include "ui.h"
#include <sqlite3.h>

class MUI {

  UI *start;
  sf::Clock clock;
  float prevTime = 0;
  int hour = 0, minue = 0, second = 0;

  UI *sBut;
  UI *save;
  UI *loc;

  //sqlite3 
  const char* fileName = "MYDB.db"; 

  void sqliteInit();

public:
  MUI();
  ~MUI();
  void update();
  void event(sf::FloatRect bound);
  void draw(sf::RenderTarget &window);
  void hover(sf::FloatRect bound);
};
