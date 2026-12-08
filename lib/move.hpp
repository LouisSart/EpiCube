#pragma once
#include <vector>
#include <string>
#include <iostream>


template<typename Move>
struct Sequence : std::vector<Move> {
    bool inv_flag = 0; // CHECKME this should be removed at some point
    std::vector<bool> inverse_flags;
    std::string comment = "";

    Sequence() {};

    template<typename... Args> requires (std::same_as<Args, Move> && ...) // Only use this with parameter packs of type 'Move'
    Sequence(Args... args) : std::vector<Move>{{ args... }} {
        inverse_flags.resize(sizeof...(args));
        std::fill(inverse_flags.begin(), inverse_flags.end(), 0);
    } // Constructeur par brace-enclosed
    
    std::string to_string(const bool show_length=true) const;
    void show(const bool show_length=true, const bool line_break=true) const {
        std::cout << to_string(show_length);
        if (line_break) std::cout << std::endl;
    };
    void prepend(const Move &m, const bool inverse = false){
        this->insert(this->begin(), m);
        inverse_flags.insert(inverse_flags.begin(), inverse);
    }
    void prepend(const unsigned &m, const bool inverse = false){
        this->prepend(static_cast<Move>(m), inverse);
    }
    void append(const Move &m, const bool inverse = false){
        this->push_back(m);
        inverse_flags.push_back(inverse);
    }
    void append(const unsigned &m, const bool inverse = false){
        this->append(static_cast<Move>(m), inverse);
    }
};

template<typename Move>
struct Skeleton : std::vector<Sequence<Move>> {
    void prepend(const Sequence<Move> &seq){
        this->insert(this->begin(), seq);
    }
    void show() const;
};