# EpiCube

A Rubik's Cube c++ library for manipulating cubes on the cubie level

## Compile and run

`$ make obj/333`
`$ ./obj/333`

This will run the tests for the 3x3x3 cube

`$ make obj/222`
`$ ./obj/222`

Same for the 2x2x2

## TO DO

- Simplify the search algorithm API by simply declaring Node<Cube, Move>::expand(MoveSet directions); and requiring the user to specialize this function in a place where the different types are defined. This would make the prototype for search algorithms looking like :

```c++
Solutions<Cube, Move> IDAstar(Solutions<Cube, Move> roots,
                           std::function<unsigned(const Cube&)> estimate,
                           std::function<bool(const Cube&)> is_solved,
                           MoveSet moves, // instead of the expansion function,
                           const unsigned max_depth = 20,
                           const unsigned slackness = 0)
```

- Store the conjugated move in Node instead of rotating it back in the get_path member function
- Remove archive whenever safe