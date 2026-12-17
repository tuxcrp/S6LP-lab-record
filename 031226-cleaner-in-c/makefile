.PHONY: build run clean

build: clean
	mkdir ./out -p
	gcc -o ./out/main -I./src/ ./src/main.c ./src/cleaner.c

run: build
	./out/main ./src/cleaner.c

clean:
	rm -f ./out/main
