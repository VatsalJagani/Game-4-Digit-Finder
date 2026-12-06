CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -pedantic

4DigitFinder: 4DigitFinder.c
	$(CC) $(CFLAGS) -o $@ 4DigitFinder.c

test: tests/test_4digit 4DigitFinder
	./tests/test_4digit
	./tests/play_test.sh ./4DigitFinder

tests/test_4digit: tests/test_4digit.c 4DigitFinder.c
	$(CC) $(CFLAGS) -o $@ tests/test_4digit.c

clean:
	rm -f 4DigitFinder 4DigitFinder.exe tests/test_4digit

.PHONY: test clean
