# 4-Digit Finder

A logic game in C for the terminal. The computer picks a secret number from 1000 to 9999, and you find it in 20 tries.

[![Build and test](https://github.com/VatsalJagani/Game-4-Digit-Finder/actions/workflows/build.yml/badge.svg)](https://github.com/VatsalJagani/Game-4-Digit-Finder/actions/workflows/build.yml)

```
   4-DIGIT FINDER                                          TRIES LEFT : 17

   Secret number :  ▒ ▒ ▒ ▒

    #  GUESS   CLUE          #  GUESS   CLUE
    1   1234   1F 0H         11   ----   -- --
    2   5678   2F 1H         12   ----   -- --
    3   1054   1F 1H         13   ----   -- --
   ...

   F = right digit, right place     H = right digit, wrong place
   Your guess (1000-9999, q to quit) :
```

## How to play

- Type a 4-digit guess and press Enter.
- **F (full):** a digit that is in the right place.
- **H (half):** a digit that is in the number, but in another place.
- **4F** means you found it. Your score is the tries you had left.
- Type **q** to quit.

If the secret is 5684, then 1234 gives **1F 0H** and 1054 gives **1F 1H**.

## Run it

It runs in any terminal on Windows, Linux and macOS.

```sh
make            # or: gcc -std=c99 -O2 -o 4DigitFinder 4DigitFinder.c
./4DigitFinder  # add --skip-intro to go straight to the game
```

On Windows, download `4DigitFinder.exe` from the latest [build](https://github.com/VatsalJagani/Game-4-Digit-Finder/actions/workflows/build.yml) run, or build it with MinGW.

Winners' names and scores are saved to `record4digit.txt` in the folder you play from.

## Tests

```sh
make test
```

This runs unit tests for the clue counting (repeated digits included), input checks and saved records, then plays whole games through the real program. GitHub Actions runs them with GCC and Clang, with address and undefined-behaviour sanitizers, on Linux and macOS, and builds the Windows `.exe`.

## Direct from the developer

Special thanks to Haresh Karena and Sanjay Gajjar for giving this idea. It is interesting to apply new ideas in coding.

For any query, contact vatsaljagani85@gmail.com.
