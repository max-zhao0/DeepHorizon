#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <iostream>

#include "chess/SmartBoard.hpp"

int test_is_check() {
    // Rook check
    Board board1("1k2r2r/p1p5/3N2p1/5p2/3P3p/P1P1PB2/3K2P1/1R4R1 b - - 1 29");
    if (!board1.is_check(-1)) {
        board1.print();
        return 1;
    }

    // Not check
    Board board2("3r4/ppk2p1p/8/2p2P1B/4Q2n/2P5/PP3PP1/6K1 b - - 2 31");
    if (board2.is_check(-1) || board2.is_check(1)) {
        board2.print();
        return 2;
    }

    // Queen check
    Board board3("6k1/5p2/pQ1N3p/3b2p1/P7/6P1/5PP1/q5K1 w - - 1 30");
    if (!board3.is_check(1)) {
        board3.print();
        return 3;
    }

    // Bishop check
    Board board4("1n1R4/1bp2Npk/1p4rp/pP3p2/P4P2/2P1P3/7P/5R1K w - - 2 30");
    if (!board4.is_check(1)) {
        board4.print();
        return 4;
    }

    // Not check
    Board board5("1n2r1k1/1bp2rp1/1pN1q1Np/pP3p2/P3QP2/2P1P3/6PP/3R1RK1 w - - 0 25");
    if (board5.is_check(1) || board5.is_check(-1)) {
        board5.print();
        return 5;
    }

    // Pawn check
    Board board6("rnbq1bnr/pppp1ppp/4k3/3Pp3/8/4PN2/PPP2PPP/RNBQKB1R b KQ - 0 4");
    if (!board6.is_check(-1)) {
        board6.print();
        return 6;
    }

    // Not check 
    Board board7("r1bq1bnr/pppn1kpp/3p1p2/3Pp3/1PP1P3/5N2/P2NBPPP/R1BQK2R b KQ - 0 9");
    if (board7.is_check(-1) || board7.is_check(1)) {
        board7.print();
        return 7;
    }

    // Knight check
    Board board8("r1bqkb1r/ppp1pppp/8/8/3n2n1/2NQ4/PPP1KPPP/R1B2BNR w kq - 3 89");
    if (!board8.is_check(1)) {
        board8.print();
        return 8;
    }
    
    return 0;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    
    int is_check_result = test_is_check();
    if (is_check_result != 0) {
        std::cout << "is_check FAILED on instance " << is_check_result << std::endl;
    } else {
        std::cout << "is_check passed" << std::endl;
    }

    return 0;
}