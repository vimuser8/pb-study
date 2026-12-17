// This is a temp file for the purpose of running tests with field element math using U256 integers
#pragma once
#include "u256.h"

class FE256 {
public:
    FE256(U256 num, U256 prime);
    bool operator==(const FE256& other) const;
    FE256 operator+(const FE256& other) const;
    FE256 operator-(const FE256& other) const;

private:
    U256 num_;
    U256 prime_;
};
