all: inventory_app

inventory_app: inventory.o main.o
	g++ inventory.o main.o -o inventory_app

inventory.o: src/inventory.c
	gcc -c src/inventory.c -Iinclude -o inventory.o

main.o: src/main.cpp src/InventoryManager.cpp
	g++ -c src/main.cpp -Iinclude -o main.o

clean:
	rm -f *.o inventory_app inventory.dat
