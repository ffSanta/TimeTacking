#include "mui.h"
#include <cmath>
#include <iostream>

static int callback(void *NotUsed, int argc, char **argv, char **azColName);
static void SQCommand(const char *, std::string);

MUI::MUI() {

  this->start = new UI({100.0f, 50.0f});
  this->sBut = new UI({100.0f, 25.0f}, {100.0f, 0.0f});
  this->save = new UI({50.0f, 25.0f}, {100.0f, 25.0f});
  this->loc = new UI({50.0f, 25.0f}, {150.0f, 25.0f});

  this->start->setColor(sf::Color(11, 11, 11));
  this->sBut->setColor(sf::Color(44, 44, 44));
  this->save->setColor(sf::Color(44, 44, 44));
  this->loc->setColor(sf::Color(44, 44, 44));

  start->setText("0 : 0 : 0");
  sBut->setText("START");
  save->setText("SAVE");
  loc->setText("LOC");
  sqliteInit();
}

MUI::~MUI() {
  delete this->start;
  delete this->sBut;
  delete this->save;
  delete this->loc;
}

void MUI::sqliteInit() {
  SQCommand(fileName, "CREATE TABLE IF NOT EXISTS TIMETACKING(date DATE , "
                      "hour INTEGER, minue INTEGER);");
  // SQCommand(fileName,"INSERT INTO"
  // " TIMETACKING(date,startTime,stopTime)VALUES(DATE(),1,2);");
}

static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
  for (int i = 0; i < argc; i++) {
    std::cout << " | " << azColName[i];
  }
  std::cout << std::endl;
  for (int i = 0; i < argc; i++) {
    std::cout << " | " << argv[i];
  }
  std::cout << std::endl;
  return 0;
}

static void SQCommand(const char *fileName, std::string s) {
  sqlite3 *db;
  char *errmsg;
  int exit = sqlite3_open(fileName, &db);
  if (exit)
    std::cout << "OPEN DATABASE FAILED" << sqlite3_errmsg(db) << std::endl;
  std::string subs = s.substr(0, 6);
  if (subs != "SELECT")
    exit = sqlite3_exec(db, s.c_str(), NULL, NULL, &errmsg);
  else
    exit = sqlite3_exec(db, s.c_str(), callback, NULL, &errmsg);
  if (exit != SQLITE_OK) {
    std::cout << "ERROR " << sqlite3_errmsg(db);
    sqlite3_free(errmsg);
  } else
    std::cout << subs << " : SUCCESS " << std::endl;
  sqlite3_close(db);
}

void MUI::update() {

  if (sBut->getBool()) {
    clock.start();
    int t = std::round(clock.getElapsedTime().asSeconds());
    if (clock.getElapsedTime().asSeconds() - prevTime >= 1) {

      second = t % 60;
      minue = t % 60 == 0 ? minue += 1 : minue;
      if (minue > 59)
        minue = 0;
      hour = t % 3600 == 0 ? hour += 1 : hour;

      std::stringstream ss;
      ss << hour << " : " << minue << " : " << second;

      start->setText(ss.str());

      prevTime = clock.getElapsedTime().asSeconds();
    }
  } else {
    clock.stop();
  }
}

void MUI::event(sf::FloatRect bound) {
  if (bound.findIntersection(start->getBound())) {
    // std::cout << "CLICK IN BOX !!\n";
  }
  if (bound.findIntersection(sBut->getBound())) {
    sBut->setBool(1 ? !sBut->getBool() : 0);
    sBut->setText(sBut->getText() == "START" ? "STOP" : "START");
  }
  if (bound.findIntersection(save->getBound())) {
    // SQCommand(fileName,"INSERT INTO TIMETACKING(date,hour,minue)VALUES(DATE(),(?),(?);");

    sqlite3* db;
    sqlite3_open(fileName, &db);

    const char* sql = "INSERT INTO TIMETACKING(date,hour,minue)VALUES(DATE(),(?),(?));";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    // Bind C++ variable "a" to SQL ?
    sqlite3_bind_int(stmt, 1, hour);
    sqlite3_bind_int(stmt, 2, minue);

    // Execute
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        std::cout << "Inserted!" << std::endl;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    hour = 0;
    minue = 0;
    second = 0;


  // SQCommand(fileName,"INSERT INTO"
  // " TIMETACKING(date,startTime,stopTime)VALUES(DATE(),1,2);");
    // std::cout << "SAVE \n";
  }
  if (bound.findIntersection(loc->getBound())) {
    SQCommand(fileName, "SELECT * FROM TIMETACKING;");
  }
}

void MUI::draw(sf::RenderTarget &window) {
  this->start->draw(window);
  this->sBut->draw(window);
  this->save->draw(window);
  this->loc->draw(window);
}

void MUI::hover(sf::FloatRect bound) {
  UI *arrUI[] = {sBut, save, loc};
  for (auto &a : arrUI) {
    if (bound.findIntersection(a->getBound())) {
      a->hover();
    } else
      a->setColor(a->getColor());
  }
}
