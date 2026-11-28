#pragma once
#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;


inline void setColor(int color)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        color
    );
}
// Plays a short tone. 
inline void inputSound() { Beep(750, 45); }

// Text ahista screen par aata hai.
inline void typeText(const string& text, int delay = 18) {
    for (size_t i = 0; i < text.size(); i++) {
        cout << text[i] << flush;
        Sleep(delay);
    }
}

//  Har event ki alag awaz.
inline void clueSound() { Beep(850, 70); Beep(1100, 90); }
inline void errorSound() { Beep(300, 120); }
inline void winSound() { Beep(650, 100); Beep(850, 100); Beep(1050, 180); }
inline void loseSound() { Beep(500, 120); Beep(300, 180); }

// Error ka message save karta hai.
class GameException {
    string message;
public:
    GameException(const string& text);
    string what() const;
};

// Dono rows ke names hain.
enum WordRow { Word1 = 1, Word2 = 2 };

// Tracks game state.

enum GameState { Menu, Playing, Won, Lost, Exit };

// Menu ke numbers define hain.
enum MenuChoice { NewGame = 1, ScoreBoard = 2, About = 3, Rules = 4, ExitGame = 5 };

// Class Begin: Stores a letter and its filled status.
struct Tile {
    char tileLetter;
    bool filled;
    Tile(char letter = ' ', bool isFilled = false);
    bool operator==(const Tile& other) const;
    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
};

// Class Begin: Stores letter, row and position.
struct Clue {
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
    Clue(char letter = ' ', int position = 0, WordRow row = Word1);
};

// Room ki information rakhta hai.
struct Location {
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;
    Location(string name = "", char letter = ' ', int position = 0,
        WordRow row = Word1, bool searched = false);
    friend ostream& operator<<(ostream& out, const Location& location);
    friend istream& operator>>(istream& in, Location& location);
};

// Zarurat par array ka size barhta hai.
template <class T>
class DynamicArray {
    T* data;
    int count;
    int capacity;
public:
    DynamicArray(int initialCapacity = 5) {
        capacity = initialCapacity > 0 ? initialCapacity : 1;
        count = 0;
        data = new T[capacity];
    }
    DynamicArray(const DynamicArray& other) {
        capacity = other.capacity;
        count = other.count;
        data = new T[capacity];
        for (int i = 0; i < count; i++) data[i] = other.data[i];
    }
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            T* fresh = new T[other.capacity];
            for (int i = 0; i < other.count; i++) fresh[i] = other.data[i];
            delete[] data;
            data = fresh;
            capacity = other.capacity;
            count = other.count;
        }
        return *this;
    }
    ~DynamicArray() { delete[] data; }
    void add(const T& value) {
        if (count == capacity) {
            int newCapacity = capacity * 2;
            T* fresh = new T[newCapacity];
            for (int i = 0; i < count; i++) fresh[i] = data[i];
            delete[] data;
            data = fresh;
            capacity = newCapacity;
        }
        data[count++] = value;
    }
    void removeLast() {
        if (count == 0) throw GameException("Cannot remove from an empty array.");
        count--;
    }
    int size() const { return count; }
    int getCapacity() const { return capacity; }
    bool isEmpty() const { return count == 0; }
    T& operator[](int index) {
        if (index < 0 || index >= count) throw GameException("Array index is out of range.");
        return data[index];
    }
    const T& operator[](int index) const {
        if (index < 0 || index >= count) throw GameException("Array index is out of range.");
        return data[index];
    }
};

// Sab characters ki basic info yahan hai.
class Character {
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    char letterClueChar;
    int boardPosChar;
    WordRow clueRowChar;
public:
    Character(string name = "", string role = "", string nation = "", bool culprit = false,
        char letter = ' ', int position = 0, WordRow row = Word2);
    virtual ~Character();
    virtual void display() const = 0;
    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getCulprit() const;
    char getClueLetter() const;
    int getBoardPosition() const;
    WordRow getClueRow() const;
    void setCulprit(bool value);
    friend ostream& operator<<(ostream& out, const Character& character);
    friend istream& operator>>(istream& in, Character& character);
    friend class GameEngine;
};

// Class Begin: Common details of all characters.
class Victim : public Character {
public:
    Victim(string name = "", string nation = "French", char letter = ' ', int pos = 0);
    void display() const;
};

// Class Begin: Common details of all characters.

class Detective : public Character {
    int credibility;
    int turns;
public:
    Detective(string name = "Detective", int startCredibility = 100);
    void display() const;
    int getCredibility() const;
    int getTurns() const;
    void setTurns(int value);
    void reduceCredibility(int amount);
};

// Class Begin: Common details of all characters.
class Suspect : virtual public Character {
public:
    Suspect(string name = "", string role = "", string nation = "", bool culprit = false,
        char letter = ' ', int pos = 0);
    void display() const;
};

// Suspects ki common class hai.
class BusinessRelations : virtual public Suspect {
public:
    BusinessRelations(string name = "", string role = "", string nation = "",
        bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Suspects ki common class hai.
class HouseHelp : virtual public Suspect {
public:
    HouseHelp(string name = "", string role = "", string nation = "",
        bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Suspects ki common class hai.
class CloseRelations : virtual public Suspect {
public:
    CloseRelations(string name = "", string role = "", string nation = "",
        bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Business walay suspects.
class Partner : public BusinessRelations {
public:
    Partner(string name = "", string role = "", string nation = "", bool culprit = false,
        char letter = ' ', int pos = 0);
    void display() const;
};

// Business walay suspects.
class PA : public BusinessRelations, public CloseRelations {
public:
    PA(string name = "", string nation = "", bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Ghar ke staff ki class.
class Cook : public HouseHelp {
public:
    Cook(string name = "", string nation = "", bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Ghar ke staff ki class.
class Guard : public HouseHelp {
public:
    Guard(string name = "", string nation = "", bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Ghar ke staff ki class.
class Servant : public HouseHelp {
public:
    Servant(string name = "", string nation = "", bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};
// Owner ke qareebi log.
class OwnerChild : public CloseRelations {
public:
    OwnerChild(string name = "", string nation = "", bool culprit = false, char letter = ' ', int pos = 0);
    void display() const;
};

// Milay huay letters yahan rakhtay hain.
class TileRack {
    // purani array ka example:
    // Tile* oldTiles = new Tile[15]; delete[] oldTiles;
    DynamicArray<Tile> tiles;
    int maximum;
public:
    TileRack(int capacity = 15);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    void addTile(const Tile& tile);
    void removeTile();
    bool isFull() const;
    bool isEmpty() const;
    int size() const;
    void display() const;
    TileRack operator+(const TileRack& other) const;
};

// Saat rooms ki array rakhta hai.
class Cottage {
    //purani array ka example:
    // Location* LocCache = new Location[7]; delete[] LocCache;
    DynamicArray<Location> LocCache;
public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    int getLocationCount() const;
    Location& getLocation(int index);
    const Location& getLocation(int index) const;
    bool wasSearched(int index) const;
    void displayLocations() const;
};

// Dono words ki rows yahan hain.
class Scrabble {

    // Tile* row1 = new Tile[7]; Tile* row2 = new Tile[8]; delete[] both rows;
    DynamicArray<Tile> row1;
    DynamicArray<Tile> row2;
    string targetWord1;
    string targetWord2;
public:
    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    void setTargetWords(const string& first, const string& second);
    void placeClue(const Clue& clue);
    bool isRowComplete(WordRow row) const;
    bool areWordsComplete() const;
    string revealWord(WordRow row) const;
    string getTargetWord(WordRow row) const;
    void display() const;
    friend ostream& operator<<(ostream& out, const Scrabble& board);
    friend istream& operator>>(istream& in, Scrabble& board);
};

// Results file mein save hotay hain.
class LeaderBoard {
    string fileName;
public:
    LeaderBoard(string path = "leader/scoreBoard.txt");
    void display() const;
    void addResult(const string& detective, const string& result, int credibility,
        int turnsLeft, const string& culprit) const;
};

// Poori game yahan se chalti hai.
class GameEngine {
    static GameEngine* instance;
    GameState state;
    Detective* detective;
    Cottage* cottage;
    Scrabble* board;
    TileRack* locationRack;
    TileRack* characterRack;
    LeaderBoard* scoreBoard;
    Character* people[8];
    bool peopleInterviewed[8];
    string culpritRole;
    string culpritName;
    string targetWord1;
    string targetWord2;
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    bool wordsSolved;

    GameEngine();
    GameEngine(const GameEngine&);
    GameEngine& operator=(const GameEngine&);
    void resetGame();
    void loadRules();
    void loadGameData();
    void loadAbout() const;
    void showRules() const;
    void showMainMenu() const;
    void showGameMenu() const;
    void startNewGame();
    void playGame();
    void visitLocation();
    void interviewCharacter();
    void formWords();
    void accuseSuspect();
    void showStatus() const;
    void endGame(GameState finalState);
    int readNumber(const string& prompt, int minimum, int maximum) const;
    string readDetectiveName() const;
    int roleColumn(const string& role) const;
    Character* createCharacter(const string& name, const string& role, const string& nation,
        bool culprit, char letter, int position);
public:
    static GameEngine& getInstance();
    ~GameEngine();
    void run();
};

#endif
