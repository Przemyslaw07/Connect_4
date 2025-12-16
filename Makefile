all: app.exe

board.o: board.cpp
	g++ -c board.cpp -o board.o

player.o: player.cpp
	g++ -c player.cpp -o player.o

main.o: main.cpp
	g++ -c main.cpp -o main.o

app.o: app.cpp
	g++ -c app.cpp -o app.o

app.exe: board.o player.o app.o main.o
	g++ board.o player.o app.o main.o -o app.exe

run: app.exe
	./app.exe

clean:
	del board.o, player.o, app.o, main.o, app.exe