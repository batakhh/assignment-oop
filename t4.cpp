#include <iostream>
using namespace std;

int max(int a, int b) {
    return (a > b) ? a : b;
}


void printPattern(int n, int current = 1, int total = -1, bool hourglass = false) {
    if (total == -1) total = hourglass ? 2 * n - 1 : 2 * n;
    if (current > total) return;
    
    int stars, spaces = 0;
    
    if (!hourglass) {
        
        if (current <= n) {
            stars = n - current + 1;
        } else {
            stars = current - n;
        }
    } else {
        // ourglass pattern
        int row;
        if (current <= n) {
            row = current;
            stars = n - row + 1;
            spaces = row - 1;
        } else {
            row = 2 * n - current;
            stars = n - row + 1;
            spaces = row - 1;
        }
    }
    
    
    for (int i = 0; i < spaces; i++) cout << " ";
    
   
    for (int i = 0; i < stars; i++) {
        cout << "*";
        if (hourglass && i < stars - 1) cout << " ";
    }
    cout << endl;
    
    printPattern(n, current + 1, total, hourglass);
}

int main() {
    cout << " Star pattern (n=4):" << endl;
    printPattern(4, 1, -1, false);
    
    cout << "\n Star pattern (n=2):" << endl;
    printPattern(2, 1, -1, false);
    
    cout << "\nHourglass (n=4)" << endl;
    printPattern(4, 1, -1, true);
    
    cout << "\n Hourglass (n=3)" << endl;
    printPattern(3, 1, -1, true);
    
    return 0;
}