#pragma once

#include <vector>

void load_digits_to(std::vector<uint8_t>& mem, std::size_t offset)
{
    // digit 0
    mem[offset + 0] = 0b1111'0000;
    mem[offset + 1] = 0b1001'0000;
    mem[offset + 2] = 0b1001'0000;
    mem[offset + 3] = 0b1001'0000;
    mem[offset + 4] = 0b1111'0000;

    // digit 1
    mem[offset + 5 + 0] = 0b0010'0000;
    mem[offset + 5 + 1] = 0b0110'0000;
    mem[offset + 5 + 2] = 0b0010'0000;
    mem[offset + 5 + 3] = 0b0010'0000;
    mem[offset + 5 + 4] = 0b0111'0000;

    // digit 2
    mem[offset + 10 + 0] = 0b1111'0000;
    mem[offset + 10 + 1] = 0b0001'0000;
    mem[offset + 10 + 2] = 0b1111'0000;
    mem[offset + 10 + 3] = 0b1000'0000;
    mem[offset + 10 + 4] = 0b1111'0000;

    // digit 3
    mem[offset + 15 + 0] = 0b1111'0000;
    mem[offset + 15 + 1] = 0b0001'0000;
    mem[offset + 15 + 2] = 0b1111'0000;
    mem[offset + 15 + 3] = 0b0001'0000;
    mem[offset + 15 + 4] = 0b1111'0000;

    // digit 4
    mem[offset + 20 + 0] = 0b1001'0000;
    mem[offset + 20 + 1] = 0b1001'0000;
    mem[offset + 20 + 2] = 0b1111'0000;
    mem[offset + 20 + 3] = 0b0001'0000;
    mem[offset + 20 + 4] = 0b0001'0000;

    // digit 5
    mem[offset + 25 + 0] = 0b1111'0000;
    mem[offset + 25 + 1] = 0b1000'0000;
    mem[offset + 25 + 2] = 0b1111'0000;
    mem[offset + 25 + 3] = 0b0001'0000;
    mem[offset + 25 + 4] = 0b1111'0000;

    // digit 6
    mem[offset + 30 + 0] = 0b1111'0000;
    mem[offset + 30 + 1] = 0b1000'0000;
    mem[offset + 30 + 2] = 0b1111'0000;
    mem[offset + 30 + 3] = 0b1001'0000;
    mem[offset + 30 + 4] = 0b1111'0000;

    // digit 7
    mem[offset + 35 + 0] = 0b1111'0000;
    mem[offset + 35 + 1] = 0b0001'0000;
    mem[offset + 35 + 2] = 0b0010'0000;
    mem[offset + 35 + 3] = 0b0100'0000;
    mem[offset + 35 + 4] = 0b0100'0000;

    // digit 8
    mem[offset + 40 + 0] = 0b1111'0000;
    mem[offset + 40 + 1] = 0b1001'0000;
    mem[offset + 40 + 2] = 0b1111'0000;
    mem[offset + 40 + 3] = 0b1001'0000;
    mem[offset + 40 + 4] = 0b1111'0000;

    // digit 9
    mem[offset + 45 + 0] = 0b1111'0000;
    mem[offset + 45 + 1] = 0b1001'0000;
    mem[offset + 45 + 2] = 0b1111'0000;
    mem[offset + 45 + 3] = 0b0001'0000;
    mem[offset + 45 + 4] = 0b1111'0000;

    // digit A
    mem[offset + 50 + 0] = 0b1111'0000;
    mem[offset + 50 + 1] = 0b1001'0000;
    mem[offset + 50 + 2] = 0b1111'0000;
    mem[offset + 50 + 3] = 0b1001'0000;
    mem[offset + 50 + 4] = 0b1001'0000;

    // digit B
    mem[offset + 55 + 0] = 0b1110'0000;
    mem[offset + 55 + 1] = 0b1001'0000;
    mem[offset + 55 + 2] = 0b1110'0000;
    mem[offset + 55 + 3] = 0b1001'0000;
    mem[offset + 55 + 4] = 0b1110'0000;

    // digit C
    mem[offset + 60 + 0] = 0b1111'0000;
    mem[offset + 60 + 1] = 0b1000'0000;
    mem[offset + 60 + 2] = 0b1000'0000;
    mem[offset + 60 + 3] = 0b1000'0000;
    mem[offset + 60 + 4] = 0b1111'0000;

    // digit D
    mem[offset + 65 + 0] = 0b1110'0000;
    mem[offset + 65 + 1] = 0b1001'0000;
    mem[offset + 65 + 2] = 0b1001'0000;
    mem[offset + 65 + 3] = 0b1001'0000;
    mem[offset + 65 + 4] = 0b1110'0000;

    // digit E
    mem[offset + 70 + 0] = 0b1111'0000;
    mem[offset + 70 + 1] = 0b1000'0000;
    mem[offset + 70 + 2] = 0b1111'0000;
    mem[offset + 70 + 3] = 0b1000'0000;
    mem[offset + 70 + 4] = 0b1111'0000;

    // digit F
    mem[offset + 75 + 0] = 0b1111'0000;
    mem[offset + 75 + 1] = 0b1000'0000;
    mem[offset + 75 + 2] = 0b1111'0000;
    mem[offset + 75 + 3] = 0b1000'0000;
    mem[offset + 75 + 4] = 0b1000'0000;
}
