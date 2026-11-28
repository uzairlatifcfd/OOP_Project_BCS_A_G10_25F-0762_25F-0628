
#include "heist.h"


// Error ka message save karta hai.
GameException::GameException(const string& text) { message = text; }
string GameException::what() const { return message; }


// Letter aur slot ki halat rakhta hai.
Tile::Tile(char letter, bool isFilled) { tileLetter = letter; filled = isFilled; }
bool Tile::operator==(const Tile& other) const { return tileLetter == other.tileLetter; }
ostream& operator<<(ostream& out, const Tile& tile) {
    out << (tile.filled ? tile.tileLetter : ' ');
    return out;
}
istream& operator>>(istream& in, Tile& tile) {
    in >> tile.tileLetter;
    if (in) tile.filled = true;
    return in;
}

// Clue ki jagah bhi save hoti hai.
Clue::Clue(char letter, int position, WordRow row) {
    clueLetter = letter; cluePosition = position; clueRow = row;
}

// Room ki information rakhta hai.
Location::Location(string name, char letter, int position, WordRow row, bool searched) {
    locName = name; letterClueLoc = letter; boardPosLoc = position; locRow = row; locSearchFlag = searched;
}
ostream& operator<<(ostream& out, const Location& location) {
    out << location.locName << " | Letter: " << location.letterClueLoc
        << " | Position: " << location.boardPosLoc;
    return out;
}
istream& operator>>(istream& in, Location& location) {
    in >> location.locName >> location.letterClueLoc >> location.boardPosLoc;
    return in;
}

// Sab characters ki basic info yahan hai.
Character::Character(string name, string role, string nation, bool culprit, char letter, int position, WordRow row) {
    characterName = name; characterRole = role; nationality = nation; isCulprit = culprit;
    letterClueChar = letter; boardPosChar = position; clueRowChar = row;
}
Character::~Character() {}
string Character::getName() const { return characterName; }
string Character::getRole() const { return characterRole; }
string Character::getNationality() const { return nationality; }
bool Character::getCulprit() const { return isCulprit; }
char Character::getClueLetter() const { return letterClueChar; }
int Character::getBoardPosition() const { return boardPosChar; }
WordRow Character::getClueRow() const { return clueRowChar; }
void Character::setCulprit(bool value) { isCulprit = value; }
ostream& operator<<(ostream& out, const Character& character) {
    out << character.characterName << " | " << character.characterRole
        << " | " << character.nationality;
    return out;
}
istream& operator>>(istream& in, Character& character) {
    in >> character.characterName >> character.characterRole >> character.nationality;
    return in;
}

// Owner suspect nahi hai.
Victim::Victim(string name, string nation, char letter, int pos)
    :Character(name, "Victim", nation, false, letter, pos, Word2) {
}
void Victim::display() const { cout << characterName << " (Business Owner / Victim, " << nationality << ")"; }

// Player ka score aur turns rakhta hai.
Detective::Detective(string name, int startCredibility)
    :Character(name, "Detective", "Unknown", false), credibility(startCredibility), turns(0) {
}
void Detective::display() const { cout << characterName << " (Detective)"; }
int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }
void Detective::setTurns(int value) { turns = value; }
void Detective::reduceCredibility(int amount) {
    credibility -= amount;
    if (credibility < 0) credibility = 0;
}

// Suspects ki common class hai.
Suspect::Suspect(string name, string role, string nation, bool culprit, char letter, int pos)
    :Character(name, role, nation, culprit, letter, pos, Word2) {
}
void Suspect::display() const { cout << characterName << " (" << characterRole << ", " << nationality << ")"; }

// Suspects ki common class hai.
BusinessRelations::BusinessRelations(string name, string role, string nation, bool culprit, char letter, int pos)
    :Character(name, role, nation, culprit, letter, pos, Word2), Suspect(name, role, nation, culprit, letter, pos) {
}
void BusinessRelations::display() const { Suspect::display(); }

// Sab characters ki basic info yahan hai.
HouseHelp::HouseHelp(string name, string role, string nation, bool culprit, char letter, int pos)
    :Character(name, role, nation, culprit, letter, pos, Word2), Suspect(name, role, nation, culprit, letter, pos) {
}
void HouseHelp::display() const { Suspect::display(); }

// Owner ke qareebi log.
CloseRelations::CloseRelations(string name, string role, string nation, bool culprit, char letter, int pos)
    :Character(name, role, nation, culprit, letter, pos, Word2), Suspect(name, role, nation, culprit, letter, pos) {
}
void CloseRelations::display() const { Suspect::display(); }

// Sab characters ki basic info yahan hai.
Partner::Partner(string name, string role, string nation, bool culprit, char letter, int pos)
    :Character(name, role, nation, culprit, letter, pos, Word2),
    Suspect(name, role, nation, culprit, letter, pos),
    BusinessRelations(name, role, nation, culprit, letter, pos) {
}
void Partner::display() const { cout << characterName << " (" << characterRole << ", " << nationality << ")"; }

// Sab characters ki basic info yahan hai.
PA::PA(string name, string nation, bool culprit, char letter, int pos)
    :Character(name, "PA", nation, culprit, letter, pos, Word2),
    Suspect(name, "PA", nation, culprit, letter, pos),
    BusinessRelations(name, "PA", nation, culprit, letter, pos),
    CloseRelations(name, "PA", nation, culprit, letter, pos) {
}
void PA::display() const { cout << characterName << " (PA / Personal Assistant, " << nationality << ")"; }

// Sab characters ki basic info yahan hai.
Cook::Cook(string name, string nation, bool culprit, char letter, int pos)
    :Character(name, "Cook", nation, culprit, letter, pos, Word2),
    Suspect(name, "Cook", nation, culprit, letter, pos),
    HouseHelp(name, "Cook", nation, culprit, letter, pos) {
}
void Cook::display() const { cout << characterName << " (Cook, " << nationality << ")"; }

// Ghar ke staff ki class.
Guard::Guard(string name, string nation, bool culprit, char letter, int pos)
    :Character(name, "Guard", nation, culprit, letter, pos, Word2),
    Suspect(name, "Guard", nation, culprit, letter, pos),
    HouseHelp(name, "Guard", nation, culprit, letter, pos) {
}
void Guard::display() const { cout << characterName << " (Guard, " << nationality << ")"; }

// Sab characters ki basic info yahan hai.
Servant::Servant(string name, string nation, bool culprit, char letter, int pos)
    :Character(name, "Servant", nation, culprit, letter, pos, Word2),
    Suspect(name, "Servant", nation, culprit, letter, pos),
    HouseHelp(name, "Servant", nation, culprit, letter, pos) {
}
void Servant::display() const { cout << characterName << " (Servant, " << nationality << ")"; }

// Owner ke qareebi log.
OwnerChild::OwnerChild(string name, string nation, bool culprit, char letter, int pos)
    :Character(name, "Child", nation, culprit, letter, pos, Word2),
    Suspect(name, "Child", nation, culprit, letter, pos),
    CloseRelations(name, "Child", nation, culprit, letter, pos) {
}
void OwnerChild::display() const { cout << characterName << " (Owner's Child, " << nationality << ")"; }

// Milay huay letters yahan rakhtay hain.
TileRack::TileRack(int capacity) :tiles(capacity), maximum(capacity) {}
TileRack::TileRack(const TileRack& other) :tiles(other.tiles), maximum(other.maximum) {}
TileRack& TileRack::operator=(const TileRack& other) {
    if (this != &other) { tiles = other.tiles; maximum = other.maximum; }
    return *this;
}
void TileRack::addTile(const Tile& tile) {
    if (isFull()) throw GameException("Tile rack is full.");
    tiles.add(tile);
}
void TileRack::removeTile() {
    if (isEmpty()) throw GameException("Tile rack is empty.");
    tiles.removeLast();
}
bool TileRack::isFull() const { return tiles.size() >= maximum; }
bool TileRack::isEmpty() const { return tiles.isEmpty(); }
int TileRack::size() const { return tiles.size(); }
void TileRack::display() const {
    if (isEmpty()) { cout << "(empty)"; return; }
    for (int i = 0; i < tiles.size(); i++) cout << tiles[i].tileLetter << " ";
}
TileRack TileRack::operator+(const TileRack& other) const {
    TileRack merged(tiles.size() + other.tiles.size() + 1);
    for (int i = 0; i < tiles.size(); i++) merged.addTile(tiles[i]);
    if (!isEmpty() && !other.isEmpty()) merged.addTile(Tile(' ', true));
    for (int i = 0; i < other.tiles.size(); i++) merged.addTile(other.tiles[i]);
    return merged;
}

// Room ki information rakhta hai.
Cottage::Cottage() :LocCache(7) {
    LocCache.add(Location("Bedroom 1"));
    LocCache.add(Location("Bedroom 2"));
    LocCache.add(Location("Study Room"));
    LocCache.add(Location("Garden"));
    LocCache.add(Location("Kitchen"));
    LocCache.add(Location("Dining Room"));
    LocCache.add(Location("Living Room"));
}
Cottage::Cottage(const Cottage& other) :LocCache(other.LocCache) {}
Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) LocCache = other.LocCache;
    return *this;
}
int Cottage::getLocationCount() const { return LocCache.size(); }
Location& Cottage::getLocation(int index) { return LocCache[index]; }
const Location& Cottage::getLocation(int index) const { return LocCache[index]; }
bool Cottage::wasSearched(int index) const { return LocCache[index].locSearchFlag; }
void Cottage::displayLocations() const {
    setColor(13);
    cout << "\n---------------- COTTAGE LOCATIONS ----------------\n";
    setColor(7);
    for (int i = 0; i < LocCache.size(); i++)
        cout << " [" << i + 1 << "] " << LocCache[i].locName
        << (LocCache[i].locSearchFlag ? "  <SEARCHED>" : "  <NOT SEARCHED>") << "\n";
}

// Dono words ki rows yahan hain.
Scrabble::Scrabble() :row1(7), row2(8), targetWord1(""), targetWord2("") {
    for (int i = 0; i < 7; i++) row1.add(Tile());
    for (int i = 0; i < 8; i++) row2.add(Tile());
}
Scrabble::Scrabble(const Scrabble& other)
    :row1(other.row1), row2(other.row2), targetWord1(other.targetWord1), targetWord2(other.targetWord2) {
}
Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this != &other) {
        row1 = other.row1; row2 = other.row2;
        targetWord1 = other.targetWord1; targetWord2 = other.targetWord2;
    }
    return *this;
}
void Scrabble::setTargetWords(const string& first, const string& second) {
    if (first.length() != 7 || second.length() != 8) throw GameException("Clue words must contain 7 and 8 letters.");
    targetWord1 = first; targetWord2 = second;
}
void Scrabble::placeClue(const Clue& clue) {
    int limit = (clue.clueRow == Word1) ? 7 : 8;
    if (clue.cluePosition<1 || clue.cluePosition>limit)
        throw GameException("Clue position is outside the correct Scrabble row.");
    DynamicArray<Tile>& selected = (clue.clueRow == Word1) ? row1 : row2;
    int index = clue.cluePosition - 1;
    if (selected[index].filled) throw GameException("That Scrabble position is already filled.");
    selected[index] = Tile(clue.clueLetter, true);
}
bool Scrabble::isRowComplete(WordRow row) const {
    const DynamicArray<Tile>& selected = (row == Word1) ? row1 : row2;
    for (int i = 0; i < selected.size(); i++) if (!selected[i].filled) return false;
    return true;
}
bool Scrabble::areWordsComplete() const { return isRowComplete(Word1) && isRowComplete(Word2); }
string Scrabble::revealWord(WordRow row) const {
    const DynamicArray<Tile>& selected = (row == Word1) ? row1 : row2;
    string word = "";
    for (int i = 0; i < selected.size(); i++) {
        if (!selected[i].filled) throw GameException("This word is not complete yet.");
        word += selected[i].tileLetter;
    }
    return word;
}
string Scrabble::getTargetWord(WordRow row) const { return (row == Word1) ? targetWord1 : targetWord2; }
void Scrabble::display() const {
    setColor(13);
    cout << "\n================= SCRABBLE BOARD =================\n";
    cout << "WORD 1 (Locations): ";
    for (int i = 0; i < row1.size(); i++) cout  << row1[i]  ;
    cout << "\nWORD 2 (Characters): ";
    for (int i = 0; i < row2.size(); i++) cout  << row2[i] ;
    cout << "\n===================================================\n";
    setColor(7);
}
ostream& operator<<(ostream& out, const Scrabble& board) {
    out << "Word 1: " << board.revealWord(Word1) << "\nWord 2: " << board.revealWord(Word2);
    return out;
}
istream& operator>>(istream& in, Scrabble& board) {
    string first, second;
    in >> first >> second;
    if (in) board.setTargetWords(first, second);
    return in;
}

// Results file mein save hotay hain.
LeaderBoard::LeaderBoard(string path) { fileName = path; }
void LeaderBoard::display() const {
    ifstream input(fileName.c_str());
    cout << "\n==================== LEADER / SCORE BOARD ====================\n";
    if (!input) throw GameException("Cannot open leader/scoreBoard.txt. Keep the leader folder with the program.");
    string line;
    while (getline(input, line)) cout << line << "\n";
    cout << "===============================================================\n";
}
void LeaderBoard::addResult(const string& detective, const string& result, int credibility,
    int turnsLeft, const string& culprit) const {

    ofstream output(fileName.c_str(), ios::app);

    if (!output) throw GameException("Cannot write to leader/scoreBoard.txt.");

    time_t now = time(0);
    tm local;
    localtime_s(&local, &now);

    char date[20];
    strftime(date, sizeof(date), "%d-%m-%y", &local);

    output << detective << "|" << result << "|" << credibility << "|"
        << turnsLeft << "|" << culprit << "|" << date << "\n";
}
// Poori game yahan se chalti hai.
GameEngine* GameEngine::instance = 0;
GameEngine::GameEngine() {
    state = Menu; detective = 0; cottage = 0; board = 0;
    locationRack = 0; characterRack = 0; scoreBoard = new LeaderBoard();
    for (int i = 0; i < 8; i++) { people[i] = 0; peopleInterviewed[i] = false; }
    maxTurns = 25; startingCredibility = 100; wrongTurnPenalty = 5; wrongWordPenalty = 10;
    wordsSolved = false;
}
GameEngine& GameEngine::getInstance() {
    if (instance == 0) instance = new GameEngine();
    return *instance;
}
GameEngine::~GameEngine() {
    resetGame();
    delete scoreBoard;
}
void GameEngine::resetGame() {
    delete detective; detective = 0;
    delete cottage; cottage = 0;
    delete board; board = 0;
    delete locationRack; locationRack = 0;
    delete characterRack; characterRack = 0;
    for (int i = 0; i < 8; i++) { delete people[i]; people[i] = 0; peopleInterviewed[i] = false; }
    wordsSolved = false;
}

// Ghalat number par error deta hai.
int GameEngine::readNumber(const string& prompt, int minimum, int maximum) const {
    int value;
    cout << prompt;
    cin >> value;
    inputSound();
    if (!cin) {
        cin.clear(); cin.ignore(10000, '\n');
        setColor(12);
        throw GameException("Please enter a valid number.");
    }
    if (value<minimum || value>maximum) throw GameException("Please select a valid menu number.");
    return value;
}

// Reads the player name.
// Khali naam ya space check karta hai.
string GameEngine::readDetectiveName() const {
    string name;
    setColor(10);
    cout << "Enter detective name (no spaces; use _ or . instead): ";
    setColor(7);
    cin.ignore(10000, '\n');
    getline(cin, name);
    inputSound();
    if (name.length() == 0) throw GameException("Detective name cannot be empty.");
    for (int i = 0; i < name.length(); i++)
        if (name[i] == ' ') throw GameException("Detective name cannot contain spaces.");
    return name;
}

// Loads numeric rules.
// File na mile to default values rehti hain.
void GameEngine::loadRules() {
    maxTurns = 25; startingCredibility = 100; wrongTurnPenalty = 5; wrongWordPenalty = 10;
    ifstream input("rules.txt");
    if (!input) return;
    string line;
    while (getline(input, line)) {
        size_t equal = line.find('=');
        if (equal == string::npos) continue;
        string key = line.substr(0, equal), value = line.substr(equal + 1);
        if (key == "Max_Turns") maxTurns = atoi(value.c_str());
        else if (key == "Starting_Credibility") startingCredibility = atoi(value.c_str());
        else if (key == "Every_Wrong_Turn") wrongTurnPenalty = atoi(value.c_str());
        else if (key == "Every_Wrong_Word") wrongWordPenalty = atoi(value.c_str());
    }
    if (maxTurns <= 0) maxTurns = 25;
    if (startingCredibility <= 0) startingCredibility = 100;
    if (wrongTurnPenalty <= 0) wrongTurnPenalty = 5;
    if (wrongWordPenalty <= 0) wrongWordPenalty = 10;
}

// Role ke hisab se column milta hai.
int GameEngine::roleColumn(const string& role) const {
    if (role == "Cook") return 2;
    if (role == "Guard") return 3;
    if (role == "Servant") return 4;
    if (role == "Partner 1") return 5;
    if (role == "Partner 2") return 6;
    if (role == "PA") return 7;
    if (role == "Child") return 8;
    throw GameException("Unknown culprit role in clue.txt.");
}

// Role ke mutabiq object banta hai.
Character* GameEngine::createCharacter(const string& name, const string& role, const string& nation,
    bool culprit, char letter, int position) {
    if (role == "Victim") return new Victim(name, nation, letter, position);
    if (role == "Cook") return new Cook(name, nation, culprit, letter, position);
    if (role == "Guard") return new Guard(name, nation, culprit, letter, position);
    if (role == "Servant") return new Servant(name, nation, culprit, letter, position);
    if (role == "Partner 1" || role == "Partner 2")
        return new Partner(name, role, nation, culprit, letter, position);
    if (role == "PA") return new PA(name, nation, culprit, letter, position);
    if (role == "Child") return new OwnerChild(name, nation, culprit, letter, position);
    throw GameException("Unknown character role in characters.txt.");
}

// Random culprit select hota hai.
void GameEngine::loadGameData() {
    string roles[7], firstWords[7], secondWords[7];
    ifstream clueFile("clue.txt");
    if (!clueFile) throw GameException("clue.txt was not found.");
    string line;
    getline(clueFile, line);
    int count = 0;
    while (getline(clueFile, line) && count < 7) {
        string fields[3]; int field = 0; size_t start = 0, split;
        while ((split = line.find('|', start)) != string::npos && field < 2) {
            fields[field++] = line.substr(start, split - start); start = split + 1;
        }
        fields[field++] = line.substr(start);
        if (field != 3) throw GameException("A row in clue.txt is corrupted.");
        roles[count] = fields[0]; firstWords[count] = fields[1]; secondWords[count] = fields[2];
        count++;
    }
    if (count != 7) throw GameException("clue.txt must contain seven culprit profiles.");

    int selected = rand() % 7;
    culpritRole = roles[selected]; targetWord1 = firstWords[selected]; targetWord2 = secondWords[selected];
    int column = roleColumn(culpritRole);
    board->setTargetWords(targetWord1, targetWord2);

    ifstream locationFile("locations.txt");
    if (!locationFile) throw GameException("locations.txt was not found.");
    getline(locationFile, line);
    int locationCount = 0;
    while (getline(locationFile, line) && locationCount < 7) {
        string fields[9]; int field = 0; size_t start = 0, split;
        while ((split = line.find('|', start)) != string::npos && field < 8) {
            fields[field++] = line.substr(start, split - start); start = split + 1;
        }
        fields[field++] = line.substr(start);
        if (field != 9) throw GameException("A row in locations.txt is corrupted.");
        Location& room = cottage->getLocation(locationCount);
        room.locName = fields[0];
        for (int k = 0; k < room.locName.length(); k++) if (room.locName[k] == '_') room.locName[k] = ' ';
        room.boardPosLoc = atoi(fields[1].c_str());
        if (room.boardPosLoc < 1 || room.boardPosLoc>7) throw GameException("Invalid location board position.");
        room.letterClueLoc = fields[column][0];
        room.locRow = Word1;
        room.locSearchFlag = false;
        locationCount++;
    }
    if (locationCount != 7) throw GameException("locations.txt must contain seven locations.");

    ifstream characterFile("characters.txt");
    if (!characterFile) throw GameException("characters.txt was not found.");
    getline(characterFile, line);
    int characterCount = 0;
    while (getline(characterFile, line) && characterCount < 8) {
        string fields[12]; int field = 0; size_t start = 0, split;
        while ((split = line.find('|', start)) != string::npos && field < 11) {
            fields[field++] = line.substr(start, split - start); start = split + 1;
        }
        fields[field++] = line.substr(start);
        if (field != 12) throw GameException("A row in characters.txt is corrupted.");
        string role = fields[1];
        int position = atoi(fields[3].c_str());
        if (position < 1 || position>8) throw GameException("Invalid character board position.");
        char letter = fields[column + 2][0];
        bool selectedCulprit = (role == culpritRole && role != "Victim");
        people[characterCount] = createCharacter(fields[0], role, fields[2], selectedCulprit, letter, position);
        if (selectedCulprit) culpritName = fields[0];
        peopleInterviewed[characterCount] = false;
        characterCount++;
    }
    if (characterCount != 8 || culpritName == "")
        throw GameException("characters.txt must contain the victim and seven suspects.");
}

// About file screen par dikhata hai.
void GameEngine::loadAbout() const {
    ifstream input("about.txt");
    if (!input) throw GameException("about.txt was not found.");
    string line;
    cout << "\n";
    while (getline(input, line)) cout << line << "\n";
}


// Rules screen par aatay hain.
void GameEngine::showRules() const {
    setColor(14);
    cout << "\n======================== GAME RULES ========================\n";
    cout << "Maximum turns          : " << maxTurns << "\n";
    cout << "Starting credibility   : " << startingCredibility << "\n";
    cout << "Wrong action penalty   : -" << wrongTurnPenalty << "\n";
    cout << "Wrong word penalty     : -" << wrongWordPenalty << "\n";
    cout << "Win condition          : Accuse the correct culprit\n";
    cout << "Lose condition         : Credibility reaches zero or turns end\n";
    cout << "Viewing the Scrabble board is free.\n";
    cout << "============================================================\n";
    setColor(7);
}

// Prints the main menu.
void GameEngine::showMainMenu() const {
    cout << "\n";
    setColor(7);
    setColor(14);
    cout << "==========================================================\n";
   setColor(14);
cout << "                     THE LOCKER HEIST" << endl;
cout << "                 A DETECTIVE MYSTERY GAME" << endl;

setColor(7);
setColor(14);
cout << "==========================================================\n";

setColor(11);
cout << "  [1] New Game                                             \n";
cout << "  [2] View Leader / Score Board                            \n";
cout << "  [3] About                                                \n";
cout << "  [4] Rules                                                \n";
cout << "  [5] Exit                                                 \n";

setColor(14);
cout << "==========================================================\n";

setColor(7);
}

// Prints investigation options.
void GameEngine::showGameMenu() const {
    setColor(11);
    cout << "\n----------------------- GAME MENU --------------------------\n";
    cout << " [1] Visit a Location\n";
    cout << " [2] Interview a Person\n";
    cout << " [3] View Scrabble Board (FREE)\n";
    cout << " [4] Form the Words\n";
    cout << " [5] Accuse a Suspect\n";
    cout << " [6] Quit Game\n";
    cout << "------------------------------------------------------------\n";
    setColor(7);
}

// Starts a fresh case.

void GameEngine::startNewGame() {
    resetGame();
    loadRules();
    string name = readDetectiveName();
    detective = new Detective(name, startingCredibility);
    cottage = new Cottage();
    board = new Scrabble();
    locationRack = new TileRack(7);
    characterRack = new TileRack(8);
    loadGameData();
    state = Playing;
    setColor(14);
    typeText("\nCase opened! A culprit has been secretly selected.\n");
    typeText("Investigate the cottage, interview everyone, and solve the two words.\n");
    playGame();
    setColor(7);
}

// Player ki progress dikhti hai.
void GameEngine::showStatus() const {
    setColor(10);
    cout << "\n Detective: " << detective->getName()
        << " | Credibility: " << detective->getCredibility()
        << " | Turns: " << detective->getTurns() << "/" << maxTurns << "\n";
    cout << " Location rack : "; locationRack->display(); cout << "\n";
    cout << " Character rack: "; characterRack->display(); cout << "\n";
    setColor(7);
}

// Room se letter milta hai.
void GameEngine::visitLocation() {
    cottage->displayLocations();
    setColor(13);
    int choice = readNumber("Select a location (1-7, 0 to cancel): ", 0, 7);
    setColor(7);
    if (choice == 0) return;
    Location& room = cottage->getLocation(choice - 1);
    if (room.locSearchFlag) {
        char answer;
        setColor(10);
        cout << "This location was already searched. Show its clue again? (Y/N): ";
        setColor(7);
        cin >> answer;
        inputSound();
        if (answer == 'Y' || answer == 'y')
            cout << "Clue: letter " << room.letterClueLoc << " goes to Word 1 position " << room.boardPosLoc << ".\n";
        else if (answer != 'N' && answer != 'n') throw GameException("Please enter Y or N.");
        detective->setTurns(detective->getTurns() + 1);
        return;
    }
    room.locSearchFlag = true;
    Clue clue(room.letterClueLoc, room.boardPosLoc, Word1);
    board->placeClue(clue);
    locationRack->addTile(Tile(clue.clueLetter, true));
    clueSound();
    detective->setTurns(detective->getTurns() + 1);
    cout << "\nClue collected: [" << clue.clueLetter << "] -> Word 1, position "
        << clue.cluePosition << ".\n";
}

// Credibility check hoti hai.
void GameEngine::interviewCharacter() {
    setColor(13);
    cout << "\n------------------- PEOPLE IN THE COTTAGE ------------------\n";
    setColor(7);
    for (int i = 0; i < 8; i++) {
        cout << " [" << i + 1 << "] ";
        people[i]->display();
        cout << (peopleInterviewed[i] ? "  <INTERVIEWED>" : "  <NOT INTERVIEWED>") << "\n";
    }
    int choice = readNumber("Select a person (1-8, 0 to cancel): ", 0, 8);
    if (choice == 0) return;
    int index = choice - 1;
    Character* person = people[index];
    if (peopleInterviewed[index]) {
        char answer;
        setColor(10);
        cout << "This person was already interviewed. Show the clue again? (Y/N): ";
        setColor(7);
        cin >> answer;
        inputSound();
        if (answer == 'Y' || answer == 'y')
            cout << "Clue: letter " << person->getClueLetter()
            << " goes to Word 2 position " << person->getBoardPosition() << ".\n";
        else if (answer != 'N' && answer != 'n') throw GameException("Please enter Y or N.");
        detective->setTurns(detective->getTurns() + 1);
        return;
    }
    int required = 0;
    if (person->getRole() == "Victim") required = 80;
    else if (person->getRole() == "Partner 1" || person->getRole() == "Partner 2") required = 50;
    else if (person->getRole() == "PA") required = 35;
    else if (person->getRole() == "Child") required = 75;
    if (detective->getCredibility() < required) {
        detective->setTurns(detective->getTurns() + 1);
        detective->reduceCredibility(wrongTurnPenalty);
        throw GameException("Credibility is too low to interview this person. Wrong-turn penalty applied.");
    }
    Clue clue(person->getClueLetter(), person->getBoardPosition(), Word2);
    board->placeClue(clue);
    characterRack->addTile(Tile(clue.clueLetter, true));
    clueSound();
    peopleInterviewed[index] = true;
    detective->setTurns(detective->getTurns() + 1);
    cout << "\nInterview complete: [" << clue.clueLetter << "] -> Word 2, position "
        << clue.cluePosition << ".\n";
}

// Ghalat words par penalty lagti hai.
void GameEngine::formWords() {
    if (!board->areWordsComplete()) throw GameException("Collect all seven location and eight character clues first.");
    while (detective->getTurns() < maxTurns && detective->getCredibility() > 0) {
        string first, second;
        cout << "Enter Word 1 (7 letters): "; cin >> first; inputSound();
        cout << "Enter Word 2 (8 letters): "; cin >> second; inputSound();
        detective->setTurns(detective->getTurns() + 1);
        if (first == board->getTargetWord(Word1) && second == board->getTargetWord(Word2)) {
            wordsSolved = true;
            clueSound();
            cout << "\n----------------------------------------------------------\n";
            cout << "|                    WORDS SOLVED!                         |\n";
            cout << "----------------------------------------------------------\n";
            cout << "The words are " << first << " and " << second << ".\n";
            cout << "They identify the culprit's role as: " << culpritRole << "\n";
            cout << "The culprit is: " << culpritName << "\n";
            return;
        }
        detective->reduceCredibility(wrongWordPenalty);
        errorSound();
        cout << "Incorrect words. -" << wrongWordPenalty << " credibility. Try again if possible.\n";
    }
}


// Sahi culprit par win hoti hai.
void GameEngine::accuseSuspect() {
    if (!wordsSolved) throw GameException("Solve both clue words before accusing a suspect.");
    cout << "\n---------------------- SUSPECTS ----------------------------\n";
    for (int i = 1; i < 8; i++) {
        cout << " [" << i << "] ";
        people[i]->display();
        cout << "\n";
    }
    int choice = readNumber("Who stole the locker contents? (1-7, 0 to cancel): ", 0, 7);
    if (choice == 0) return;
    detective->setTurns(detective->getTurns() + 1);
    if (people[choice]->getCulprit()) endGame(Won);
    else {
        detective->reduceCredibility(wrongTurnPenalty);
        errorSound();
        cout << "Incorrect accusation. -" << wrongTurnPenalty << " credibility.\n";
    }
}

// Score file mein result likhta hai.
void GameEngine::endGame(GameState finalState) {
    state = finalState;
    int turnsLeft = maxTurns - detective->getTurns();
    if (turnsLeft < 0) turnsLeft = 0;
    cout << "\n";
    cout << "==========================================================\n";
    if (state == Won) {
        winSound();
        setColor(9);
        typeText("                   YOU WIN!\n");
        setColor(7);
    }
    else {
        loseSound();
        typeText("|                    CASE CLOSED - YOU LOSE                |\n");
    }
    cout << "==========================================================\n";
    cout << " Detective       : " << detective->getName() << "\n";
    cout << " Culprit         : " << culpritName << " (" << culpritRole << ")\n";
    cout << " Credibility left: " << detective->getCredibility() << "\n";
    cout << " Turns left      : " << turnsLeft << "\n";
    cout << "==========================================================\n";
    scoreBoard->addResult(detective->getName(), state == Won ? "WIN" : "LOSE",
        detective->getCredibility(), turnsLeft, culpritRole);
    cout << "Result saved to leader/scoreBoard.txt.\n";
    state = Menu;
}

// Turns ya credibility khatam ho to game end.
void GameEngine::playGame() {
    while (state == Playing) {
        if (detective->getCredibility() <= 0 || detective->getTurns() >= maxTurns) {
            endGame(Lost);
            break;
        }
        showStatus();
        board->display();
        showGameMenu();
        try {
            int choice = readNumber("Choose an action: ", 1, 6);
            if (choice == 1) visitLocation();
            else if (choice == 2) interviewCharacter();
            else if (choice == 3) board->display();
            else if (choice == 4) formWords();
            else if (choice == 5) accuseSuspect();
            else if (choice == 6) {
                detective->setTurns(detective->getTurns() + 1);
                endGame(Lost);
            }
        }
        catch (GameException& error) {
            errorSound();
            setColor(12);
            cout << "\nHEIST ERROR: " << error.what() << "\n";
            setColor(7);
        }
        if (state == Playing && (detective->getCredibility() <= 0 || detective->getTurns() >= maxTurns))
            endGame(Lost);
    }
}

// Exit tak menu chalta hai.
void GameEngine::run() {
    srand((unsigned int)time(0));
    loadRules();

    setColor(10);
    typeText("\nTHE LOCKER HEIST\n");

    setColor(13);
    typeText("A wealthy owner's cottage has been robbed. Find the culprit.\n");

    setColor(7);

    while (state != Exit) {
        showMainMenu();

        try {
            int choice = readNumber("Select: ", 1, 5);

            if (choice == NewGame) startNewGame();
            else if (choice == ScoreBoard) scoreBoard->display();
            else if (choice == About) loadAbout();
            else if (choice == Rules) showRules();
            else if (choice == ExitGame) state = Exit;
        }
        catch (GameException& error) {
            errorSound();
            setColor(12);
            cout << "\nHEIST ERROR: " << error.what() << "\n";
            setColor(7);
        }
    }

    setColor(11);
    typeText("\nThank you for playing The Locker Heist!\n");

    setColor(7);

}
