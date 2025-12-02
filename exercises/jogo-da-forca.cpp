#include<iostream>
#include<typeinfo>
#include<string>
#include<map>
#include<vector>
#include<fstream>
#include<ctime>
#include<cstdlib>
using namespace std;

string secret_word;
map<char, bool> letter_already_guessed;
vector<char> wrong_guesses;

vector<string> read_words_to_hangman() {
    ifstream file_words;
    file_words.open("palavras_para_forca.txt");

    if (file_words.is_open()) {
        int words_quantity;
        file_words >> words_quantity;

        // cout << "Number of words: " << words_quantity << endl;

        vector<string> words_to_select;

        string word;
        for (int i=0; i<words_quantity; i++) {
            file_words >> word;
            // cout << word << endl;
            words_to_select.push_back(word);
        }
        file_words.close();
        return words_to_select;
    }
    else {
        cout << "\nFail to read the file_words!\n\n";
        exit(0);
    }
}

void random_secret_word() {
    vector<string> words = read_words_to_hangman();
    
    srand(time(NULL));
    int index = rand() & words.size();

   secret_word = words[index];
}

bool check_guess_in_secret_word(char guess) {

    for(char letter : secret_word) {
        if (guess == letter) {
            return true;
        }
    }
    return false;
}

bool check_word_incomplete() {
    for(char letter : secret_word) {
        if(!letter_already_guessed[letter]) {
            return true;
        }
    }
    return false;
}

bool check_is_alive() {
    return wrong_guesses.size() < 5;
}

void initial_message() {
    cout << "********************************\n";
    cout << "*      Welcome to Hangman!     *\n";
    cout << "********************************\n";
}

void show_wrong_guesses() {
    cout << "\n\nWrong guesses: ";
    for(char letter : wrong_guesses) {
        cout << letter << " ";
    }
}

void show_secret_word() {
    for(char letter : secret_word) {
        if (letter_already_guessed[letter]) {
            cout << letter << " ";
        }
        else {
            cout << "_ ";
        }
    }
}

void check_guess(char guess) {
    cout << "\n\nTry to guess a letter: ";
    cin >> guess;

    if (check_guess_in_secret_word(guess)) {
        cout << "\nYou got it right! The letter \"" << guess << "\" is in the secret word.\n\n";
        letter_already_guessed[guess] = true;
    }
    else {
        cout << "\nWrong guess! The letter \"" << guess << "\" isn't in the secret word.\n\n";
        wrong_guesses.push_back(guess);
    }
}

void adding_new_word() {
    cout << "\nWhat is the new word? (Please send with ALL CAPS)"; 
    
    string new_word;
    cin >> new_word;

    cout << "The new word is " << endl;

}

void finishing_the_game() {
    cout << "The secret word was " << secret_word << "!";

    if (!check_word_incomplete()) {
        cout << "\nGood job! You got the right answer!";
        cout << "\nYou won the game!\n";
        
        cout << "\nDo you want to add a new word to the game? (Y/N)\n";
        char quest;
        if (quest == 'Y') {
            adding_new_word();
        }
    }
    else {cout << "\nNo more attempts left! \nYou lost the game!\n";}
}

int main() {

    initial_message();

    read_words_to_hangman();

    random_secret_word();
    
    char guess;

    cout << "\nCan you guess the secret word?\n\n"; 

    while (check_word_incomplete() && check_is_alive()) {
        
        show_secret_word();

        show_wrong_guesses();

        check_guess(guess);

        cout << "***********************************************************\n";
    }

    finishing_the_game();

}
