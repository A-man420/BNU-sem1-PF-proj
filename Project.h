#pragma once
#ifndef PF_PROJECT_PROJECT_H
#define PF_PROJECT_PROJECT_H
#include <cctype>  // for alphanumeric check
#include <chrono>  //for times
#include <cstdlib> //For rand() & srand() & system & RAND_MAX
#include <ctime>   //for time()
#include <fstream>
#include <iostream>
#include <string>
// #include <cstring>
#include <algorithm> //all_of() range
#include <format>    //formated output, chose this over <sstream>
// #include <iomanip>
//  #include <string_view> //for declarng global filename
#include <thread> // Needed for sleep_for
//   #include <memory> //smart, unique, weak, shared pointers
#include <vector>
//  #include <map>
//
//
namespace constants {
inline constexpr int ROWS(3), COLS(3); // game board dimensions
inline constexpr char EMPTY('*');
inline constexpr const char *SCORE_FILE = "Scores.txt";

inline static constexpr int winLines[8][3][2] = {// Row
                                                 {{1, 1}, {1, 2}, {1, 3}},
                                                 {{2, 1}, {2, 2}, {2, 3}},
                                                 {{3, 1}, {3, 2}, {3, 3}},
                                                 // Column
                                                 {{1, 1}, {2, 1}, {3, 1}},
                                                 {{1, 2}, {2, 2}, {3, 2}},
                                                 {{1, 3}, {2, 3}, {3, 3}},
                                                 // Diag
                                                 {{1, 1}, {2, 2}, {3, 3}},
                                                 {{1, 3}, {2, 2}, {3, 1}}};
// NOTE: 8 winning lines, from 24 penultimate state

struct PlrInfo {
  std::string name;
  int win = 0, loss = 0, draw = 0;
};
} // namespace constants

inline void ClearConsole() {
#if defined(_WIN32)
  /* macro to detect Windows NT family OS
   if on windows, spawn powershell and clear screen*/
  system("cls");
#elif defined(__APPLE__) || defined(__linux__) || defined(BSD)
  system("clear");
  /* if on UNIX like systems uses glibc/musl/equivilant to spawn
   zsh/bash/sh and clear console */

#endif
}

inline std::string GetUser() {
  std::string user;
  bool valid(false);
  std::cout
      << "Enter your Username. alphanumeric & underscores only no spaces:";

  while (!valid) {
    std::cin >> user;
    // Check input contains only alphanumeric chars & !spaces
    valid = all_of(user.begin(), user.end(), [](char c) {
      return std::isalnum(c) || c == '_' && c != ' ';
    });
  }
  return user;
}

inline const char AskCharacter() {
  char Player_Char;
  std::cout << "Choose what Character you wish to play as:\n"
            << "1.\t'X'\n2.\t'O'\n"
            << "(1/2)?: ";

  do {
    std::cin >> Player_Char;
    if (Player_Char != '1' && Player_Char != '2') {
      std::cout << "Invalid choice. retry.";
    }
    ClearConsole();

  } while (Player_Char != '1' && Player_Char != '2');

  return (Player_Char == '1') ? 'X' : 'O';
}

// game function prototyprs
//
void ShowBoard(char B[4][4]);
void PlrMov(char B[4][4], char Plr_Char);
void BotMov(char B[4][4], char Bot_Char);
char CheckWin(char B[4][4], char Plr_Char, char Bot_Char);
void hint(char B[4][4], const char Plr_char, const char Bot_Char);

// file handling
bool Compare(const constants::PlrInfo A, const constants::PlrInfo B);
void leaderboard();
std::vector<constants::PlrInfo> ReadScores();
void AppendScore(char result, const std::string &usr);
void NewScore(const std::vector<constants::PlrInfo> &vec);

#endif // PF_PROJECT_PROJECT_H
// 100+ line header ┌( ಠ_ಠ)┘
