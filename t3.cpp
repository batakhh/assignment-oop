#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include <iostream>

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
    bool isNegative = false;
    
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
    
    if (num < 0) {
        isNegative = true;
        num = -num;
    }
    
    char temp[20];
    int j = 0;
    
    while (num > 0) {
        temp[j++] = '0' + (num % 10);
        num /= 10;
    }
    
    if (isNegative) {
        str[i++] = '-';
    }
    
    while (j > 0) {
        str[i++] = temp[--j];
    }
    str[i] = '\0';
}

void insertBook(char***& library, int& totalBooks, int position) {
    if (position < 0 || position > totalBooks) return;
    
    char*** newLib = new char**[totalBooks + 1];
    
    for (int i = 0; i < position; i++) {
        newLib[i] = library[i];
    }
    
    newLib[position] = new char*[MAX_LINES]();
    for (int i = 0; i < MAX_LINES; i++) {
        newLib[position][i] = nullptr;
    }
    
    for (int i = position; i < totalBooks; i++) {
        newLib[i + 1] = library[i];
    }
    
    delete[] library;
    library = newLib;
    totalBooks++;
}

void insertLine(char***& library, int& totalBooks, int book, char* text) {
    if (!text || text[0] == '\0') return;
    
    if (totalBooks == 0) {
        insertBook(library, totalBooks, 0);
        book = 0;
    }
    
    while (book >= totalBooks) {
        insertBook(library, totalBooks, totalBooks);
    }
    
    for (int l = 0; l < MAX_LINES; l++) {
        if (!library[book][l]) {
            library[book][l] = new char[strLen(text) + 1];
            strCopy(library[book][l], text);
            return;
        }
    }
    
    insertLine(library, totalBooks, book + 1, text);
}

void deleteBook(char***& library, int& totalBooks, int book) {
    if (book < 0 || book >= totalBooks || !library) return;
    
    for (int l = 0; l < MAX_LINES; l++) {
        if (library[book][l]) {
            delete[] library[book][l];
            library[book][l] = nullptr;
        }
    }
    
    delete[] library[book];
    
    for (int i = book; i < totalBooks - 1; i++) {
        library[i] = library[i + 1];
    }
    
    library[totalBooks - 1] = nullptr;
    totalBooks--;
}

bool validateLibrary(char***& library, int totalBooks) {
    if (!library && totalBooks == 0) return true;
    if (!library || totalBooks < 0) return false;
    
    for (int b = 0; b < totalBooks; b++) {
        if (!library[b]) return false;
        
        int lineCount = 0;
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b][l]) {
                lineCount++;
                if (strLen(library[b][l]) > MAX_CHARS) return false;
            }
        }
        if (lineCount > MAX_LINES) return false;
    }
    return true;
}

char* toString(char***& library, int totalBooks) {
    if (!library || totalBooks == 0) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    
    int bufferSize = 10000;
    char* result = new char[bufferSize];
    result[0] = '\0';
    
    for (int b = 0; b < totalBooks; b++) {
        char bookHeader[50] = "Book ";
        char bookNum[20];
        intToStr(b + 1, bookNum);
        strCat(bookHeader, bookNum);
        strCat(bookHeader, (char*)"\n");
        strCat(result, bookHeader);
        
        for (int l = 0; l < MAX_LINES; l++) {
            if (library[b] && library[b][l]) {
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
    
    if (!text || text[0] == '\0') return;
    
    char currentLine[MAX_CHARS + 1];
    int linePos = 0;
    currentLine[0] = '\0';
    
    char currentWord[MAX_CHARS + 1];
    int wordPos = 0;
    
    int textLen = strLen(text);
    
    for (int i = 0; i <= textLen; i++) {
        char c = text[i];
        
        if (c == ' ' || c == '\0' || i == textLen) {
            if (wordPos > 0) {
                currentWord[wordPos] = '\0';
                
                int spaceNeeded = (linePos > 0 ? 1 : 0) + wordPos;
                
                if (linePos + spaceNeeded > MAX_CHARS) {
                    if (linePos > 0) {
                        currentLine[linePos] = '\0';
                        insertLine(library, totalBooks, totalBooks - 1, currentLine);
                    }
                    
                    linePos = 0;
                    for (int j = 0; j < wordPos; j++) {
                        currentLine[linePos++] = currentWord[j];
                    }
                } else {
                    if (linePos > 0) {
                        currentLine[linePos++] = ' ';
                    }
                    for (int j = 0; j < wordPos; j++) {
                        currentLine[linePos++] = currentWord[j];
                    }
                }
                
                wordPos = 0;
            }
        } else {
            currentWord[wordPos++] = c;
        }
    }
    
    if (linePos > 0) {
        currentLine[linePos] = '\0';
        insertLine(library, totalBooks, totalBooks - 1, currentLine);
    }
}

TEST_CASE("MakeLibrary works") {
    char*** library = nullptr;
    int totalBooks = 0;
    char text[] = "Hello world test for library makeLibrary function";

    makeLibrary(text, library, totalBooks);

    REQUIRE(totalBooks > 0);
    REQUIRE(validateLibrary(library, totalBooks));
}

TEST_CASE("InsertLine works") {
    char*** library = nullptr;
    int totalBooks = 0;
    makeLibrary((char*)"Test insert line", library, totalBooks);

    char newLine[] = "Inserted line";
    insertLine(library, totalBooks, 0, newLine);

    REQUIRE(validateLibrary(library, totalBooks));
}

TEST_CASE("ToString works") {
    char*** library = nullptr;
    int totalBooks = 0;
    makeLibrary((char*)"Book one two three four five six seven eight nine ten eleven twelve", library, totalBooks);

    char* output = toString(library, totalBooks);
    REQUIRE(output != nullptr);
    
    delete[] output;
}