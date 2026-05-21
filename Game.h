#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "HumanPlayer.h"
#include "HardComputer.h"
#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

// ─── Windows Console Color Helpers ───────────────────────────────────────────
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void setColorBG(int fg, int bg) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), bg * 16 + fg);
}
void resetColor() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}

// Game class — manages one complete Best-of-3 match
class Game {
private:
    HumanPlayer* human;
    Player* computer;
    HardComputer* hardComp;
    int totalRounds;

    // Determine round winner
    string determineWinner(string h, string c) {
        if (h == c) return "tie";
        if ((h == "Rock" && c == "Scissors") ||
            (h == "Paper" && c == "Rock") ||
            (h == "Scissors" && c == "Paper"))
            return "human";
        return "computer";
    }

    // Print girly round result box
    void printRoundBox(int roundNum, string humanMove, string compMove,
        string result, int hScore, int cScore) {

        setColor(13); // Magenta border
        cout << "\n  +-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-+\n";

        cout << "  |  ";
        setColorBG(15, 5); // White on Magenta
        cout << " Round " << roundNum << " of " << totalRounds << " ";
        resetColor(); setColor(15);
        cout << "                                       ";
        setColor(13); cout << "|\n";

        cout << "  +-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-+\n";

        // Human move
        cout << "  |   ";
        setColor(14); // Yellow
        cout << human->getName() << " played: ";
        setColorBG(0, 13); // Black on Magenta
        cout << " " << humanMove << " ";
        resetColor(); setColor(15);
        int sp = 32 - (int)humanMove.length() - (int)human->getName().length();
        for (int i = 0; i < sp; i++) cout << " ";
        setColor(13); cout << "|\n";

        // Computer move
        cout << "  |   ";
        setColor(14);
        cout << computer->getName() << " played: ";
        setColorBG(0, 13);
        cout << " " << compMove << " ";
        resetColor(); setColor(15);
        sp = 32 - (int)compMove.length() - (int)computer->getName().length();
        for (int i = 0; i < sp; i++) cout << " ";
        setColor(13); cout << "|\n";

        cout << "  +-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-+\n";

        // Result with colored background
        cout << "  |   ";
        if (result == "human") {
            setColorBG(0, 10); // Black on Green
            cout << "  ** Yay! YOU WIN THIS ROUND! **     ";
            resetColor(); setColor(15);
            cout << "            ";
            setColor(13); cout << "|\n";
        }
        else if (result == "computer") {
            setColorBG(15, 4); // White on Red
            cout << "  ** Aw! Computer wins this round! **";
            resetColor(); setColor(15);
            cout << "            ";
            setColor(13); cout << "|\n";
        }
        else {
            setColorBG(0, 14); // Black on Yellow
            cout << "  ** It's a Tie! How cute! **        ";
            resetColor(); setColor(15);
            cout << "            ";
            setColor(13); cout << "|\n";
        }

        // Score
        cout << "  |   ";
        setColor(15); cout << "Score:  ";
        setColorBG(0, 10); cout << " You: " << hScore << " ";
        resetColor(); setColor(15); cout << "  vs  ";
        setColorBG(15, 4); cout << " Computer: " << cScore << " ";
        resetColor(); setColor(15);
        cout << "              ";
        setColor(13); cout << "|\n";

        cout << "  +-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-+\n";
        resetColor();
    }

public:
    Game(HumanPlayer* h, Player* comp, int level) {
        human = h;
        computer = comp;
        totalRounds = 3;
        hardComp = (level == 3) ? dynamic_cast<HardComputer*>(comp) : nullptr;
    }

    void playMatch() {
        human->resetScore();
        computer->resetScore();

        setColor(13);
        cout << "\n  -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n";
        setColor(15); cout << "  Playing against: ";
        setColorBG(15, 4);
        cout << " " << computer->getName() << " ";
        resetColor();
        cout << "\n";
        setColor(13);
        cout << "  -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n";
        resetColor();

        for (int round = 1; round <= totalRounds; round++) {
            setColor(13);
            cout << "\n  ~ ~ ~ Round " << round << " ~ ~ ~";
            resetColor();

            // Polymorphism — calls correct makeChoice() for each computer type
            string humanMove = human->makeChoice();
            string compMove = computer->makeChoice();

            string result = determineWinner(humanMove, compMove);
            if (result == "human")    human->incrementScore();
            if (result == "computer") computer->incrementScore();

            printRoundBox(round, humanMove, compMove, result,
                human->getScore(), computer->getScore());

            // Update HardComputer with human's last move for next round
            if (hardComp != nullptr)
                hardComp->setPlayerLastMove(humanMove);
        }

        // Match result
        cout << "\n";
        setColor(13);
        cout << "  -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n";
        cout << "  ";

        if (human->getScore() > computer->getScore()) {
            setColorBG(0, 10); // Green
            cout << "  *** YOU WIN THE MATCH "
                << human->getScore() << "-" << computer->getScore() << "! ***  ";
        }
        else if (computer->getScore() > human->getScore()) {
            setColorBG(15, 4); // Red
            cout << "  *** Computer wins "
                << computer->getScore() << "-" << human->getScore()
                << "... Don't give up! ***  ";
        }
        else {
            setColorBG(0, 14); // Yellow
            cout << "  *** It's a Draw "
                << human->getScore() << "-" << computer->getScore()
                << "! So close! ***  ";
        }

        resetColor(); cout << "\n";
        setColor(13);
        cout << "  -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n";
        resetColor();
    }
};

#endif