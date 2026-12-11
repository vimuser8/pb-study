#include <cassert>
#include <vector>
// Where answers to exercises from chapter 3 are tested.

// array[0] array[1] lhs rhs return def fn eq test
// y² = x³ + 7 over 223
bool exercise_1_helper(int x, int y) {
    int prime = 223;
    
    int lhs = (y * y) % prime;
    int rhs = (x * x * x + 7) % prime;

    return lhs == rhs;
}

void test_exercise_1() {
    std::vector<std::vector<int>> v = {
        {192, 105, true},
        {17, 56, true},
        {200, 119, false},
        {1, 193, true},
        {42, 99, false}
    };

    for (std::vector<int> vi : v) {
        int xi = vi[0];
        int yi = vi[1];
        bool expected = static_cast<bool>(vi[2]);

        bool out = exercise_1_helper(xi, yi);
        assert(expected == out);
    }
}

int main() {
    test_exercise_1();

    return 0;
}
