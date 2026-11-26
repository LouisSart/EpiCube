#pragma once
#include <vector>
#include <string>
#include <iostream>


template<typename Move>
struct Sequence : std::vector<Move> {
    bool inv_flag = 0;
    std::string comment = "";

    Sequence() {};

    template<typename... Args> requires (std::same_as<Args, Move> && ...) // Only use this with parameter packs of type 'Move'
    Sequence(Args... args) : std::vector<Move>{{ args... }} {} // Constructeur par brace-enclosed
    
    void show(const bool show_length=true, const bool line_break=true) const;
    void prepend(const Move &m){
        this->insert(this->begin(), m);
    }
    void prepend(const unsigned &m){
        this->insert(this->begin(), static_cast<Move>(m));
    }
};

template<typename Move>
struct Skeleton : std::vector<Sequence<Move>> {
    void prepend(const Sequence<Move> &seq){
        this->insert(this->begin(), seq);
    }
    void show() const;
};