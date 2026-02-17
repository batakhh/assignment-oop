#include "pch.h"
//#include "H.h" // Your file path here
#include <gtest/gtest.h>

bool ancestralLink(int* parent, int size, int A, int B);

TEST(AncestralTest, T1) 
{
    int size = 5;
    int parent[] = { -1, 0, 1, 2, 3 }; 
    EXPECT_TRUE(ancestralLink(parent, size, 0, 1));
}

TEST(AncestralTest, T2) 
{
    int size = 6;
    int parent[] = { -1, 0, 0, 1, 1, 2 };
    EXPECT_TRUE(ancestralLink(parent, size, 0, 4));
}

TEST(AncestralTest, T3) 
{
    int size = 6;
    int parent[] = { -1, 0, 0, 1, 2, 4 };
    EXPECT_FALSE(ancestralLink(parent, size, 3, 5));
}

int main(int argc, char** argv) 
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}