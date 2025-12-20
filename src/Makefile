CC=g++
CFLAGS=-Wall -Ofast
BUILD=build
COMPONENTS=$(BUILD)/board.o $(BUILD)/eval.o $(BUILD)/tsfen.o $(BUILD)/promotions.o $(BUILD)/movements.o $(BUILD)/search.o $(BUILD)/makemove.o $(BUILD)/movegen.o

all: fish

fish: main.cpp $(COMPONENTS)
	$(CC) $< $(BUILD)/*.o -o $@

$(BUILD)/%.o: %.cpp $(BUILD)
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: build clean
clean:
	-rm edit $(COMPONENTS)