#include "Project.h"
using namespace std;
/*HACK:more spliting of tictactoe.cpp
(╯°□°）╯︵ ┻━┻*/

void hint(char (*B)[4], const char Plr_Char,
          const char Bot_Char) { // uses winning lines arr

  for (int i(0); i < 8; i++) {
    int plr(0), bot(0), r, c;
    for (int j(0); j < 3; j++) {
      r = constants::winLines[i][j][0], c = constants::winLines[i][j][1];
      if (B[r][c] == Plr_Char) {
        plr++;
      } else if (B[r][c] == Bot_Char) {
        bot++;
      }
    }

    if (bot == 2 && plr != 1) {
      cout << format("Bot is about to win near Row {} & Col {}!\n", r, c);
      return;
    }
    if (bot != 1 && plr == 2) {
      cout << format("You can instantly win near Row {} & Col {}!\n", r, c);
      return;
    }
    if (bot != 0) {
      cout << format(
          "One of the lines formed by Row {} & Col {} is a dead end.\n", r, c);
      return;
    }
    if (plr == 1 && bot == 0) {
      cout << format("One of the lines containing row {} & col {} may lead to "
                     "a win next turn.\n",
                     r, c);
      return;
    }
  }
  cout << "no useful info right now\n";
  return;
}
// FIXME: wrong var names fixed above. refactoring.lua nvim crashes my terminal
// -_-

// HACK: b[0][0] is ignored for better reading
void ShowBoard(char B[4][4]) {
  ClearConsole();
  cout << "\n " << B[1][1] << " || " << B[1][2] << " || "
       << B[1][constants::COLS] << "\n";
  cout << "===||===||===\n";
  cout << " " << B[2][1] << " || " << B[2][2] << " || " << B[2][constants::COLS]
       << "\n";
  cout << "===||===||===\n";
  cout << " " << B[constants::ROWS][1] << " || " << B[constants::ROWS][2]
       << " || " << B[constants::ROWS][constants::COLS] << "\n\n";
}
