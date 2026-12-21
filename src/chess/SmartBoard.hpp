#pragma once

#include <array>
#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>
#include <bitset>
#include <cctype>

#include "chess/Board.hpp"
#include "chess/Move.hpp"
#include "chess/Zobrist.hpp"

class SmartBoard {
    private:
    Board board;
    std::vector<std::bitset<ZOBRIST_SIZE>> hashes_since_irrev;

    public:
    SmartBoard() {
        // Sets the starting position
        hashes_since_irrev = {};
        board.side_to_move = 1;
        board.enpassant_rights.fill(-1);
        board.castling_rights.fill({true, true});

        board.squares[0][0] = 4;
        board.squares[1][0] = 2;
        board.squares[2][0] = 3;
        board.squares[3][0] = 5;
        board.squares[4][0] = 6;
        board.squares[5][0] = 3;
        board.squares[6][0] = 2;
        board.squares[7][0] = 4;
        for (int file = 0; file < 8; file++) {
            board.squares[file][1] = 1;
            board.squares[file][6] = -1;
            board.squares[file][7] = -board.squares.at(file).at(0);
            for (int rank = 2; rank <= 5; rank++) {
                board.squares[file][rank] = 0;
            }
        }
    }

    SmartBoard(std::string fen) {
        // No handling for 50 move and 3 move
        board.side_to_move = 1;
        board.enpassant_rights.fill(-1);
        board.castling_rights.at(0).fill(false);
        board.castling_rights.at(1).fill(false);
        board.squares.fill({0, 0, 0, 0, 0, 0, 0, 0});
        
        int file = 0;
        int rank = 7;
        for (int ichar = 0; ichar < fen.length(); ichar++) {
            if (std::isdigit(fen[ichar])) {
                int cint = fen[ichar] - '0';
                file += cint;
            } else if (fen[ichar] == '/') {
                if (file != 8) {
                    throw std::invalid_argument("file out of range");
                }
                file = 0;
                rank--;
            } else if (fen[ichar] == ' ') {
                // Terminate board reading
                if ((rank != 0) || (file != 8)) {
                    throw std::invalid_argument("Incorrect termination point");
                }
                if (fen[ichar+1] == 'b') {
                    board.side_to_move = -1;
                }
                for (int jchar = ichar+3; jchar < ichar+8; jchar++) {
                    if (fen[jchar] == ' ') {
                        // TODO: read in en passant rights
                        break;
                    }
                    switch (fen[jchar]) {
                        case 'K':
                            board.castling_rights[0][1] = true;
                            break;
                        case 'Q':
                            board.castling_rights[0][0] = true;
                            break;
                        case 'k':
                            board.castling_rights[1][1] = true;
                            break;
                        case 'q':
                            board.castling_rights[1][0] = true;
                            break;
                    }
                }
                break;
            } else {
                switch(fen[ichar]) {
                    case 'p':
                        board.squares[file][rank] = -1;
                        break;
                    case 'n':
                        board.squares[file][rank] = -2;
                        break;
                    case 'b':
                        board.squares[file][rank] = -3;
                        break;
                    case 'r':
                        board.squares[file][rank] = -4;
                        break;
                    case 'q':
                        board.squares[file][rank] = -5;
                        break;
                    case 'k':
                        board.squares[file][rank] = -6;
                        break;
                    case 'P':
                        board.squares[file][rank] = 1;
                        break;
                    case 'N':
                        board.squares[file][rank] = 2;
                        break;
                    case 'B':
                        board.squares[file][rank] = 3;
                        break;
                    case 'R':
                        board.squares[file][rank] = 4;
                        break;
                    case 'Q':
                        board.squares[file][rank] = 5;
                        break;
                    case 'K':
                        board.squares[file][rank] = 6;
                        break;
                }
                file++;
            }
        }
    }

    Board* get_board() {
        return &board;
    }

    bool is_check(int color) {
        int king_file = -1;
        int king_rank = -1;
        if (color > 0) {
            king_file = board.white_king_file;
            king_rank = board.white_king_rank;
        } else if (color < 0) {
            king_file = board.black_king_file;
            king_rank = board.black_king_rank;
        }

        // Lateral checks
        int polarized_piece_id;
        for (int file = king_file + 1; file < 8; file++) {
            polarized_piece_id = board.squares[file][king_rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                // Opposing queen or rook on the file
                return true;
            } else if (polarized_piece_id != 0) {
                // Other obstruction
                break;
            }
        }
        for (int file = king_file - 1; file >= 0; file--) {
            polarized_piece_id = board.squares[file][king_rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int rank = king_rank + 1; rank < 8; rank++) {
            polarized_piece_id = board.squares[king_file][rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int rank = king_rank - 1; rank >= 0; rank--) {
            polarized_piece_id = board.squares[king_file][rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }

        // TODO: diagonal checks
    }

    std::vector<Move> get_legal_moves() {
        std::vector<Move> legal_moves;

        for (int file = 0; file < 8; file++) {
            for (int rank = 0; rank < 8; rank++) {
                // TODO
            }
        }

        return legal_moves;
    }

    void apply_move(const Move& move, bool trusting=true) {
        if (!trusting && !move.is_legal(board)) {
            throw std::invalid_argument("Illegal move");
        }
    }

    std::string to_fen() const {
        // TODO
    }

    void print() const {
        for (int rank = 7; rank >= 0; rank--) {
            for (int file = 0; file < 8; file++) {
                switch(board.squares[file][rank]) {
                    case 0:
                        std::cout << "  ";
                        break;
                    case 1:
                        std::cout << "♟ ";
                        break;
                    case 2:
                        std::cout << "♞ ";
                        break;
                    case 3:
                        std::cout << "♝ ";
                        break;
                    case 4:
                        std::cout << "♜ ";
                        break;
                    case 5:
                        std::cout << "♛ ";
                        break;
                    case 6:
                        std::cout << "♚ ";
                        break;
                    case -1:
                        std::cout << "♙ ";
                        break;
                    case -2:
                        std::cout << "♘ ";
                        break;
                    case -3:
                        std::cout << "♗ ";
                        break;
                    case -4:
                        std::cout << "♖ ";
                        break;
                    case -5:
                        std::cout << "♕ ";
                        break;
                    case -6:
                        std::cout << "♔ ";
                        break;
                    default:
                        std::cout << "! ";
                }
            }
            std::cout << std::endl;
        }
    }
};