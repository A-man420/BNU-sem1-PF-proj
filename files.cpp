/* TODO: organise all the file handling stuf heer Dec 20
 * having everything in tictactoe.cpp was becomin a nightmare*/
#include "Project.h"
using namespace std;

// NOTE: file not found unneeded, ReadScores returns an empty vector on FnF
//  NewScore will just create it on the ofstrem line

// TODO: make a single function for read, write & append via fstream obj?
//
vector<constants::PlrInfo> ReadScores() {
  vector<constants::PlrInfo> vec;
  ifstream file(constants::SCORE_FILE);
  constants::PlrInfo R;

  while (file >> R.name >> R.win >> R.loss >> R.draw) { // while not EOF
    vec.push_back(R);
  }

  return vec;
} // NOTE: all scores
// FIXME: fixed global const file being string_view, which is invalid argument
// for fstream objects

void NewScore(const std::vector<constants::PlrInfo> &vec) {
  ofstream file(constants::SCORE_FILE);

  for (short i(0); i < static_cast<short>(vec.size()); i++) {
    file << vec[i].name << ' ' << vec[i].win << ' ' << vec[i].loss << ' '
         << vec[i].draw << '\n';
  }
}

// NOTE: result is win loss or draw
void AppendScore(char result, const std::string &usr) {
  vector<constants::PlrInfo> vec = ReadScores();
  int index(-1); // user line
  for (int i(0); i < static_cast<int>(vec.size()); i++) {
    if (vec[i].name == usr) {
      index = i;
      break;
    }
  }

  // user not in file
  if (index == -1) {
    constants::PlrInfo plr{usr, 0, 0, 0};
    vec.push_back(plr);
    index = static_cast<int>(vec.size()) - 1;
  }

  switch (result) {
  case 'W': {
    vec[index].win++;
    break;
  }
  case 'L': {
    vec[index].loss++;
    break;
  }
  case 'D': {
    vec[index].draw++;
    break;
  }
  default: {
    cout << "how did we even get here :_(";
  }
  }

  NewScore(vec);
  // NOTE: pass by ref, vec shouldnt be mutable as a copy atp
  // especically as Ostream is being used instead of append. every roudn the
  // whole score file is read, saved in stack mem vector, adjusted and
  // overwrites save file at the end
};

bool Compare(const constants::PlrInfo A, const constants::PlrInfo B) {
  bool result;
  if (A.win != B.win) {
    result = A.win > B.win; // NOTE: check a is always bigger per sort() syntax
    return result;
  } else {
    result = A.loss <
             B.loss; // NOTE: else chec if it has lower losses for tie breaking
    return result;
  }
}

void leaderboard() {
  vector<constants::PlrInfo> vec(ReadScores());
  sort(vec.begin(), vec.end(), Compare);
  if (vec.empty()) {
    cout << "No scores in reocrd";
    return;
  } else {
    cout << "\n\t=== TOP PLAYERS ===\t\n";
    for (int i(0); i < static_cast<int>(vec.size()) && i < 3; i++) {

      cout << format("{}: {} W: {}, L: {}, D: {}\n", i + 1, vec[i].name,
                     vec[i].win, vec[i].loss, vec[i].draw);
    }
  }
}
