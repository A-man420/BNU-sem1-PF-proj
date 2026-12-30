#include "Project.h"
#include <ostream>
using namespace std;
int main() {
  srand(time(0));
  /*NOTE: srand() seeds the random number generator
  time(0) returns human readable time from
  the current UNIX epoch timestamp*/

  // vector<constants::PlrInfo> scores(ReadScores());//vectro of all scoes
  int hints(3);
  // TODO: make runtime testing less annoyingly?

  const char Player_Char = AskCharacter();
  const char Bot_Char = (Player_Char == 'X') ? 'O' : 'X';
  const string Username = GetUser();

  for (;;) {
    char board[4][4];
    for (int r = 0; r < 4; ++r) {
      for (int c = 0; c < 4; ++c) {
        board[r][c] = constants::EMPTY; // make it empty every round
      }
    }

    char choice, result(constants::EMPTY);
    cout << "Would you like to play (Y/N)? ";
    do {
      cin >> choice;
      choice = toupper(choice);
      if (choice != 'Y' && choice != 'N') {
        cout << "\nInvalid. retry.\n";
        continue;
      } else
        break;
    } while (choice != 'Y' && choice != 'N');

    if (choice == 'N') {
      cout << "Quiting" << flush;
      // FIXME: flush to instantly clear buffer instead of waiting for the full
      //  summed thread delays to finish
      this_thread::sleep_for(1s); // NOTE: sleep_for for aesthetic
      cout << '.' << flush;
      this_thread::sleep_for(1s);
      cout << '.' << flush;
      this_thread::sleep_for(1s);
      cout << '.' << endl; // NOTE: endl object has flushing built in
      this_thread::sleep_for(1s);

      return 0;
    }

    while (true) {
      ShowBoard(board);
      cout << "your turn.";
      if (hints > 0) {
        cout << format(" would you like a hint (Y/N)? {} uses remain\n(useful "
                       "information not guarenteed.)",
                       hints);

        do {
          // HACK: reusing the same var twice for confirmation propmts
          cin >> choice;
          choice = toupper(choice);
          if (choice != 'Y' && choice != 'N') {
            cout << "\nInvalid. retry.\n";
            continue;
          } else
            break;
        } while (choice != 'Y' && choice != 'N');
        if (choice == 'Y') {
          hint(board, Player_Char, Bot_Char);
          hints--;
        }
      }

      PlrMov(board, Player_Char);
      result = CheckWin(board, Player_Char, Bot_Char);
      if (result != constants::EMPTY) {
        break;
      }

      // check for victories after both moves
      BotMov(board, Bot_Char);
      result = CheckWin(board, Player_Char, Bot_Char);
      if (result != constants::EMPTY) {
        break;
      }
    }
    AppendScore(result, Username);
    ShowBoard(board);
    leaderboard();
  }

  return 0;
}
