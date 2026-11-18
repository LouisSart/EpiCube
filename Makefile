# Définition des variables
CFLAGS = -Wall
STD = -std=c++20
TEST_DIR = test
LIB_DIR = lib
INC = -I$(LIB_DIR)
OPT = -O1 
OBJ_DIR = obj

LIB := $(wildcard $(LIB_DIR)/*.hpp) # Tous les fichiers headers de lib
222SRC = 222/222.cpp # Le fichier source pour le 2x2x2
333SRC = 333/333.cpp # Le fichier source pour le 3x3x3

# obj est une "dépendance d'ordre" uniquement
# sinon sa date de modif change à chaque fois qu'un fichier
# est modifié à l'intérieur, et Make recompile tout ce qui va dedans
permutation: $(LIB) | obj
	$(CXX) $(STD) $(OPT) $(INC) $(TEST_DIR)/permutation_test.cpp -o $(OBJ_DIR)/permutation

$(OBJ_DIR)/222: $(TEST_DIR)/222.cpp $(OBJ_DIR)/222.o | obj
	$(CXX) $(STD) $(OPT) $(INC) -c $(TEST_DIR)/222.cpp -o $(OBJ_DIR)/222_test.o
	$(CXX) $(STD) $(OPT) $(INC) $(OBJ_DIR)/222.o  $(OBJ_DIR)/222_test.o -o $(OBJ_DIR)/222

$(OBJ_DIR)/222.o: $(LIB) $(222SRC) | obj
	$(CXX) $(STD) $(OPT) $(INC) -c $(222SRC) -o $(OBJ_DIR)/222.o

$(OBJ_DIR)/333: $(TEST_DIR)/333.cpp $(OBJ_DIR)/333.o | obj
	$(CXX) $(STD) $(OPT) $(INC) -c $(TEST_DIR)/333.cpp -o $(OBJ_DIR)/333_test.o
	$(CXX) $(STD) $(OPT) $(INC) $(OBJ_DIR)/333.o  $(OBJ_DIR)/333_test.o -o $(OBJ_DIR)/333

$(OBJ_DIR)/333.o: $(LIB) $(333SRC) | obj
	$(CXX) $(STD) $(OPT) $(INC) -c $(333SRC) -o $(OBJ_DIR)/333.o

.PHONY: all clean

# Objects directory
obj:
	mkdir -p $(OBJ_DIR)

# Règle de nettoyage
clean:
	rm -f $(OBJ_DIR)/*.o $(OBJ_DIR)/test 