#pragma once
#include <iostream>
#include <functional> // std::function
#include <memory>  // shared_ptr
#include <vector>  // expand() return type

#include "move.hpp"
#include "utils.hpp"

template <typename Cube, typename Move>
struct Node : public std::enable_shared_from_this<Node<Cube, Move>> {
    using sptr = std::shared_ptr<Node<Cube, Move>>;
    using csptr = std::shared_ptr<Node<Cube, Move> const>;

    Cube state;             // The cube state this node corresponds to
    sptr parent;            // The shared_ptr to the parent
    unsigned depth;         // The number of moves made to get this state
    bool inverse;           // True if node belongs to inverse tree
    Move last_move;         // The moves which yielded this state
    unsigned sym;           // Symmetry conjugation index 

    Node() : state{Cube()}, parent{nullptr}, depth{0}, inverse{false}, sym{0} {}
    Node(const Cube &c, const unsigned &d = 0, sptr p = nullptr,
         bool inv = false, const Move &move = 0, const unsigned s = 0)
        : state{c}, depth{d}, parent{p}, inverse{inv}, last_move{move}, sym{s} {}

   public:
    bool is_root() const { return parent == nullptr; }

    std::vector<sptr> expand(const auto &directions) {
        // Generates the children of the current node
        std::vector<sptr> children;
        Cube next;
        for (auto &&move : directions) {
            next = state;
            next.apply(move);
            children.emplace_back(new Node(
                next, depth + 1, this->shared_from_this(), inverse, move));
        }
        return children;
    };

    Sequence<Move> get_path(
        const std::function<Move(const Node<Cube, Move>::csptr&)> rotate = [](const Node<Cube, Move>::csptr& node){return node->last_move;}) const {

        // rotate function should return the equivalent node->last_move
        // after rotation by node->symmetry. Defaults to returning the raw
        // node-last_move (no rotation case)

        Sequence<Move> path;
        path.inv_flag = inverse;
        csptr p = this->shared_from_this();
        while (p->parent != nullptr) {
            path.prepend(rotate(p));
            p = p->parent;
        }
        return path;
    }

    csptr get_root() const {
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