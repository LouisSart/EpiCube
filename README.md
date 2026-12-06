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

- Store the conjugated move in Node instead of rotating it back in the get_path member function
- Remove archive whenever safe
- Improve input :
    - understand niss
    - do not need moves to be splitted by blanks