#pragma once
#include "../lib/utils.hpp"
#include "../lib/permutation.hpp"
#include "../lib/node.hpp"
#include "../lib/search.hpp"
#include "cubie.hpp"
#include "move.hpp"

namespace cube333{
struct CubieCube {
    Permutation<NC> cp;
    Orientation<NC, 3> co;
    Permutation<NE> ep;
    Orientation<NE, 2> eo;

    CubieCube();
    CubieCube(
        const Permutation<NC> &, const Orientation<NC, 3> &,
        const Permutation<NE> &, const Orientation<NE, 2> &);
    explicit CubieCube(const Sequence<Move> &);
    CubieCube(const std::string &);
    
    void corner_apply(const Move&);
    void edge_apply(const Move&);
    void apply(const Move&);
    void apply(const Sequence<Move> &);
    void apply(const std::string scramble);
    void show() const;
    CubieCube get_conjugate(const CubieCube&) const;
    CubieCube get_conjugate(const unsigned&) const;
    CubieCube get_inverse() const;
    bool is_solvable() const;
    bool is_solved() const;
    static CubieCube random_state();
};

using CCNode = Node<CubieCube, Move>::sptr;

bool operator==(const CubieCube &, const CubieCube &);
CubieCube operator*(const CubieCube &, const CubieCube &);
CubieCube operator^(const CubieCube &, const CubieCube &);
CCNode make_root(const CubieCube &cube,
                const bool &inverse = false,
                const unsigned &sym = 0);
Skeleton<Move> make_skeleton(const Node<CubieCube, Move>::sptr);
}; // namespace cube333

template<>
std::vector<cube333::CCNode> Node<cube333::CubieCube, cube333::Move>::expand(const std::vector<cube333::Move>& moves) const;
