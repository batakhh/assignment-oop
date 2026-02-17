#include "pch.h"
#include <gtest/gtest.h>

void makeLibrary(char* text, char***& library, int& totalBooks);
void copyText(char***& library, int totalBooks,
    int fromBook, int toBook,
    int fromLine, int toLine,
    char*& clipboard);

void cutText(char***& library, int& totalBooks,
    int fromBook, int toBook,
    int fromLine, int toLine,
    char*& clipboard);

void pasteText(char***& library, int& totalBooks,
    char* clipboard, int atBook, int atLine);

void deleteBook(char***& library, int& totalBooks, int book);
void insertBook(char***& library, int& totalBooks, int position);
void insertLine(char***& library, int& totalBooks, int book, char* text);
void mergeBooks(char***& library, int& totalBooks, int book1, int book2);
bool validateLibrary(char***& library, int totalBooks);
char* toString(char***& library, int totalBooks);

bool sameText(const char* a, const char* b)
{
    int i = 0;
    while (a[i] && b[i])
    {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

TEST(LibraryTest, MakeLibrary)
{
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] = "In the heart of an ancient forest, lived a clever fox named Felix. He loved exploring hidden paths and listening to the songs of the birds that chirped at dawn. One morning, he found a glowing stone under a giant oak tree, shimmering with magical light. Curious, Felix touched the stone and suddenly the forest around him came alive with sparkling colors. Trees whispered secrets, streams sang melodies, and creatures peeked from the bushes, watching the fox in surprise, as if the forest itself was alive. Felix realized the stone was a gift from the forest spirits. He promised to protect the woods, keeping its magic safe and pure. From that day, he became the guardian of the enchanted forest, helping lost animals find their way and keeping harmony all around for generations to come.";


    makeLibrary(text, library, totalBooks);

    ASSERT_EQ(totalBooks, 3);

    ASSERT_NE(library, nullptr);
    ASSERT_TRUE(validateLibrary(library, totalBooks));

    char* output = toString(library, totalBooks);
    ASSERT_NE(output, nullptr);
}

TEST(LibraryTest, ValidateLibrary)
{
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] = "Validation test text.";

    makeLibrary(text, library, totalBooks);

    ASSERT_TRUE(validateLibrary(library, totalBooks));
}

TEST(LibraryTest, ToStringOutput)
{
    char*** library = nullptr;
    int totalBooks = 0;

char text[] = "In the heart of an ancient forest, lived a clever fox named Felix. He loved exploring hidden paths and listening to the songs of the birds that chirped at dawn. One morning, he found a glowing stone under a giant oak tree, shimmering with magical light. Curious, Felix touched the stone and suddenly the forest around him came alive with sparkling colors. Trees whispered secrets, streams sang melodies, and creatures peeked from the bushes, watching the fox in surprise, as if the forest itself was alive. Felix realized the stone was a gift from the forest spirits. He promised to protect the woods, keeping its magic safe and pure. From that day, he became the guardian of the enchanted forest, helping lost animals find their way and keeping harmony all around for generations to come.";

    makeLibrary(text, library, totalBooks);

    char* output = toString(library, totalBooks);

    ASSERT_NE(output, nullptr);
    ASSERT_GT(totalBooks, 2);
}

TEST(LibraryTest, CopyText)
{
    char*** library = nullptr;
    int totalBooks = 0;
    char* clipboard = nullptr;

    char text[] = "Copy function test.";

    makeLibrary(text, library, totalBooks);
    copyText(library, totalBooks, 0, 0, 0, 0, clipboard);

    ASSERT_NE(clipboard, nullptr);
}

TEST(LibraryTest, CutText)
{
    char*** library = nullptr;
    int totalBooks = 0;
    char* clipboard = nullptr;

    char text[] = "Cut function test.";

    makeLibrary(text, library, totalBooks);
    cutText(library, totalBooks, 0, 0, 0, 0, clipboard);

    ASSERT_NE(clipboard, nullptr);
    ASSERT_TRUE(validateLibrary(library, totalBooks));
}

TEST(LibraryTest, PasteText)
{
    char*** library = nullptr;
    int totalBooks = 0;
    char* clipboard = nullptr;

    char text[] = "Paste function test.";

    makeLibrary(text, library, totalBooks);
    copyText(library, totalBooks, 0, 0, 0, 0, clipboard);
    pasteText(library, totalBooks, clipboard, 0, 1);

    ASSERT_TRUE(validateLibrary(library, totalBooks));
}

TEST(LibraryTest, InsertBook)
{
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] = "Insert book test.";

    makeLibrary(text, library, totalBooks);
    int oldCount = totalBooks;

    insertBook(library, totalBooks, 0);

    ASSERT_EQ(totalBooks, oldCount + 1);
}

TEST(LibraryTest, DeleteBook)
{
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] = "Delete book test.";

    makeLibrary(text, library, totalBooks);
    insertBook(library, totalBooks, 0);

    int oldCount = totalBooks;
    deleteBook(library, totalBooks, 0);

    ASSERT_EQ(totalBooks, oldCount - 1);
}

TEST(LibraryTest, InsertLine)
{
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] = "Insert line test.";

    makeLibrary(text, library, totalBooks);

    char newLine[] = "This is a new inserted line.";
    insertLine(library, totalBooks, 0, newLine);

    ASSERT_TRUE(validateLibrary(library, totalBooks));
}

TEST(LibraryTest, MergeBooks)
{
    char*** library = nullptr;
    int totalBooks = 0;

    char text[] =
        "This is first book content. "
        "This is second book content.";

    makeLibrary(text, library, totalBooks);

    if (totalBooks > 1)
    {
        mergeBooks(library, totalBooks, 0, 1);
        ASSERT_EQ(totalBooks, 1);
    }
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
