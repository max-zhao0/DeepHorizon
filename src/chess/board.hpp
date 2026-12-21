#pragma once

#include <array>

struct Board {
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

        for (int file; file < 8; file++) {
            for (int rank; rank < 8; rank++) {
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

    Board() {};
};