#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>

using namespace std;

// ==========================================
// INTEGRATED STUDENT GAMES, QUIZ AND
// BUDGET MANAGEMENT SYSTEM (ISGQBMS)
// ==========================================

// ---------- CONSTANTS ----------

const int MAX_TRANSACTIONS = 100;
const int MAX_QUESTIONS = 6;

// ---------- STRUCTURES ----------

struct Transaction {
    string type;
    double amount;
    string description;
};

struct Question {
    string question;
    string options[4];
    int correctAnswer;
};

// ---------- GLOBAL VARIABLES ----------

Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;

// ---------- INPUT FUNCTIONS ----------

int readInt(string message, int min, int max) {
    int value;
    string line;
    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra)
            && value >= min && value <= max) {
            return value;
        }

        cout << "Invalid input. Try again.\n";
    }
}

double readAmount(string message) {
    double value;
    string line;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra)
            && value > 0) {
            return value;
        }

        cout << "Enter a valid amount greater than zero.\n";
    }
}

string readText(string message) {
    string value;

    while (true) {
        cout << message;
        getline(cin, value);

        if (!value.empty()) {
            // Prevent breaking the file format
            for (int i = 0; i < (int)value.length(); i++) {
                if (value[i] == '|')
                    value[i] = '/';
            }
            return value;
        }

        cout << "Input cannot be empty.\n";
    }
}

// ==========================================
// MODULE 1: TIC-TAC-TOE
// ==========================================

void displayBoard(char board[3][3]) {
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        cout << " ";

        for (int j = 0; j < 3; j++) {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << "\n";

        if (i < 2)
            cout << "---+---+---\n";
    }

    cout << "\n";
}

char checkWinner(char board[3][3]) {

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == board[1][j] &&
            board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {
        return board[0][0];
    }

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return ' ';
}

void playTicTacToe() {

    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    char currentPlayer = 'X';
    char winner = ' ';
    int moves = 0;

    cout << "\n========== TIC-TAC-TOE ==========\n";
    cout << "Player 1: X\n";
    cout << "Player 2: O\n";

    while (moves < 9) {

        displayBoard(board);

        cout << "Player " << currentPlayer << "'s turn.\n";

        int position = readInt(
            "Choose a position (1-9): ", 1, 9
        );

        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {

            cout << "That position is already occupied!\n";
            continue;
        }

        board[row][col] = currentPlayer;
        moves++;

        winner = checkWinner(board);

        if (winner != ' ')
            break;
    currentPlayer =
            (currentPlayer == 'X') ? 'O' : 'X';
    }

    displayBoard(board);

    if (winner != ' ') {
        cout << "Congratulations! Player "
             << winner << " wins!\n";
    }
    else {
        cout << "The game is a draw!\n";
    }

    cout << "Game finished.\n";
}

// ==========================================
// MODULE 2: SMART QUIZ CHALLENGE
// ==========================================

void displayQuizInstructions() {
    cout << "\n========== QUIZ INSTRUCTIONS ==========\n";
    cout << "1. There are " << MAX_QUESTIONS
         << " questions.\n";
    cout << "2. Each correct answer gives 1 point.\n";
    cout << "3. Choose an answer from 1 to 4.\n";
    cout << "4. Your final score will be displayed.\n";
}

void saveQuizScore(string name, int score) {

    ofstream file("quiz_scores.txt", ios::app);

    if (file.is_open()) {
        file << name << "|" << score
             << "|" << MAX_QUESTIONS << "\n";

        file.close();
        cout << "Quiz result saved successfully.\n";
    }
    else {
        cout << "Unable to save quiz result.\n";
    }
}

void displayQuizHistory() {

    ifstream file("quiz_scores.txt");

    if (!file.is_open()) {
        cout << "\nNo quiz history available yet.\n";
        return;
    }

    string line;
    string name;
    string score;
    string total;

    cout << "\n========== QUIZ SCORE HISTORY ==========\n";

    bool found = false;

    while (getline(file, line)) {

        stringstream ss(line);

        getline(ss, name, '|');
        getline(ss, score, '|');
        getline(ss, total);

        if (score.empty() || total.empty())
            continue;

        found = true;

        cout << "Student: " << name
             << " | Score: " << score
             << "/" << total << "\n";
    }

    if (!found)
        cout << "No quiz results available.\n";

    file.close();
}

void startQuiz() {

    Question questions[MAX_QUESTIONS] = {

        {
            "Which language is used to develop this project?",
            {"Python", "C++", "Java", "HTML"},
            2
        },

        {
            "Which symbol ends a C++ statement?",
            {".", ":", ";", ","},
            3
        },

        {
            "Which data type stores whole numbers?",
            {"int", "float", "double", "string"},
            1
        },

        {
            "Which keyword is used to define a function?",
            {"function", "define", "void", "return"},
            3
        },

        {
            "Which structure stores multiple values of the same type?",
            {"Array", "Function", "Loop", "Class"},
            1
        },

        {
            "Which object is commonly used to display output in C++?",
            {"cin", "cout", "getline", "return"},
            2
        }
    };

    string name = readText("Enter your name: ");

    displayQuizInstructions();

    cout << "\nStarting quiz...\n";

    int score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {

        cout << "\nQuestion " << i + 1 << ": "
             << questions[i].question << "\n";

        for (int j = 0; j < 4; j++) {
            cout << j + 1 << ". "
                 << questions[i].options[j] << "\n";
        }

        int answer = readInt("Your answer (1-4): ", 1, 4);

        if (answer == questions[i].correctAnswer) {
            cout << "Correct answer!\n";
            score++;
        }
        else {
            cout << "Incorrect! Correct answer: "
                 << questions[i].options[
                     questions[i].correctAnswer - 1
                 ] << "\n";
        }
    }

    cout << "\n========== QUIZ RESULTS ==========\n";
    cout << "Student: " << name << "\n";
    cout << "Your score: " << score
         << "/" << MAX_QUESTIONS << "\n";

    double percentage =
        (score * 100.0) / MAX_QUESTIONS;

    cout << fixed << setprecision(1);
    cout << "Percentage: " << percentage << "%\n";
    if (percentage >= 80)
        cout << "Excellent performance!\n";
    else if (percentage >= 50)
        cout << "Good effort! Keep practicing.\n";
    else
        cout << "Keep studying. You can improve!\n";

    saveQuizScore(name, score);
}

// ==========================================
// MODULE 3: STUDENT BUDGET MANAGEMENT
// ==========================================

void loadTransactions() {

    ifstream file("budget.txt");

    if (!file.is_open())
        return;

    string line;

    while (getline(file, line) &&
           transactionCount < MAX_TRANSACTIONS) {

        stringstream ss(line);

        string type;
        string amountText;
        string description;

        getline(ss, type, '|');
        getline(ss, amountText, '|');
        getline(ss, description);

        if (type.empty() || amountText.empty())
            continue;

        stringstream amountStream(amountText);
        double amount;
        char extra;

        if (!(amountStream >> amount) ||
            (amountStream >> extra) ||
            amount <= 0) {
            continue;
        }

        transactions[transactionCount].type = type;
        transactions[transactionCount].amount = amount;
        transactions[transactionCount].description =
            description;

        transactionCount++;
    }

    file.close();
}

void saveTransactions() {

    ofstream file("budget.txt");

    if (!file.is_open()) {
        cout << "Error saving budget records.\n";
        return;
    }

    for (int i = 0; i < transactionCount; i++) {

        file << transactions[i].type << "|"
             << transactions[i].amount << "|"
             << transactions[i].description << "\n";
    }

    file.close();
}

void addTransaction(string type) {

    if (transactionCount >= MAX_TRANSACTIONS) {
        cout << "Transaction storage is full!\n";
        return;
    }

    cout << "\n========== ADD "
         << type << " ==========\n";

    double amount = readAmount("Enter amount (ETB): ");

    string description =
        readText("Enter description: ");

    transactions[transactionCount].type = type;
    transactions[transactionCount].amount = amount;
    transactions[transactionCount].description =
        description;

    transactionCount++;

    saveTransactions();

    cout << type << " recorded successfully!\n";
}

double calculateIncome() {

    double total = 0;

    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].type == "Income")
            total += transactions[i].amount;
    }

    return total;
}

double calculateExpenses() {

    double total = 0;

    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].type == "Expense")
            total += transactions[i].amount;
    }

    return total;
}

void displayBudgetSummary() {

    double income = calculateIncome();
    double expenses = calculateExpenses();
    double balance = income - expenses;

    cout << "\n========== BUDGET SUMMARY ==========\n";

    cout << fixed << setprecision(2);

    cout << "Total Income:   "
         << income << " ETB\n";

    cout << "Total Expenses: "
         << expenses << " ETB\n";

    cout << "Current Balance: "
         << balance << " ETB\n";

    if (balance > 0)
        cout << "Status: You have money remaining.\n";
    else if (balance < 0)
        cout << "Status: Your expenses exceed your income!\n";
    else
        cout << "Status: Your income and expenses are equal.\n";
}

void displayTransactions() {

    cout << "\n========== TRANSACTION HISTORY ==========\n";

    if (transactionCount == 0) {
        cout << "No transactions recorded yet.\n";
        return;
    }

    cout << fixed << setprecision(2);

    for (int i = 0; i < transactionCount; i++) {

        cout << "\nTransaction " << i + 1 << "\n";

        cout << "Type: "
             << transactions[i].type << "\n";

        cout << "Amount: "
             << transactions[i].amount
             << " ETB\n";

        cout << "Description: "
             << transactions[i].description << "\n";
    }
}
void budgetMenu() {

    int choice;

    do {

        cout << "\n";
        cout << "====================================\n";
        cout << "      STUDENT BUDGET MANAGEMENT\n";
        cout << "====================================\n";

        cout << "1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Budget Summary\n";
        cout << "4. View Transactions\n";
        cout << "5. Return to Main Menu\n";

        choice = readInt("Choose an option: ", 1, 5);

        switch (choice) {

            case 1:
                addTransaction("Income");
                break;

            case 2:
                addTransaction("Expense");
                break;

            case 3:
                displayBudgetSummary();
                break;

            case 4:
                displayTransactions();
                break;

            case 5:
                cout << "Returning to main menu...\n";
                break;
        }

    } while (choice != 5);
}

// ==========================================
// MAIN MENU
// ==========================================

void displayMainMenu() {

    cout << "\n";
    cout << "============================================\n";
    cout << "                  ISGQBMS\n";
    cout << " Integrated Student Games, Quiz and Budget\n";
    cout << "          Management System\n";
    cout << "============================================\n";

    cout << "1. Tic-Tac-Toe Game\n";
    cout << "2. Smart Quiz Challenge\n";
    cout << "3. Student Budget Management\n";
    cout << "4. View Quiz Score History\n";
    cout << "5. Exit System\n";

    cout << "============================================\n";
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    // Load previously saved budget records
    loadTransactions();

    cout << "\nWelcome to ISGQBMS!\n";
    cout << "Your integrated student platform.\n";

    int choice;

    do {

        displayMainMenu();

        choice = readInt("Enter your choice: ", 1, 5);

        switch (choice) {

            case 1:
                playTicTacToe();
                break;

            case 2:
                startQuiz();
                break;

            case 3:
                budgetMenu();
                break;

            case 4:
                displayQuizHistory();
                break;

            case 5:
                saveTransactions();

                cout << "\nThank you for using ISGQBMS!\n";
                cout << "Goodbye!\n";
                break;
        }

    } while (choice != 5);

    return 0;
}
