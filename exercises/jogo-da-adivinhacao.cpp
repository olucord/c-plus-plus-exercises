#include<iostream> // output and input
#include<typeinfo> // to get a type of item
#include<cstdlib> // to get rand function
using namespace std;

int main() {
    cout << "************************************" << endl;
    cout << "*    Welcome to the Guessing Game!    *" << endl;
    cout << "************************************" << endl;

    cout << "You need to guess a number between 1 and 99. Ready?" << endl;
     
    // What level
    char level;
    cout << endl << "Which level do you want to play?" << endl;
    cout << "Easy (E)" << endl;
    cout << "Intermediate (I)" << endl;
    cout << "Hard (H)" << endl;
    cin >> level;
    int max_attempts;
    
    if (level == 'E') {max_attempts = 15;}
    else if (level == 'I') {max_attempts = 10;}
    else if (level == 'H') {max_attempts = 5;}
            
    // game config the secret number
    srand(time(NULL));
    const int SECRET_NUMBER = rand() % 100;
    
    // start the game
    bool wrong_answer = true;
    double points = 1000.0;

    for (int attempt = 1; attempt < max_attempts + 1; attempt++)
    {
        cout << endl << attempt << " attemp:" << endl;
        cout << "What is the secret number? " << endl;
        int player_guess;
        cin >> player_guess;
        
        points = points - abs((SECRET_NUMBER - player_guess)/2.0);
        
        if (player_guess == SECRET_NUMBER) {
            cout << endl << "Good job! You got it right! The secret number is " << SECRET_NUMBER << "!" << endl;
            cout << "You got the right answer in " << attempt << " attempts!" << endl;
            cout.precision(2);
            cout << fixed;
            cout << "Score: You get " << points << " points!" << endl;
            wrong_answer = false;
            break;
        }
        else if (player_guess < SECRET_NUMBER) {
            cout << endl << player_guess <<" is less than the secret number. Try again." << endl;
            
        }
        else {
            cout << endl << player_guess <<" is greater than the secret number. Try again." << endl;
        }
    }
    cout << endl << "Game over" << endl;
    if (wrong_answer) {
        cout << "You lost the game!" << endl;
        cout << "The secret number was " << SECRET_NUMBER << "." << endl; 
    }
    else {
        cout << "You won the game!" << endl;
    }
}