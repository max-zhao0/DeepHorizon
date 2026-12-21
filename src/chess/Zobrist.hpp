#pragma once

#include <array>
#include <bitset>
#include <random>
#include <cmath>

#define ZOBRIST_SIZE 64 // Maximum 64

class Zobrist {
    private:
    std::mt19937 rng;

    std::array<std::array<std::array<std::bitset<ZOBRIST_SIZE>, 12>, 8>, 8> squares_hashes;
    std::array<std::array<std::bitset<ZOBRIST_SIZE>, 2>, 2> castling_rights_hashes;
    std::array<std::array<std::bitset<ZOBRIST_SIZE>, 8>, 2> enpassant_rights_hashes;
    std::bitset<ZOBRIST_SIZE> white_to_move_hash;

    std::bitset<ZOBRIST_SIZE> random_bitstring() {
        static unsigned long long max_value = std::pow(2, ZOBRIST_SIZE);
        std::uniform_int_distribution<unsigned long long> dist64(0, max_value);
        // TODO: Fill in a bitset
    }

    public:
    Zobrist() {
        std::random_device dev;
        std::mt19937 new_rng(dev());
        rng = new_rng;
    }
};