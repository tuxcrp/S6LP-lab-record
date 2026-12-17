.PHONY: all build clean mkdirs b1 b2 b3 run1 run2 run3

all: build

build: b1 b2 b3

mkdirs:
	mkdir -p ./out ./build

b1: mkdirs
	lex -o ./build/lex-q1.yy.c src/q1.l
	gcc -o ./out/q1 ./build/lex-q1.yy.c

b2: mkdirs
	lex -o ./build/lex-q2.yy.c src/q2.l
	gcc -o ./out/q2 ./build/lex-q2.yy.c

b3: mkdirs
	lex -o ./build/lex-q3.yy.c src/q3.l
	gcc -o ./out/q3 ./build/lex-q3.yy.c

run1: b1
	./out/q1

run2: b2
	./out/q2

run3: b3
	./out/q3

clean:
	rm -rf ./out ./build
