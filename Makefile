EXECUTABLE := snake

CFLAGS := -Wall -Wextra -Wpedantic -std=c11 -Isdl3/include


SOURCES := $(wildcard *.c)


.PHONY: build format lint check clean


build:
	gcc  $(SOURCES) -o $(EXECUTABLE) \
    -Isdl3/include \
    sdl3/lib/libSDL3.a \
    $(shell PKG_CONFIG_PATH=vendor/sdl3/lib/pkgconfig pkg-config --static --libs sdl3 2>/dev/null || echo "-lm -ldl -lpthread -lrt")

format:
	clang-format -i $(SOURCES)

lint:
	clang-tidy $(SOURCES) -header-filter=.* -- $(CFLAGS)

check: format lint

clean:
	rm -f $(EXECUTABLE)

run:
	./$(EXECUTABLE)