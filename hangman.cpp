#include <iostream>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

using namespace std;

struct WordHint {
    string word;
    string hint;
};

const WordHint words[] = {
    {"computer", "A machine used to process information"},
    {"elephant", "A large animal with a trunk"},
    {"javascript", "A programming language for the web"},
    {"mountain", "A very tall natural landform"},
    {"adventure", "An exciting or unusual experience"},
    {"keyboard", "A computer or piano input device"},
    {"butterfly", "A colorful flying insect"},
    {"chocolate", "A sweet food made from cocoa"},
    {"language", "A system used for communication"},
    {"variable", "A named value in a program"},
    {"python", "A popular programming language"},
    {"window", "An opening that lets light into a room"},
    {"knife", "A kitchen tool with a sharp blade"},
    {"spatula", "A flat kitchen tool used for flipping or spreading"},
    {"whisk", "A kitchen tool used to beat eggs or mix ingredients"},
    {"kettle", "A kitchen tool used to boil water"}
};

void drawHangman(int wrongGuesses) {
    cout << "\n";
    cout << "  +---+\n";
    cout << "  |   " << (wrongGuesses >= 1 ? "|" : "") << "\n";
    cout << "  |   " << (wrongGuesses >= 1 ? "O" : "") << "\n";
    cout << "  |  " << (wrongGuesses >= 3 ? "/" : " ")
         << (wrongGuesses >= 2 ? "|" : "")
         << (wrongGuesses >= 4 ? "\\" : "") << "\n";
    cout << "  |  " << (wrongGuesses >= 5 ? "/" : " ")
         << (wrongGuesses >= 6 ? "\\" : "") << "\n";
    cout << "  |\n";
    cout << "=========\n";
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    const int wordCount = sizeof(words) / sizeof(words[0]);
    WordHint selected = words[rand() % wordCount];
    string secretWord = selected.word;
    string guessedWord(secretWord.length(), '_');
    vector<char> guessedLetters;
    int wrongGuesses = 0;
    const int maximumWrongGuesses = 6;

    cout << "Hangman\n";
    cout << "Guess the word one letter at a time.\n";
    cout << "Hint: " << selected.hint << "\n";

    while (wrongGuesses < maximumWrongGuesses &&
           guessedWord.find('_') != string::npos) {
        drawHangman(wrongGuesses);

        cout << "\nWord: ";
        for (char letter : guessedWord) {
            cout << letter << ' ';
        }

        cout << "\nWrong guesses: " << wrongGuesses << "/" << maximumWrongGuesses;
        cout << "\nGuessed letters: ";
        for (char letter : guessedLetters) {
            cout << letter << ' ';
        }

        cout << "\nEnter a letter: ";
        string input;
        cin >> input;

        if (input.length() != 1 || !isalpha(static_cast<unsigned char>(input[0]))) {
            cout << "Please enter one letter.\n";
            continue;
        }

        char letter = static_cast<char>(
            tolower(static_cast<unsigned char>(input[0])));

        bool alreadyGuessed = false;
        for (char guessed : guessedLetters) {
            if (guessed == letter) {
                alreadyGuessed = true;
                break;
            }
        }
        if (alreadyGuessed) {
            cout << "You already guessed '" << letter << "'.\n";
            continue;
        }

        guessedLetters.push_back(letter);
        bool found = false;
        for (size_t i = 0; i < secretWord.length(); ++i) {
            if (secretWord[i] == letter) {
                guessedWord[i] = letter;
                found = true;
            }
        }

        if (!found) {
            ++wrongGuesses;
        }
    }

    drawHangman(wrongGuesses);
    if (guessedWord.find('_') == string::npos) {
        cout << "\nYou won! The word was: " << secretWord << "\n";
    } else {
        cout << "\nYou lost! The word was: " << secretWord << "\n";
    }

    return 0;
}
