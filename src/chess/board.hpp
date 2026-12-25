#pragma once

#include <array>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype>
#include <algorithm>

#include "utils/string.hpp"
#include "chess/Move.hpp"

class Board {
    private:
    std::array<std::array<int, 8>, 8> squares;
    std::array<std::array<bool, 2>, 2> castling_rights; // {{wq, wk}, {bq, bk}}
    std::array<int, 2> enpassant_rights; // Coordinates of capturable square
    int side_to_move;

    int white_king_file = -1;
    int white_king_rank = -1;
    int black_king_file = -1;
    int black_king_rank = -1;

    bool in_bounds(int file, int rank) {
        return (file < 8) && (file >= 0) && (rank < 8) && (rank >= 0);
    }

    bool is_check(std::array<std::array<int, 8>, 8>& in_squares, int king_file, int king_rank, int color) const {
        int polarized_piece_id;;

        // Lateral checks
        for (int file = king_file + 1; file < 8; file++) {
            polarized_piece_id = in_squares.at(file).at(king_rank) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                // Opposing queen or rook on the file
                return true;
            } else if (polarized_piece_id != 0) {
                // Other obstruction
                break;
            }
        }
        for (int file = king_file - 1; file >= 0; file--) {
            polarized_piece_id = in_squares.at(file).at(king_rank) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int rank = king_rank + 1; rank < 8; rank++) {
            polarized_piece_id = in_squares.at(king_file).at(rank) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int rank = king_rank - 1; rank >= 0; rank--) {
            polarized_piece_id = in_squares.at(king_file).at(rank) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -4)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }

        // Diagonal checks
        for (int delta = 1; delta <= std::min(7 - king_file, 7 - king_rank); delta++) {
            polarized_piece_id = in_squares.at(king_file + delta).at(king_rank + delta) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -3)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int delta = 1; delta <= std::min(king_file, 7 - king_rank); delta++) {
            polarized_piece_id = in_squares.at(king_file - delta).at(king_rank + delta) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -3)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int delta = 1; delta <= std::min(7 - king_file, king_rank); delta++) {
            polarized_piece_id = in_squares.at(king_file + delta).at(king_rank - delta) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -3)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }
        for (int delta = 1; delta <= std::min(king_file, king_rank); delta++) {
            polarized_piece_id = in_squares.at(king_file - delta).at(king_rank - delta) * color;
            if ((polarized_piece_id == -5) || (polarized_piece_id == -3)) {
                return true;
            } else if (polarized_piece_id != 0) {
                break;
            }
        }

        // Knight checks
        int target_file;
        int target_rank;
        for (std::array<int, 2> delta : knight_deltas) {
            target_file = king_file + delta[0];
            target_rank = king_rank + delta[1];
            if (in_bounds(target_file, target_rank)) {
                polarized_piece_id = in_squares.at(target_file).at(target_rank) * color;
                if (polarized_piece_id == -2) {
                    return true;
                }
            }
        }

        // Pawn checks
        if ((king_file >= 1) && (in_squares.at(king_file - 1).at(king_rank + color) * color) == -1) {
            return true;
        }
        if ((king_file <= 6) && (in_squares.at(king_file + 1).at(king_rank + color) * color) == -1) {
            return true;
        }
        
        return false;
    }

    void squares_apply_move(Move& move, std::array<std::array<int, 8>, 8>& in_squares, int& in_king_file, int& in_king_rank) const {
        // Modifies the squares after a move, leaves everything else untouched
        int start_square = in_squares[start_file][start_rank];
        int end_square = in_squares[end_file][end_rank];
        in_squares[start_file][start_rank] = 0;

        // Castle
        if ((std::abs(start_square) == 6) && (start_square * end_square == 18)) {
            in_squares[end_file][end_rank] = 0;
            if (end_file == 7) {
                // Kingside
                in_squares[start_file + 2][start_rank] = start_square;
                in_squares[start_file + 1][start_rank] = end_square;
                king_file = start_file + 2;
            } else if (end_file == 0) {
                // Queenside
                in_squares[start_file - 2][start_rank] = start_square;
                in_squares[start_file - 1][start_rank] = end_square;
                king_file = start_file - 2;
            } else {
                throw std::invalid_argument("squares_apply_move: castling while rook not in corner");
            }
        } else if (move.promotion_piece != 0) {
            in_squares[end_file][end_rank] = promotion_piece;
        } else {
            in_squares[end_file][end_rank] = start_square;
            if (std::abs(start_square) == 6) {
                king_file = end_file;
                king_rank = end_rank;
            }
            
            // en passant
            if ((end_file == en_passant_rights[0]) && (end_rank == en_passant_rights[1])) {
                in_squares[end_file][end_rank - side_to_move] = 0;
            }
        }
    }

    void leads_to_check(Move& move, int king_file, int king_rank) const {
        int new_king_file = king_file;
        int new_king_rank = king_rank;
        std::array<std::array<int, 8>, 8> test_squares = squares;
        squares_apply_move(move, test_squares, new_king_file, new_king_rank);
        return is_check(test_squares, new_king_file, new_king_rank, side_to_move)
    }

    public:
    static constexpr std::array<std::array<int, 2>, 8> knight_deltas = {{
        {1, 2}, {2, 1}, {-1, 2}, {2, -1}, {1, -2}, {-2, 1}, {-1, -2}, {-2, -1}
    }};
    static constexpr std::array<std::array<int, 2>, 8> king_deltas = {{
        {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 2}
    }};
    static constexpr std::string_view fileletters = "abcdefgh";
    static constexpr std::array<std::string_view, 7> piece_names = {"Blank", "Pawn", "Knight", "Bishop", "Rook", "Queen", "King"};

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
                            black_king_file = file;
                            black_king_rank = rank;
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
                            white_king_file = file;
                            white_king_rank = rank;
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

    void set_starting_position() {
        // hashes_since_irrev = {};
        side_to_move = 1;
        enpassant_rights.fill(-1);
        castling_rights.fill({true, true});

        squares[0][0] = 4;
        squares[1][0] = 2;
        squares[2][0] = 3;
        squares[3][0] = 5;
        squares[4][0] = 6;
        squares[5][0] = 3;
        squares[6][0] = 2;
        squares[7][0] = 4;
        for (int file = 0; file < 8; file++) {
            squares[file][1] = 1;
            squares[file][6] = -1;
            squares[file][7] = -squares.at(file).at(0);
            for (int rank = 2; rank <= 5; rank++) {
                squares.at(file).at(rank) = 0;
            }
        }
        white_king_file = 4;
        white_king_rank = 0;
        black_king_file = 4;
        black_king_rank = 7;
    }

    bool is_check() const {
        int king_file;
        int king_rank;
        if (side_to_move > 0) {
            king_file = white_king_file;
            king_rank = white_king_rank;
        } else {
            king_file = black_king_file;
            king_rank = black_king_rank;
        }
        return is_check(squares, king_file, king_rank, side_to_move);
    }

    std::vector<Move> get_legal_moves() const {
        std::vector<Move> moves = {};

        int king_file;
        int king_rank;
        std::array<2,int> own_castling_rights;
        if (side_to_move > 0) {
            king_file = white_king_file;
            king_rank = white_king_rank;
            own_castling_rights = castling_rights[0];
        } else {
            king_file = black_king_file;
            king_rank = black_king_rank;
            own_castling_rights = castling_rights[1];
        }

        int piece_id;
        int polarized_piece_id;
        int end_file;
        int end_rank;
        bool empty_castling_lane;
        std::array<std::array<int, 8>, 8> castling_test_squares;
        for (int start_file = 0; start_file < 8; start_file++) {
            for (int start_rank = 0; start_rank < 8; start_rank++) {
                piece_id = squares[start_file][start_rank];
                polarized_piece_id = piece_id * side_to_move;

                if ((polarized_piece_id == 6)) {
                    // King moves
                    for (std::array<2,int> delta : king_deltas) {
                        end_file = start_file + delta[0];
                        end_rank = start_rank + delta[1];
                        if (in_bounds(end_file, end_rank) && (side_to_move * squares[end_file][end_rank] <= 0)) {
                            Move candidate(start_file, start_rank, end_file, end_rank);
                            if (!leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                    }

                    if (own_castling_rights[0]) {
                        // Queenside castle
                        empty_castling_lane = true;
                        for (int test_file = start_file - 1; start_file >= 1, start_file--) {
                            empty_castling_lane = empty_castling_lane && (squares.at(test_file).at(start_rank) == 0);
                        }
                        if (empty_castling_lane) {
                            Move one_step(start_file, start_rank, start_file-1, start_rank);
                            Move candidate(start_file, start_rank, 0, start_rank);
                            if (!leads_to_check(one_step, king_file, king_rank) && !leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                    }
                    if (own_castling_rights[1]) {
                        // Kingside castle
                        empty_castling_lane = true;
                        for (int test_file = start_file + 1; start_file <= 6, start_file++) {
                            empty_castling_lane = empty_castling_lane && (squares.at(test_file).at(start_rank) == 0);
                        }
                        if (empty_castling_lane) {
                            Move one_step(start_file, start_rank, start_file+1, start_rank);
                            Move candidate(start_file, start_rank, 7, start_rank);
                            if (!leads_to_check(one_step, king_file, king_rank) && !leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                    }
                } else if ((polarized_piece_id == 4) || (polarized_piece_id == 5)) {
                    // Lateral moves
                    for (int file = start_file + 1; file < 8; file++) {
                        if (side_to_move * squares[file][start_rank] <= 0) {
                            Move candidate(start_file, start_rank, file, start_rank);
                            if (!leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                        if (squares[file][start_rank] != 0) {
                            break;
                        }
                    }
                    for (int file = start_file - 1; file >= 0; file--) {
                        if (side_to_move * squares[file][start_rank] <= 0) {
                            Move candidate(start_file, start_rank, file, start_rank);
                            if (!leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                        if (squares[file][start_rank] != 0) {
                            break;
                        }
                    }
                    for (int rank = start_rank + 1; rank < 8; rank++) {
                        if (side_to_move * squares[start_file][rank] <= 0) {
                            Move candidate(start_file, start_rank, start_file, rank);
                            if (!leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                        if (squares[start_file][rank] != 0) {
                            break;
                        }
                    }
                    for (int rank = start_rank - 1; rank >= 0; rank--) {
                        if (side_to_move * squares[start_file][rank] <= 0) {
                            Move candidate(start_file, start_rank, start_file, rank);
                            if (!leads_to_check(candidate, king_file, king_rank)) {
                                moves.push_back(candidate);
                            }
                        }
                        if (squares[start_file][rank] != 0) {
                            break;
                        }
                    }
                } else if ((polarized_piece_id == 3) || (polarized_piece_id == 5)) {
                    // Diagonal moves
                } else if ((polarized_piece_id == 2)) {
                    // Knight moves
                } else if ((polarized_piece_id == 1)) {
                    // Pawn moves
                }
            }
        }
        return moves;
    }

    Board apply_move(Move& move, bool trusting=false) const {
        if (!trusting) {
            bool is_legal = false;
            for (Move& m : get_legal_moves()) {
                is_legal = is_legal || move.equal(m);
            }
            if (!is_legal) {
                throw std::invalid_argument("apply_move: move is not legal");
            }
        }

        std::array<std::array<int, 8>, 8> new_squares = squares;
        std::array<std::array<bool, 2>, 2> new_castling_rights = castling_rights;
        std::array<int, 2> new_enpassant_rights = {-1, -1};
        int new_white_king_file = white_king_file;
        int new_white_king_rank = white_king_rank;
        int new_black_king_file = black_king_file;
        int new_black_king_rank = black_king_rank;

        int piece = new_squares[move.start_file][move.start_rank];

        if (side_to_move > 0) {
            squares_apply_move(move, new_squares, new_white_king_file, new_white_king_rank);
            if (piece == 6) {
                new_castling_rights[0][0] = false;
                new_castling_rights[0][1] = false;
            } else if (piece == 4) {
                if (start_file >= 4) {
                    new_castling_rights[0][1] = false;
                } else if (start_file < 4) {
                    new_castling_rights[0][0] = false;
                }
            }
        } else {
            squares_apply_move(move, new_squares, new_black_king_file, new_black_king_rank);
            if (piece == -6) {
                new_castling_rights[1][0] = false;
                new_castling_rights[1][1] = false;
            } else if (piece == -4) {
                if (start_file >= 4) {
                    new_castling_rights[1][1] = false;
                } else if (start_file < 4) {
                    new_castling_rights[1][0] = false;
                }
            }
        }

        if ((std::abs(piece) == 1) && (end_rank == start_rank + 2*side_to_move)) {
            en_passant_rights[0] = end_file;
            en_passant_rights[1] = start_rank + side_to_move;
        }

        return Board(
            new_squares,
            new_castling_rights,
            new_enpassant_rights,
            -1 * side_to_move,
            new_white_king_file,
            new_white_king_rank,
            new_black_king_file,
            new_black_king_rank
        );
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

    void print(Move& move) const {
        int start_square = squares.at(move.start_file).at(move.start_rank);
        int end_square = squares.at(move.end_file).at(move.end_rank);

        // Castling expressed by king capturing own rook
        if ((start_square == 6 && end_square == 4) || (start_square == -6 && end_square == -4)) {
            if (move.end_file == 0) {
                std::cout << "Queenside castle" << std::endl;
            } else if (move.end_file == 7) {
                std::cout << "Kingside castle" << std::endl;
            } else {
                std::cout << "Invalid castle" << std::endl;
            }
        } else {
            std::cout << piece_names.at(std::abs(start_square));
            std::cout << " from " << fileletters.at(move.start_file) << move.start_rank + 1 << " to " << fileletters.at(move.end_file) << move.end_rank + 1;
            if (move.promotion_piece != 0) {
                std::cout << " promote to " << piece_names.at(std::abs(move.promotion_piece));
            }
        }
    }
};