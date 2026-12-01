CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -I firmware/App -I firmware/Core/Inc

.PHONY: test sim

test: build/test_fire_alarm
	./build/test_fire_alarm

sim: build/sim
	./build/sim

build/test_fire_alarm: tests/test_fire_alarm.c firmware/App/fire_alarm.c firmware/App/fire_alarm.h
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_fire_alarm.c firmware/App/fire_alarm.c -o $@

build/sim: sim/sim_main.c firmware/Core/Src/app.c firmware/App/fire_alarm.c
	mkdir -p build
	$(CC) $(CFLAGS) sim/sim_main.c firmware/Core/Src/app.c firmware/App/fire_alarm.c -o $@
