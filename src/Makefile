CXX = g++ -Wall -Wextra -Werror -std=c++17

all: clean s21_matrix_oop.a

s21_matrix_oop.a:
	$(CXX) -c s21_matrix_oop.cpp -o s21_matrix_oop.o
	ar rcs s21_matrix_oop.a s21_matrix_oop.o

test:
	 $(CXX)  -o tests tests.cpp s21_matrix_oop.a -lgtest -lgtest_main
	 ./tests

clean:
	-rm -f matrix s21_matrix_oop.o s21_matrix_oop.a tests
	-rm -rf *.dSYM

clang_n:
	clang-format -n -style=Google *.cpp *.h

clang_i:
	clang-format -i -style=Google *.cpp *.h

valgrind:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./tests

leaks:
	leaks -atExit -- ./tests
