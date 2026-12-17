.PHONY: build clean run

build: clean
	mkdir ./out -p
	gcc -o ./out/main -I./src/ ./src/main.c ./src/util.c ./src/scan.c

run: build
	./out/main

clean:
	rm -f ./out/main
