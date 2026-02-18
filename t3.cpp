#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include <iostream>

using namespace std;

const int MAX_LINES = 8;
const int MAX_CHARS = 45;

int strLen(char* s) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}

void strCopy(char* dest, char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void strCat(char* dest, char* src) {
    int i = 0;
    while (dest[i] != '\0') i++;
    int j = 0;
    while (src[j] != '\0') {
        dest[i++] = src[j++];
    }
    dest[i] = '\0';
}

void intToStr(int num, char* str) {
    int i = 0;
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
    char temp[20];
    int j = 0;
    while (num > 0) {
        temp[j++] = '0' + (num % 10);
        num /= 10;
    }
    while (j > 0) {
        str[i++] = temp[--j];
    }
    str[i] = '\0';
}

void insertBook(char***& library, int& totalBooks, int position) {
    char*** newLib = new char**[totalBooks + 1];
    for (int i = 0; i < totalBooks; i++)
        newLib[i] = library[i];

    newLib[totalBooks] = new char*[MAX_LINES];
    for (int i = 0; i < MAX_LINES; i++)
        newLib[totalBooks][i] = nullptr;

    delete[] library;
    library = newLib;
    totalBooks++;
}

void insertLine(char***& library, int& totalBooks, int book, char* text) {
    if (totalBooks == 0)
        insertBook(library, totalBooks, 0);

    for (int i = 0; i < MAX_LINES; i++) {
        if (library[book][i] == nullptr) {
            library[book][i] = new char[strLen(text) + 1];
            strCopy(library[book][i], text);
            return;
        }
    }
}

void deleteBook(char***& library, int& totalBooks, int book) {
    for (int i = 0; i < MAX_LINES; i++)
        delete[] library[book][i];
    delete[] library[book];
    totalBooks--;
}

bool validateLibrary(char***& library, int totalBooks) {
    if (totalBooks < 0) return false;
    return true;
}

char* toString(char***& library, int totalBooks) {
    char* result = new char[1000];
    result[0] = '\0';

    for (int b = 0; b < totalBooks; b++) {
        char header[20] = "book ";
        char num[10];
        intToStr(b + 1, num);
        strCat(header, num);
        strCat(header, (char*)"\n");
        strCat(result, header);

        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                strCat(result, library[b][l]);
                strCat(result, (char*)"\n");
            }
        }
    }
    return result;
}

void makeLibrary(char* text, char***& library, int& totalBooks) {
    totalBooks = 0;
    library = nullptr;
    insertBook(library, totalBooks, 0);
    insertLine(library, totalBooks, 0, text);
}

void copyText(char* source, char*& clipboard) {
    if (clipboard) delete[] clipboard;
    clipboard = new char[strLen(source) + 1];
    strCopy(clipboard, source);
}

void cutText(char*& source, char*& clipboard) {
    copyText(source, clipboard);
    source[0] = '\0';
}

void pasteText(char*& destination, char* clipboard) {
    strCopy(destination, clipboard);
}

void createSampleLibrary(char***& library, int& totalBooks) {
    totalBooks = 0;
    library = nullptr;
    
    insertBook(library, totalBooks, 0);
    insertLine(library, totalBooks, 0, (char*)"the quick brown fox jumps over the lazy dog");
    insertLine(library, totalBooks, 0, (char*)"to be or not to be, that is the question");
    insertLine(library, totalBooks, 0, (char*)"all that glitters is not gold");
    
    insertBook(library, totalBooks, 1);
    insertLine(library, totalBooks, 1, (char*)"it was the best of times, it was the worst of times");
    insertLine(library, totalBooks, 1, (char*)"a journey of a thousand miles begins with a single step");
}

void demonstrateQuestion3() {
    cout << "\nquestion 3: cut, copy, paste demo\n";
    
    char*** library = nullptr;
    int totalBooks = 0;
    char* clipboard = nullptr;
    
    cout << "\nstep 1: creating sample library\n";
    createSampleLibrary(library, totalBooks);
    char* output = toString(library, totalBooks);
    cout << output;
    delete[] output;
    
    cout << "\nstep 2: copy operation\n";
    cout << "copying line 2 from book 1: \"" << library[0][1] << "\"\n";
    copyText(library[0][1], clipboard);
    cout << "clipboard: \"" << clipboard << "\"\n";
    
    cout << "\nstep 3: paste operation\n";
    cout << "pasting to book 2 as new line\n";
    insertLine(library, totalBooks, 1, clipboard);
    output = toString(library, totalBooks);
    cout << output;
    delete[] output;
    
    cout << "\nstep 4: cut operation\n";
    cout << "cutting line 1 from book 1: \"" << library[0][0] << "\"\n";
    cutText(library[0][0], clipboard);
    cout << "clipboard: \"" << clipboard << "\"\n";
    cout << "line 1 in book 1 is now empty\n";
    
    output = toString(library, totalBooks);
    cout << output;
    delete[] output;
    
    cout << "\nstep 5: paste cut text\n";
    cout << "pasting cut text back to book 1 as new line\n";
    insertLine(library, totalBooks, 0, clipboard);
    
    output = toString(library, totalBooks);
    cout << output;
    delete[] output;
    
    cout << "\nstep 6: cleanup\n";
    if (clipboard) {
        delete[] clipboard;
    }
    
    for (int b = 0; b < totalBooks; b++) {
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                delete[] library[b][l];
            }
        }
        delete[] library[b];
    }
    delete[] library;
    cout << "cleanup complete\n";
}

void demo() {
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] = "this is the original line in the book";
    makeLibrary(text, library, totalBooks);

    cout << "\ninitial library:\n";
    char* output = toString(library, totalBooks);
    cout << output << endl;
    delete[] output;

    char* clipboard = nullptr;

    cout << "copying first line...\n";
    copyText(library[0][0], clipboard);
    cout << "clipboard: " << clipboard << endl;

    cout << "cutting first line...\n";
    cutText(library[0][0], clipboard);
    output = toString(library, totalBooks);
    cout << output << endl;
    delete[] output;

    cout << "pasting back...\n";
    pasteText(library[0][0], clipboard);
    output = toString(library, totalBooks);
    cout << output << endl;
    delete[] output;

    delete[] clipboard;
}

TEST_CASE("makelibrary works") {
    char*** library = nullptr;
    int totalBooks = 0;
    char text[] = "hello world";
    makeLibrary(text, library, totalBooks);
    REQUIRE(totalBooks > 0);
    
    for (int b = 0; b < totalBooks; b++) {
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                delete[] library[b][l];
            }
        }
        delete[] library[b];
    }
    delete[] library;
}

TEST_CASE("insertline works") {
    char*** library = nullptr;
    int totalBooks = 0;
    makeLibrary((char*)"test", library, totalBooks);
    char newLine[] = "inserted";
    insertLine(library, totalBooks, 0, newLine);
    REQUIRE(validateLibrary(library, totalBooks));
    
    for (int b = 0; b < totalBooks; b++) {
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                delete[] library[b][l];
            }
        }
        delete[] library[b];
    }
    delete[] library;
}

TEST_CASE("tostring works") {
    char*** library = nullptr;
    int totalBooks = 0;
    makeLibrary((char*)"book text", library, totalBooks);
    char* output = toString(library, totalBooks);
    REQUIRE(output != nullptr);
    delete[] output;
    
    for (int b = 0; b < totalBooks; b++) {
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                delete[] library[b][l];
            }
        }
        delete[] library[b];
    }
    delete[] library;
}

TEST_CASE("copy and paste work") {
    char*** library = nullptr;
    int totalBooks = 0;
    char* clipboard = nullptr;
    
    makeLibrary((char*)"original text", library, totalBooks);
    
    copyText(library[0][0], clipboard);
    REQUIRE(clipboard != nullptr);
    REQUIRE(strLen(clipboard) > 0);
    
    insertLine(library, totalBooks, 0, clipboard);
    REQUIRE(library[0][1] != nullptr);
    REQUIRE(strLen(library[0][1]) > 0);
    
    delete[] clipboard;
    for (int b = 0; b < totalBooks; b++) {
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                delete[] library[b][l];
            }
        }
        delete[] library[b];
    }
    delete[] library;
}

TEST_CASE("cut works") {
    char*** library = nullptr;
    int totalBooks = 0;
    char* clipboard = nullptr;
    
    makeLibrary((char*)"text to cut", library, totalBooks);
    
    cutText(library[0][0], clipboard);
    REQUIRE(library[0][0][0] == '\0');
    REQUIRE(clipboard != nullptr);
    REQUIRE(strLen(clipboard) > 0);
    
    delete[] clipboard;
    for (int b = 0; b < totalBooks; b++) {
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                delete[] library[b][l];
            }
        }
        delete[] library[b];
    }
    delete[] library;
}

struct runDemo {
    runDemo() {}
    
    ~runDemo() {
        static bool ran = false;
        if (!ran) {
            ran = true;
            cout << "\n";
            demonstrateQuestion3();
            cout << "\n";
            demo();
        }
    }
};

runDemo run;
