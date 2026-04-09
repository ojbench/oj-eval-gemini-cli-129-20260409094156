all: code

code: code.cpp
	g++ -O2 -std=c++17 code.cpp -o code

clean:
	rm -f code
