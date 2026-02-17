#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include <iostream>

using namespace std;
bool ancestralLink(int* parent, int size, int A, int B)
{
    
    if (A < 0 || A >= size || B < 0 || B >= size)
        return false;

    // if we found A while climbing from B
    if (A == B)
        return true;

    // if B reached the root and A was not found
    if (parent[B] == -1)
        return false;

    // recursive call
    return ancestralLink(parent, size, A, parent[B]);
}


TEST_CASE("test case 1")
{
    int size = 5;
    int parent[] = { -1, 0, 1, 2, 3 };

    REQUIRE(ancestralLink(parent, size, 0, 1) == true);
}


TEST_CASE("test case 2")
{
    int size = 6;
    int parent[] = { -1, 0, 0, 1, 1, 2 };

    REQUIRE(ancestralLink(parent, size, 0, 4) == true);
}


TEST_CASE("test case 3")
{
    int size = 6;
    int parent[] = { -1, 0, 0, 1, 2, 4 };

    REQUIRE(ancestralLink(parent, size, 3, 5) == false);
}
