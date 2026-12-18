CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -Isrc
BUILD := build
CORE := src/fire_system.c
.PHONY: all test clean
all: $(BUILD)/fire_sim
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/fire_sim: $(CORE) src/main.c src/fire_system.h | $(BUILD)
	$(CC) $(CFLAGS) $(CORE) src/main.c -o $@
$(BUILD)/test_fire_system: $(CORE) tests/test_fire_system.c src/fire_system.h | $(BUILD)
	$(CC) $(CFLAGS) $(CORE) tests/test_fire_system.c -o $@
test: $(BUILD)/test_fire_system
	./$(BUILD)/test_fire_system
clean:
	rm -rf $(BUILD)
