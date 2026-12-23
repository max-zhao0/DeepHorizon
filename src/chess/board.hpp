#pragma once

#include <array>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype>

#include "utils/string.hpp"

class Board {
    public:
    std::array<std::array<int, 8>, 8> squares;
    std::array<std::array<bool, 2>, 2> castling_rights; // {{wq, wk}, {bq, bk}}
    std::array<int, 2> enpassant_rights; // Coordinates of capturable square
    int side_to_move;

    int white_king_file = -1;
    int white_king_rank = -1;
    int black_king_file = -1;
    int black_king_rank = -1;

    Board(
        std::array<std::array<int, 8>, 8>& in_squares,
        std::array<std::array<bool, 2>, 2>& in_castling_rights,
        std::array<int, 2>& in_enpassant_rights,
        int in_side_to_move,
        int in_white_king_file,
        int in_white_king_rank,
        int in_black_king_file,
        int in_black_king_rank
    ) {
        squares = in_squares;
        castling_rights = in_castling_rights;
        enpassant_rights = in_enpassant_rights;
        side_to_move = in_side_to_move;

        white_king_file = in_white_king_file;
        white_king_rank = in_white_king_rank;
        black_king_file = in_black_king_file;
        black_king_rank = in_black_king_rank;
    }

    Board(
        std::array<std::array<int, 8>, 8>& in_squares,
        std::array<std::array<bool, 2>, 2>& in_castling_rights,
        std::array<int, 2>& in_enpassant_rights,
        int in_side_to_move
    ) {
        squares = in_squares;
        castling_rights = in_castling_rights;
        enpassant_rights = in_enpassant_rights;
        side_to_move = in_side_to_move;

        for (int file = 0; file < 8; file++) {
            for (int rank = 0; rank < 8; rank++) {
                if (squares[file][rank] == 6) {
                    white_king_file = file;
                    white_king_rank = rank;
                } else if (squares[file][rank] == -6) {
                    black_king_file = file;
                    black_king_rank = rank;
                }
            }
        }
    }

    Board(std::string fen) {
        side_to_move = 1;
        enpassant_rights.fill(-1);
        castling_rights[0].fill(false);
        castling_rights[1].fill(false);
        squares.fill({0, 0, 0, 0, 0, 0, 0, 0});

        std::vector<std::string> fen_split = utils::split(fen);
        if (fen_split.size() != 6) {
            throw std::invalid_argument("FEN: wrong number of spaces");
        }

        // Set the squares
        std::vector<std::string> fen_squares = utils::split(fen_split[0], '/');
        if (fen_squares.size() != 8) {
            throw std::invalid_argument("FEN: wrong number of ranks");
        }
        std::string rank_string;
        for (int rank = 0; rank < 8; rank++) {
            rank_string = fen_squares[7 - rank];
            int file = 0;
            for (char c : rank_string) {
                if (std::isdigit(c)) {
                    file += (int) (c - '0');
                } else {
                    switch(c) {
                        case 'p':
                            squares.at(file).at(rank) = -1;
                            break;
                        case 'n':
                            squares.at(file).at(rank) = -2;
                            break;
                        case 'b':
                            squares.at(file).at(rank) = -3;
                            break;
                        case 'r':
                            squares.at(file).at(rank) = -4;
                            break;
                        case 'q':
                            squares.at(file).at(rank) = -5;
                            break;
                        case 'k':
                            squares.at(file).at(rank) = -6;
                            break;
                        case 'P':
                            squares.at(file).at(rank) = 1;
                            break;
                        case 'N':
                            squares.at(file).at(rank) = 2;
                            break;
                        case 'B':
                            squares.at(file).at(rank) = 3;
                            break;
                        case 'R':
                            squares.at(file).at(rank) = 4;
                            break;
                        case 'Q':
                            squares.at(file).at(rank) = 5;
                            break;
                        case 'K':
                            squares.at(file).at(rank) = 6;
                            break;
                    }
                    file++;
                }
            }
        }

        // Set side to move
        if (fen_split[1].at(0) == 'b') {
            side_to_move = -1;
        }

        // Set castling rights
        for (char c : fen_split[2]) {
            switch (c) {
                case 'K':
                    castling_rights[0][1] = true;
                    break;
                case 'Q':
                    castling_rights[0][0] = true;
                    break;
                case 'k':
                    castling_rights[1][1] = true;
                    break;
                case 'q':
                    castling_rights[1][0] = true;
                    break;
            }
        }

        // Set en passant target
        if (fen_split[3].at(0) != '-') {
            enpassant_rights[0] = (int) (fen_split[3].at(0) - 'a');
            enpassant_rights[1] = (int) (fen_split[3].at(1) - '1');
        }

        // TODO: handle 50 move
    }

    Board() {}

    bool is_check(int color) {
        int king_file = -1;
        int king_rank = -1;
        if (color > 0) {
            king_file = white_king_file;
            king_rank = white_king_rank;
        } else if (color < 0) {
            king_file = black_king_file;
            king_rank = black_king_rank;
        }

        // Lateral checks
        int polarized_piece_id;
        for (int file = king_file + 1; file < 8; file++) {
            polarized_piece_id = squares[file][king_rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                // Opposing queen or rook on the file
                return true;
            } else if (polarized_piece_id != 0) {
                // Other obstruction
                break;
            }
        }
        for (int file = king_file - 1; file >= 0; file--) {
            polarized_piece_id = squares[file][king_rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int rank = king_rank + 1; rank < 8; rank++) {
            polarized_piece_id = squares[king_file][rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int rank = king_rank - 1; rank >= 0; rank--) {
            polarized_piece_id = squares[king_file][rank] * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }

        // TODO: diagonal checks
        return false;
    }

    void print() const {
        for (int rank = 7; rank >= 0; rank--) {
            for (int file = 0; file < 8; file++) {
                switch(squares.at(file).at(rank)) {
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