#include "Project.h"
using namespace std;
// this file has gameplay related functions

char CheckWin(char (*B)[4], char Plr_Char,
              char Bot_Char) { // uses winning lines arr

  for (short i(0); i < 8; i++) {
    short bot(0), plr(0);

    for (short j(0); j < 3; j++) {
      int r(constants::winLines[i][j][0]), c(constants::winLines[i][j][1]);
      (B[r][c] == Bot_Char) ? bot++ : (B[r][c] == Plr_Char) ? plr++ : plr;
    }

    if (bot == 3) {
      return 'L';
    }
    if (plr == 3) {
      return 'W'; // var swap bugfix -_-
    }
  }

  for (int r = 1; r <= 3; ++r) {
    for (int c = 1; c <= 3; ++c) {
      if (B[r][c] == constants::EMPTY)
        return constants::EMPTY;
    }
  }
  return 'D';
}

void PlrMov(char (*B)[4], char Plr_Char) {
  int row, col;
  bool valid(true);

  do {
    cout << "Enter a valid empty row & col: ";
    cin >> row >> col;

    // FIXME: edge case handling, non num input
    //

    if (cin.fail()) {
      cin.clear();
      cin.ignore(100, '\n');
      valid = false;
      cout << "invalid retry";
      continue;
    }

    if (row < 1 || row > constants::ROWS || col < 1 || col > constants::COLS ||
        B[row][col] != constants::EMPTY) {
      cout << "Invalid move. retry." << endl;
      valid = false;
    } else {
      B[row][col] = Plr_Char;
      valid = true;
    }
  } while (!valid);
}

void BotMov(char (*B)[4], char Bot_Char) { // uses winning lines arr
  // 8 winning lines, from 24 penultimate states
  int score[4][4] = {};       // prefrancees arr for bot placements
  int blockR(-1), blockC(-1); // the coordinates where a player win can be block

  for (int i(0); i < 8; i++) {
    int bot(0), plr(0), emp(0), empR(-1), empC(-1);
    for (int j(0); j < 3; j++) {

      int r(constants::winLines[i][j][0]), c(constants::winLines[i][j][1]);

      if (B[r][c] == Bot_Char) {
        bot++;
      } else if (B[r][c] == constants::EMPTY) {
        emp++;
        empR = r, empC = c;
      } else {
        plr++;
      }
    }

    // NOTE: if theres an instant win condition available, take it
    if (bot == 2 && emp == 1) {
      B[empR][empC] = Bot_Char;
      return;
    }

    // NOTE: else prepare to block a player win if present
    if (plr == 2 && emp == 1) {
      blockR = empR, blockC = empC;
    }

    if (plr == 0 && emp != 0) { // check for   untaken line
      for (int j(0); j < 3; j++) {
        int r(constants::winLines[i][j][0]), c(constants::winLines[i][j][1]);
        if (B[r][c] == constants::EMPTY)
          score[r][c] += bot + 1;
        /*NOTE: bot+*+* gets 2 preferance points for next move
         *+*+* gets 1 point of preferance*/
      }
    }
  }

  // block player win
  float blockChance = 0.7f; // 70% percent, tune for difficulty
  // TODO: compile time difficulty. make runtime?
  if (blockR != -1 && (static_cast<float>(rand()) / RAND_MAX) < blockChance) {
    B[blockR][blockC] = Bot_Char;

    return;
  }

  /*TODO: coin flip for a corner or center start as thewse
   * seem to be the most strong starters.*/

  int ties(0), best(-1), pR(-1), pC(-1);
  for (int r(1); r <= 3; r++) {
    for (int c(1); c <= (3); c++) {
      if (B[r][c] == constants::EMPTY) {
        if (score[r][c] > best) {
          best = score[r][c], ties = 1, pR = r, pC = c;
          // FIXME: pR pC = 1 causing bot to do overides
          //

        } else if (score[r][c] == best && rand() % ++ties == 0) {
          pR = r, pC = c;
          /*NOTE: tie breaker for multiple scores with same preferance
          if the random equation is true, the current tied cell replaces
          the previous coordinates. the pre-incriment represents current score,
          and goes up for all future random rolls unless the true branch above
          resets it on finding a higher max*/
        }
      }
    }
  }
  if (pR != -1)
    B[pR][pC] = Bot_Char;
}
