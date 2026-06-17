all:
	g++ main.cpp -o main -lportaudio

run: all
	./main

clean:
	rm -f main