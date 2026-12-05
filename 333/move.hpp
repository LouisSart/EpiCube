#pragma once
#include <array>          // arrays of move strings
#include <unordered_map>  // map move to str
#include <vector>         // vectors of moves
#include <cassert>
#include "../lib/move.hpp"

namespace Cube333 {

enum Move { U, U2, U3, D, D2, D3, R, R2, R3, L, L2, L3, F, F2, F3, B, B2, B3, NONE };
std::ostream &operator<<(std::ostream &, const Move &);

namespace HTM {

constexpr unsigned N_MOVES = 18;
Move str_to_move(const std::string&);

const std::vector<Move> moves{U, U2, U3, D, D2, D3, R, R2, R3, L, L2, L3, F, F2, F3, B, B2, B3};

static constexpr Move inverse[N_MOVES]{
    [U] = U3, [U2] = U2, [U3] = U, [D] = D3, [D2] = D2, [D3] = D,
    [R] = R3, [R2] = R2, [R3] = R, [L] = L3, [L2] = L2, [L3] = L,
    [F] = F3, [F2] = F2, [F3] = F, [B] = B3, [B2] = B2, [B3] = B};
};

Sequence<Move> make_sequence(const std::string, const std::string = "");
};

template<>
void Sequence<Cube333::Move>::show(const bool, const bool) const;