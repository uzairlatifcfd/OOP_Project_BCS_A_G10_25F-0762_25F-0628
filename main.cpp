#include "heist.h"

 Game yahan se start hoti hai.
Aakhri error yahan handle hota hai.
int main() {
    try {
        Beep(600, 100);
        Beep(900, 120);
        GameEngine::getInstance().run();
    }
    catch (GameException& error) {
        errorSound();
        setColor(12);
        cout << "\nHEIST ERROR: " << error.what() << "\n";
        setColor(7);
        return 1;
    }
    return 0;
}
