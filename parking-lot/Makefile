.DEFAULT_GOAL := all

# Compiler name
CPP = g++
CFLAGS = -Wall -g

################
# targets

ParkingSpot.o: ./parking-spot/ParkingSpot.cpp ./parking-spot/Level.cpp
				$(CPP) $(CFLAGS) -c ./parking-spot/ParkingSpot.cpp ./parking-spot/Level.cpp

ParkingLot.o: ParkingSpot.o ./parking-lot/ParkingLot.cpp 
				$(CPP) $(CFLAGS) -c ./parking-lot/ParkingLot.cpp

ParkingLotDemo: ParkingSpot.o ParkingLot.o
				$(CPP) $(CFLAGS) -c ./ParkingLotDemo.cpp
				$(CPP) $(CFLAGS) *.o -o ParkingLotDemo

# clean
clean: 
	rm -f *.o
	rm -f *.out
	rm -f *.a


all: clean ParkingLotDemo
			  
