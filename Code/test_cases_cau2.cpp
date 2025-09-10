#include <gtest/gtest.h>
#include <cmath>
#include <iostream>
using namespace std;

// ==========================
// Functions to be tested
// ==========================
int f1(int x) {
    if (x > 10)
        return 2 * x;
    else
        return -x;
}

// Hàm cố tình sai (buggy)
int f1_error(int x) {
    if (x > 10)
        return 2 * x;
    else if (x > 0) // sai: bỏ trường hợp x == 0
        return -x;
    else
        return 2 * x; // sai: khi x âm, nhân 2 thay vì đổi dấu
}

int f2(int x) {
    if (x < 2)
        return -x; // cần đặt trước để tránh bị else-if che mất
    else if (x < 10)
        return 2 * x;
    else
        return 2 * x;
}

int f3(int x) {
    // logic gốc luôn trả về 2*x
    if (log(x * x * cos(x)) < 3 * x)
        return 2 * x;
    else
        return 2 * x;
}

int findMax(int num1, int num2, int num3) {
    int maxVal = num1;
    if (num2 > maxVal) maxVal = num2;
    if (num3 > maxVal) maxVal = num3;
    return maxVal;
}

// Giải phương trình trùng phương: ax^4 + bx^2 + c = 0
int solveQuartic(double a, double b, double c, double x[]) {
    if (a == 0 && b == 0 && c == 0) {
        return -1; // vô số nghiệm
    }
    if (a == 0 && b == 0) {
        return 0; // c != 0, vô nghiệm
    }
    if (a == 0) {
        double y = -c / b; // phương trình b*y + c = 0
        if (y < 0) return 0;
        x[0] = sqrt(y);
        x[1] = -sqrt(y);
        return 2;
    }
    double delta = b * b - 4 * a * c;
    if (delta < 0) return 0;
    double y1 = (-b + sqrt(delta)) / (2 * a);
    double y2 = (-b - sqrt(delta)) / (2 * a);
    int count = 0;
    if (y1 >= 0) {
        x[count++] = sqrt(y1);
        x[count++] = -sqrt(y1);
    }
    if (y2 >= 0 && y2 != y1) {
        x[count++] = sqrt(y2);
        x[count++] = -sqrt(y2);
    }
    return count;
}

// ==========================
// Unit Tests
// ==========================

// a) Test for f1
TEST(FunctionF1, BasicCases) {
    EXPECT_EQ(f1(11), 22);  // x > 10
    EXPECT_EQ(f1(10), -10); // x == 10
    EXPECT_EQ(f1(-5), 5);   // x < 0
}

// b) Test for buggy f1
TEST(FunctionF1_Buggy, DetectError) {
    EXPECT_EQ(f1_error(11), 22);   // đúng
    EXPECT_EQ(f1_error(10), -10);  // đúng
    EXPECT_EQ(f1_error(-5), 5);    // lỗi: thực tế trả về -10
}

// c) Test for f2
TEST(FunctionF2, BasicCases) {
    EXPECT_EQ(f2(1), -1);   // x < 2
    EXPECT_EQ(f2(5), 10);   // 2 <= x < 10
    EXPECT_EQ(f2(10), 20);  // x >= 10
}

// d) Test for f3 (luôn trả về 2*x)
TEST(FunctionF3, AlwaysSame) {
    EXPECT_EQ(f3(1), 2);
    EXPECT_EQ(f3(5), 10);
}

// e) Test for findMax
TEST(FunctionFindMax, BasicCases) {
    EXPECT_EQ(findMax(3, 2, 1), 3);
    EXPECT_EQ(findMax(1, 3, 2), 3);
    EXPECT_EQ(findMax(1, 2, 3), 3);
    EXPECT_EQ(findMax(5, 5, 5), 5); // đã sửa bug
}

// Practice 1: solveQuartic
TEST(SolveQuartic, InfiniteSolutions) {
    double x[4];
    EXPECT_EQ(solveQuartic(0, 0, 0, x), -1);
}

TEST(SolveQuartic, NoSolution) {
    double x[4];
    EXPECT_EQ(solveQuartic(0, 0, 2, x), 0);
}

TEST(SolveQuartic, LinearCasePositive) {
    double x[4];
    int n = solveQuartic(0, 2, -8, x);
    EXPECT_EQ(n, 2);
    EXPECT_NEAR(x[0], 2.0, 1e-6);
    EXPECT_NEAR(x[1], -2.0, 1e-6);
}

TEST(SolveQuartic, LinearCaseNegative) {
    double x[4];
    int n = solveQuartic(0, 2, 8, x); // y = -4 < 0 => vô nghiệm
    EXPECT_EQ(n, 0);
}

TEST(SolveQuartic, QuadraticCaseTwoY) {
    double x[4];
    int n = solveQuartic(1, -5, 4, x); 
    EXPECT_GT(n, 0); // có nghiệm
}

TEST(SolveQuartic, QuadraticCaseDeltaNegative) {
    double x[4];
    int n = solveQuartic(1, 2, 10, x); // delta < 0
    EXPECT_EQ(n, 0);
}

TEST(SolveQuartic, QuadraticCaseDoubleRoot) {
    double x[4];
    int n = solveQuartic(1, 4, 4, x); // y < 0 => không nghiệm
    EXPECT_EQ(n, 0);
}

// ==========================
// Main function to run tests
// ==========================
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
