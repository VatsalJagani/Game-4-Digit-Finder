/* Unit tests for the game logic in 4DigitFinder.c.  Run: make test */
#define FINDER_NO_MAIN
#include "../4DigitFinder.c"

static int failures = 0;

/* keep helpers that only main() uses referenced, so -Wall stays quiet */
void (*keep_starting)(void) = starting;
void (*keep_record)(void) = record;

#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } else { printf("PASS: %s\n", msg); } } while (0)

static int fh_is(int secret, int guess, int want_f, int want_h)
{
    int f = -1, h = -1;
    return count_fh(secret, guess, &f, &h) == 0 && f == want_f && h == want_h;
}

static int parses_to(const char *line, long want)
{
    long v = -1;
    return parse_guess(line, &v) == 1 && v == want;
}

static int rejects(const char *line)
{
    long v = -1;
    return parse_guess(line, &v) == 0;
}

static int title_is(const char *in, const char *want)
{
    char out[NAME_LEN];
    title_case(in, out, sizeof out);
    return strcmp(out, want) == 0;
}

int main(void)
{
    /* the two examples from the README */
    CHECK(fh_is(5684, 1234, 1, 0), "5684 vs 1234 -> 1F 0H");
    CHECK(fh_is(5684, 1054, 1, 1), "5684 vs 1054 -> 1F 1H");
    CHECK(fh_is(5684, 5684, 4, 0), "same number -> 4F");
    CHECK(fh_is(5684, 4865, 0, 4), "all digits, all moved -> 0F 4H");
    CHECK(fh_is(1234, 5678, 0, 0), "nothing shared -> 0F 0H");
    /* repeated digits count once each */
    CHECK(fh_is(1122, 2211, 0, 4), "1122 vs 2211 -> 0F 4H");
    CHECK(fh_is(1123, 1111, 2, 0), "1123 vs 1111 -> 2F 0H (extra 1s don't count)");
    CHECK(fh_is(1000, 1001, 3, 0), "1000 vs 1001 -> 3F 0H");
    CHECK(fh_is(1000, 9001, 2, 1), "1000 vs 9001 -> 2F 1H");
    CHECK(fh_is(5555, 1555, 3, 0), "5555 vs 1555 -> 3F 0H");
    {
        int f, h;
        CHECK(count_fh(5684, 999, &f, &h) == -1, "3-digit guess is refused");
        CHECK(count_fh(5684, 10000, &f, &h) == -1, "5-digit guess is refused");
    }

    CHECK(parses_to("1234", 1234), "parses 1234");
    CHECK(parses_to("  4321 \r", 4321), "parses with spaces and a Windows line end");
    CHECK(parses_to("828725", 828725), "parses the 6-digit cheat code");
    CHECK(parses_to("0123", 123), "0123 parses to 123 (then refused as not 4 digits)");
    CHECK(rejects(""), "empty line refused");
    CHECK(rejects("12a4"), "letters refused");
    CHECK(rejects("-123"), "minus sign refused");
    CHECK(rejects("12 34"), "space inside refused");
    CHECK(rejects("12345678901234567890"), "very long number refused, no overflow");

    /* a whole game: lose after exactly 20 wrong guesses */
    {
        int i, r = TURN_AGAIN;
        Starting_Random(1, 5684);
        for (i = 0; i < TRY && r == TURN_AGAIN; i++)
            r = play_turn(1234);
        CHECK(r == TURN_LOST && i == TRY && score == 0, "lost after exactly 20 wrong tries");
        CHECK(tries == TRY && fulls[TRY - 1] == 1, "all 20 tries kept for the table");
        CHECK(play_turn(5684) == TURN_AGAIN && tries == TRY, "no 21st try");
    }
    /* win on the 3rd guess keeps 18 tries as the score, like before */
    {
        Starting_Random(1, 5684);
        CHECK(play_turn(1234) == TURN_AGAIN, "wrong guess plays on");
        CHECK(play_turn(1054) == TURN_AGAIN, "second wrong guess plays on");
        CHECK(play_turn(5684) == TURN_WIN && score == 18, "win on try 3, score 18");
        CHECK(guesses[2] == 5684 && fulls[2] == 4 && halves[2] == 0, "winning guess shows 4F 0H");
    }
    /* random secrets stay in range */
    {
        unsigned int seed;
        int ok = 1;
        for (seed = 0; seed < 2000; seed++) {
            Starting_Random(seed, 0);
            if (original < 1000 || original > 9999)
                ok = 0;
        }
        CHECK(ok, "2000 random secrets are all 1000-9999");
    }

    CHECK(title_is("vatsal jagani", "Vatsal Jagani"), "title case");
    CHECK(title_is("  ana  ", "Ana"), "trims spaces");
    CHECK(title_is("a\tb\033[2Jc", "Ab[2Jc"), "drops control characters");
    {
        char out[8];
        title_case("abcdefghijklmnop", out, sizeof out);
        CHECK(strcmp(out, "Abcdefg") == 0, "long name is cut to fit");
    }

    {
        char buf[256];
        FILE *tmp = tmpfile();
        size_t n;
        CHECK(tmp != NULL, "temp file opens");
        if (tmp) {
            CHECK(write_record(tmp, "Vatsal", 18, (time_t)0) == 0, "record written");
            rewind(tmp);
            n = fread(buf, 1, sizeof buf - 1, tmp);
            buf[n] = '\0';
            CHECK(strncmp(buf, "Player Name :Vatsal\nPlayed Date:", 32) == 0, "record keeps the old layout");
            CHECK(strstr(buf, "Score:18\n") != NULL, "record has the score");
            fclose(tmp);
        }
    }

    printf(failures ? "\n%d FAILED\n" : "\nAll tests passed\n", failures);
    return failures ? 1 : 0;
}
