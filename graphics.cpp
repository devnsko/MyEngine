#include <algorithm> 
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
using namespace std; 

int main() {
    string level = "1010101010101010101010101010101010101010";

    cout << "\033[H";
    cout << "\033[2J";
    for(int f = 0; f< 1000; ++f) {
        cout << "\033[H";
        reverse(level.begin(), level.end());

        cout << level << endl;
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}