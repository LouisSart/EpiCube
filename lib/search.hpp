#pragma once
#include <algorithm>
#include <cassert>
#include <deque>  // BFS
#include <functional>
#include <set>

#include "node.hpp"

template <typename Cube, typename Move>
struct Solutions : public std::vector<typename Node<Cube, Move>::sptr> {
    unsigned best_hope;

    Solutions() {};
    template<typename... Args> requires (std::same_as<Args, typename Node<Cube, Move>::sptr> && ...)
    Solutions(Args... args) : std::vector<typename Node<Cube, Move>::sptr>{{ args... }} {} // Constructeur par brace-enclosed

    void sort_by_depth() {
        std::sort(this->begin(), this->end(),
                  [](const Node<Cube, Move>::sptr node1, const Node<Cube, Move>::sptr node2) {
                      return (node1->depth < node2->depth);
                  });
    }

    void show() const {
        for (auto node : (*this)) {
            node->get_path().show();
        }
    }
};

template <bool verbose = false, typename Cube, typename Move>
Solutions<Cube, Move> depth_first_search(Solutions<Cube, Move> queue,
                                      std::function<unsigned(const Cube&)> estimate,
                                      std::function<bool(const Cube&)> is_solved,
                                      std::function<Solutions<Cube, Move>(typename Node<Cube, Move>::sptr)> expand,
                                      const unsigned max_depth = 4) {
    // Main implementation starting from any number of root states
    Solutions<Cube, Move> solutions;
    solutions.best_hope = 100;
    unsigned node_counter = 0, hope;

    while (queue.size() > 0) {
        auto node = queue.back();
        ++node_counter;
        if (is_solved(node->state)) {
            solutions.push_back(node);
            queue.pop_back();
        } else {
            queue.pop_back();
            hope = node->depth + estimate(node->state);
            if (hope <= max_depth) {
                auto children = expand(node);
                for (auto &&child : children) {
                    queue.push_back(child);
                }
            } else {
                solutions.best_hope = std::min(solutions.best_hope, hope);
            }
        }
    }
    if constexpr (verbose) {
        std::cout << "Nodes generated: " << node_counter << std::endl;
    }
    return solutions;
}

template <bool verbose = false, typename Cube, typename Move>
Solutions<Cube, Move> depth_first_search(const typename Node<Cube, Move>::sptr root,
                                      std::function<unsigned(const Cube&)> estimate,
                                      std::function<bool(const Cube&)> is_solved,
                                      std::function<Solutions<Cube, Move>(typename Node<Cube, Move>::sptr)> expand,
                                      const unsigned max_depth = 4) {
    // Overload for solving a single starting position
    Solutions<Cube, Move> queue({root});
    return depth_first_search<verbose>(queue, estimate, is_solved,
                                       expand, max_depth);
}

template <bool verbose = false, typename Cube, typename Move>
Solutions<Cube, Move> IDAstar(Solutions<Cube, Move> roots,
                           std::function<unsigned(const Cube&)> estimate, std::function<bool(const Cube&)> is_solved,
                           std::function<Solutions<Cube, Move>(typename Node<Cube, Move>::sptr)> expand,
                           const unsigned max_depth = 20,
                           const unsigned slackness = 0) {
    // Main implementation, starting from any number of root nodes
    unsigned search_depth = 100;
    for (auto root : roots) {
        search_depth =
            std::min(estimate(root->state) + root->depth, search_depth);
    }

    Solutions<Cube, Move> solutions;
    while (solutions.size() == 0 && search_depth <= max_depth) {
        if constexpr (verbose) {
            std::cout << "Searching at depth " << search_depth << std::endl;
        }
        solutions = depth_first_search<verbose>(
            roots, estimate, is_solved, expand, search_depth);
        search_depth = solutions.best_hope;
    }
    if constexpr (verbose) {
        if (solutions.size() > 0) std::cout << "Solutions found" << std::endl;
    }
    if (slackness > 0) {
        // Find suboptimal with up to `slackness` extra moves
        // This implies that optimal solutions have been found
        // hence the job for those solutions is done twice.
        // I don' think this can be avoided since we need to
        // know optimal to introduce slackness
        search_depth = (max_depth < search_depth + slackness - 1)
                           ? max_depth
                           : search_depth + slackness - 1;
        if (verbose)
            std::cout << "Searching at depth " << search_depth << std::endl;
        solutions = depth_first_search<verbose>(
            roots, estimate, is_solved, expand, search_depth);
    }
    if constexpr (verbose) {
        if (solutions.size() == 0) {
            std::cout << "IDA*: No solution found" << std::endl;
        }
    }
    return solutions;
}

template <bool verbose = false, typename Cube, typename Move>
Solutions<Cube, Move> IDAstar(const typename Node<Cube, Move>::sptr root,
                           std::function<unsigned(const Cube&)> estimate, std::function<bool(const Cube&)> is_solved,
                           std::function<Solutions<Cube, Move>(typename Node<Cube, Move>::sptr)> expand,
                           const unsigned max_depth = 20,
                           const unsigned slackness = 0) {
    // Overload for solving a single starting position
    Solutions<Cube, Move> queue{root};
    return IDAstar<verbose>(queue, estimate, is_solved, expand,
                            max_depth, slackness);
}

template<typename Cube, typename Move, typename... Solvers>
struct MultiStep {
    std::tuple<Solvers...> solvers;

    MultiStep(Solvers... s) : solvers{s...}{}

    template<bool verbose=false>
    auto solve(const Solutions<Cube, Move> &initial) const {
        if (verbose) {
            print("Step, root nodes, solutions length, time taken (µs)");
        }
        return run<0, verbose>(initial);
    }

    void show(const Solutions<Cube, Move> solutions) const {
        // Show solutions as skeleton
        for (unsigned k = 0; k < solutions.size(); ++k) {
            Skeleton<Move> skel;
            build_skeleton_from<0>(skel, solutions[k]);
            skel.show();
            if (k + 1 != solutions.size()) print("");
        }
    }

    template<unsigned I>
    Sequence<Move> get_step(const Node<Cube, Move>::csptr node) const {
        return node->get_path([](Node<Cube, Move>::csptr node){return node->step == I;}, std::get<I>(solvers).label);
    }

private:
    template<unsigned I>
    Skeleton<Move> build_skeleton_from(Skeleton<Move> &ret, const Node<Cube, Move>::csptr sol) const {
        if constexpr (I == sizeof...(Solvers)) {
            return ret;
        } else {
            ret.push_back(get_step<I>(sol));
            return build_skeleton_from<I + 1>(ret, sol);
        }
    }

    template<unsigned I, bool verbose>
    Solutions<Cube, Move> run(const Solutions<Cube, Move> &previous) const {
        if constexpr (I == sizeof...(Solvers)) {
            return previous;
        } else {
            auto start = high_resolution_clock::now();

            const auto& solver = std::get<I>(solvers);
            auto solutions = solver.solve(previous);

            auto stop = high_resolution_clock::now();

            auto duration = duration_cast<microseconds>( stop - start);
            if (verbose) {
                std::cout << std::fixed << I;
                std::cout << std::fixed << std::setw(15) << std::setfill(' ') << previous.size();
                std::cout << std::fixed << std::setw(17) << std::setfill(' ') << solutions.back()->depth;
                std::cout << std::fixed << std::setw(17) << std::setfill(' ') << duration.count();
                std::cout << std::endl;
            }
            return run<I + 1, verbose>(solutions);
        }
    }
};

template<typename Cube, typename Move, std::size_t N, bool verbose = false>
void generate_left_coset_table(std::function<unsigned(const Cube&)> index, std::function<void(const unsigned&, Cube&)> from_index, const std::vector<Sequence<Move>> generators, const auto &moves, std::array<unsigned, N> &table) {
    // Coset index table builder
    if constexpr (verbose) print("Generating coset table of size", N);
    Cube cube;
    // std::deque queue{make_root(Cube())};
    unsigned coset_index = 0;
    table.fill(N);
    unsigned counter = 0;

    for (unsigned k = 0; k < N; ++k) {
        if (table[k] == N){
            from_index(k, cube);
            for (auto g : generators) {
                Cube equivalent = cube;
                equivalent.apply(g);
                table[index(equivalent)] = coset_index;
            }
            ++coset_index;
        }
    }
    if constexpr (verbose) print(coset_index, "equivalence classes");
}

template<typename Cube, typename Move>
void BFS_traversal(std::function<void(const typename Node<Cube, Move>::sptr)> process, std::function<bool(const typename Node<Cube, Move>::sptr)> is_visited, const auto &moves) {
    // BFS graph traversal for object type 'Cube' and connections generated by 'moves'
    // the process 'function' will be applied if the 'is_visited' fonction returns false
    std::deque queue{make_root(Cube())};

    while(queue.size()) {
        auto node = queue.back();
        if (!is_visited(node)){
            process(node);
            for (auto child : node->expand(moves)) {
                queue.push_front(child);
            }
        }
        assert(queue.size() < 1000000);
        queue.pop_back();
    }
}

template<typename Cube, typename Move>
std::vector<Sequence<Move>> make_generators(unsigned (*index)(const Cube&), const auto &moves) {
    // Build the list of all generators for a move subgroup (HTR for 3x3, RLBD for FTO...)
    auto root = make_root(Cube());
    std::deque queue{root};
    std::set<unsigned> visited;
    std::vector<Sequence<Move>> generators;

    BFS_traversal<Cube>([&index, &visited, &generators](const Node<Cube, Move>::sptr node){
                    visited.insert(index(node->state));
                    generators.push_back(node->template get_path<Move>());
                },
                [&index, &visited](const Node<Cube, Move>::sptr node){
                    return visited.contains(index(node->state));
                },
                moves);
    return generators;
}