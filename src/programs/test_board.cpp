#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "chess/SmartBoard.hpp"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    SmartBoard board1("1k2r2r/p1p5/3N2p1/5p2/3P3p/P1P1PB2/3K2P1/1R4R1 b - - 1 29");
    board1.print();

    SmartBoard board2("3r4/ppk2p1p/8/2p2P1B/4Q2n/2P5/PP3PP1/6K1 b - - 2 31");
    board2.print();
}