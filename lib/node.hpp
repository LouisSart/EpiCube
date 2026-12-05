#pragma once
#include <iostream>
#include <functional> // std::function
#include <memory>  // shared_ptr
#include <vector>  // expand() return type

#include "move.hpp"
#include "utils.hpp"

template <typename Cube, typename Move>
struct Node : public std::enable_shared_from_this<Node<Cube, Move>> {
    using sptr = std::shared_ptr<Node<Cube, Move> const>;

    Cube state;             // The cube state this node corresponds to
    sptr parent;            // The shared_ptr to the parent
    unsigned depth;         // The number of moves made to get this state
    bool inverse;           // True if node belongs to inverse tree
    Move last_move;         // The moves which yielded this state
    unsigned sym;           // Symmetry conjugation index
    unsigned step;          // Step number. Used in multistep solves

    Node() : state{Cube()}, parent{nullptr}, depth{0}, inverse{false}, sym{0}, step{0} {}
    Node(const Cube &c, const unsigned &d = 0, sptr p = nullptr,
         bool inv = false, const Move &move = 0, const unsigned s = 0, const unsigned st = 0)
        : state{c}, depth{d}, parent{p}, inverse{inv}, last_move{move}, sym{s}, step{st} {}

   public:
    bool is_root() const { return (parent == nullptr || depth == 0); }

    Sequence<Move> get_path(std::function<bool(sptr)> filter = [](sptr){return true;}, const std::string comment = "") const; // to be defined elsewhere
    std::vector<sptr> expand(const std::vector<Move>& moves) const; // define elsewhere

    sptr get_root() const {
        auto p = this->shared_from_this();
        while (p->parent != nullptr) {
            p = p->parent;
        }
        return p;
    }

    void show() const {
        std::cout << "Node object: " << std::endl;
        std::cout << " Depth: " << depth << std::endl;
        std::cout << " Cube type: " << typeid(state).name() << std::endl;
    }
};