#!/bin/sh
# Plays the built game with piped input and checks wins, losses, bad input and records.
set -eu
GAME=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"

# bad input doesn't use up a try; a win asks for a name and saves it
out=$(printf 'abc\n123\n1234\n5684\nvatsal jagani\ny\n\n' | "$GAME" --skip-intro --secret 5684)
echo "$out" | grep -q "Type a number from 1000 to 9999" || { echo "FAIL: letters not refused"; exit 1; }
echo "$out" | grep -q "123 isn't 4 digits" || { echo "FAIL: 3 digits not refused"; exit 1; }
echo "$out" | grep -q "1234   1F 0H" || { echo "FAIL: clue for 1234 missing"; exit 1; }
echo "$out" | grep -q "YOU WIN" || { echo "FAIL: win not shown"; exit 1; }
echo "$out" | grep -q "YOUR SCORE is : 19" || { echo "FAIL: score should be 19"; exit 1; }
grep -q "Player Name :Vatsal Jagani" record4digit.txt || { echo "FAIL: record not saved"; exit 1; }
echo "$out" | grep -q "PAST RECORDS" || { echo "FAIL: past records not shown"; exit 1; }
echo "PASS: bad input refused, win scored 19, record saved and shown"

# 20 wrong guesses lose and show the number
out=$(i=0; while [ $i -lt 20 ]; do echo 1111; i=$((i+1)); done | "$GAME" --skip-intro --secret 5684)
echo "$out" | grep -q "SORRY, YOU DIDN'T FIND IT" || { echo "FAIL: loss not shown"; exit 1; }
echo "$out" | grep -q "The no. was : 5684" || { echo "FAIL: number not shown after loss"; exit 1; }
echo "PASS: lost after 20 tries"

# q quits, and closed input quits instead of looping forever
printf 'q\n' | "$GAME" --skip-intro | grep -q "THANKS TO PLAY" || { echo "FAIL: q didn't quit"; exit 1; }
printf '' | "$GAME" --skip-intro >/dev/null
echo "PASS: q and closed input quit"

# the full intro runs to the game with Enter presses
printf '\n\n\nq\n' | "$GAME" --seed 3 | grep -q "HOW TO PLAY" || { echo "FAIL: intro"; exit 1; }
echo "PASS: intro plays through"

"$GAME" --bad-flag >/dev/null && { echo "FAIL: bad flag accepted"; exit 1; }
"$GAME" --secret 99 >/dev/null && { echo "FAIL: bad secret accepted"; exit 1; }
echo "PASS: bad options rejected"
