CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -Isrc
BUILD := build
CORE := src/fire_system.c src/sensor_model.c

.PHONY: all test clean
all: $(BUILD)/fire_sim $(BUILD)/hw5_fsm

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/fire_sim: $(CORE) main.c src/main.c src/fire_system.h src/sensor_model.h | $(BUILD)
	$(CC) $(CFLAGS) $(CORE) main.c -o $@

$(BUILD)/test_fire_system: $(CORE) tests/test_fire_system.c src/fire_system.h src/sensor_model.h | $(BUILD)
	$(CC) $(CFLAGS) $(CORE) tests/test_fire_system.c -o $@

$(BUILD)/hw5_fsm: hw-5-main.c | $(BUILD)
	$(CC) $(CFLAGS) hw-5-main.c -o $@

test: $(BUILD)/test_fire_system $(BUILD)/hw5_fsm
	./$(BUILD)/test_fire_system
	./$(BUILD)/hw5_fsm

run: $(BUILD)/fire_sim
	./$(BUILD)/fire_sim

clean:
	rm -rf $(BUILD)
