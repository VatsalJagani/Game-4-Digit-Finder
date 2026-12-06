/*
	developer Vatsal Jagani
	Game 4-digit Finder.....
	language : C
		without using graphics..

	Runs on Windows, Linux and macOS terminals.
	Build:  gcc -std=c99 -O2 -o 4DigitFinder 4DigitFinder.c
	Play:   ./4DigitFinder            (add --skip-intro to go straight to the game)
*/

#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define SIZE 4
#define TRY 20
#define CHEAT_CODE 828725L
#define NAME_LEN 40
#define LINE_LEN 128
#define RECORD_FILE "record4digit.txt"

/* what play_turn() says about a guess */
#define TURN_WIN 1
#define TURN_LOST 0
#define TURN_AGAIN (-99)

#ifdef _WIN32
#define PR "\x02"              /* smiley in the Windows console code page */
#define HIDDEN "\xB1"          /* shaded block in the Windows console code page */
#else
#define PR "\xE2\x98\xBB"      /* smiley, UTF-8 */
#define HIDDEN "\xE2\x96\x92"  /* shaded block, UTF-8 */
#endif

int score = TRY;          /* tries left */
int original;             /* the number to find */
int Soriginal[SIZE];      /* its digits, ones first */
int show_secret = 0;      /* set by the cheat code */

/* every guess so far, for the table on screen */
int tries = 0;
int guesses[TRY];
int fulls[TRY];
int halves[TRY];

static int skip_intro = 0;

void starting(void);
void wait_short(void);
void waitL(int n);
void vname(void);
void printer(const char s[]);
void Instruction(void);
void Thanks(void);
void Starting_Random(unsigned int seed, int secret);
void print_once(const char *notice);
int count_fh(int secret, int guess, int *f, int *h);
int parse_guess(const char *line, long *value);
int play_turn(int guess);
void title_case(const char *in, char *out, size_t size);
int write_record(FILE *info, const char *name, int final_score, time_t when);
void record(void);


/* ---------- console helpers (Windows and POSIX) ---------- */

static void sleep_ms(int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

static void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

/* read one line; drops the rest of a line that is too long. 0 at end of input */
static int read_line(char *buf, size_t size)
{
    size_t len;
    if (fgets(buf, (int)size, stdin) == NULL)
        return 0;
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    return 1;
}

/* wait for Enter; ends the game if input is closed */
static void wait_enter(void)
{
    char buf[LINE_LEN];
    if (!read_line(buf, sizeof buf))
        exit(0);
}


/* ---------- intro ---------- */

void starting(void)
{
    char s1[]="WEL - COME TO PLAY THE NEW GAME";
    char s2[]="4-DIGIT finder";
    char s3[]="THIS GAME IS DENOTED TO   MY Great FATHER";
    char s4[]="PRESS ENTER TO CONTINUE";

    waitL(2);
    clear_screen();
    printf("\n\n\n\n\n\n\n\t\t\t");
    printer(s1);
    waitL(2);
    printf("\n\n\n\n\t\t\t\t");
    printer(s2);
    printf("\n\n\n\n\t\t\t\t");
    printer(s4);
    wait_enter();

    vname();

    printf("\n\n\n\n\t\t");
    printer(s3);
    waitL(20);

    Thanks();
    Instruction();
}

void Instruction(void)
{
    clear_screen();
    printf("\n\n\t\t\tHOW TO PLAY\n\n");
    printf("  -> The computer picks a secret number from 1000 to 9999.\n\n");
    printf("  -> Type a 4-digit guess and press Enter. You get a clue:\n");
    printf("        F (FULL) = right digit in the right place\n");
    printf("        H (HALF) = right digit in the wrong place\n\n");
    printf("        Secret 5684, guess 1234  ->  1F 0H\n");
    printf("        Secret 5684, guess 1054  ->  1F 1H\n\n");
    printf("  -> You have %d tries. 4F means you found it and WIN!\n\n", TRY);
    printf("  -> Type q to quit.\n\n");
    printf("  Questions or ideas: github.com/VatsalJagani/Game-4-Digit-Finder\n\n\n");
    printf("\t\t\tPRESS ENTER TO PLAY\n");
    wait_enter();
}

void Thanks(void)
{
    char t[]="THANKS";
    char t1[]="Thanks to GOD for giving me proper inspiration.....";
    char t2[]="Thanks to my PARENTS whom wonderful bless always with me.....";
    char t3[]="Special thanks to Haresh Karena and Sanjay Gajjar and other friends";

    clear_screen();
    printf("\n\n\t\t\t\t");
    printer(t);
    waitL(1);
    printf("\n\n\n\n\t");
    printer(t1);
    printf("\n\n\t");
    printer(t2);
    printf("\n\n\t");
    printer(t3);
    printf("\n\n\t");
    waitL(30);
}

void wait_short(void)
{
    if (!skip_intro)
        sleep_ms(10);
}

void waitL(int n)
{
    int i;
    for (i = 0; i < n * 10; i++)
        wait_short();
}

/* the developer's name, drawn with smileys */
void vname(void)
{
    static const char *rows[] = {
        "   ###        ###    ###      #########   #######         ###        ###",
        "    ###      ###   ### ###       ###      ##   ##       ### ###      ###",
        "     ###    ###   ###   ###      ###      ##           ###   ###     ###",
        "      ###  ###   ###########     ###      #######     ###########    ###",
        "       ######   ###       ###    ###           ##    ###       ###   ###",
        "        ####   ###         ###   ###      #######   ###         ###  #######",
    };
    size_t r;
    const char *p;

    clear_screen();
    printf("\n\n\n\n\n\n");
    for (r = 0; r < sizeof rows / sizeof rows[0]; r++) {
        for (p = rows[r]; *p; p++) {
            if (*p == '#')
                printf("%s", PR);
            else
                putchar(*p);
            wait_short();
        }
        putchar('\n');
    }
    waitL(4);
}

void printer(const char s[])
{
    int i = 0;
    while (s[i] != '\0') {
        putchar(s[i]);
        wait_short();
        wait_short();
        i++;
    }
}


/* ---------- game ---------- */

/*
   F = digits in the same place. H = other digits the two numbers share,
   each digit counted once (secret 1122 and guess 2211 give 0F 4H).
*/
int count_fh(int secret, int guess, int *f, int *h)
{
    int s[SIZE], g[SIZE], in_secret[10] = {0}, in_guess[10] = {0};
    int i, shared = 0;

    if (secret < 1000 || secret > 9999 || guess < 1000 || guess > 9999)
        return -1;
    *f = 0;
    for (i = 0; i < SIZE; i++) {
        s[i] = secret % 10;
        g[i] = guess % 10;
        secret /= 10;
        guess /= 10;
        if (s[i] == g[i])
            (*f)++;
        in_secret[s[i]]++;
        in_guess[g[i]]++;
    }
    for (i = 0; i < 10; i++)
        shared += in_secret[i] < in_guess[i] ? in_secret[i] : in_guess[i];
    *h = shared - *f;
    return 0;
}

/*
   A guess is a whole number with spaces around it allowed.
   Returns 1 with the number in *value (any length up to 9 digits,
   so the cheat code fits), 0 for anything else.
*/
int parse_guess(const char *line, long *value)
{
    const char *p = line;
    long n = 0;
    int digits = 0;

    while (*p == ' ' || *p == '\t' || *p == '\r')
        p++;
    while (isdigit((unsigned char)*p)) {
        if (digits < 9)
            n = n * 10 + (*p - '0');
        digits++;
        p++;
    }
    while (*p == ' ' || *p == '\t' || *p == '\r')
        p++;
    if (digits == 0 || digits > 9 || *p != '\0')
        return 0;
    *value = n;
    return 1;
}

/* score one guess from 1000 to 9999 and remember it for the table */
int play_turn(int guess)
{
    int f = 0, h = 0;

    if (count_fh(original, guess, &f, &h) != 0 || tries >= TRY)
        return TURN_AGAIN;
    guesses[tries] = guess;
    fulls[tries] = f;
    halves[tries] = h;
    tries++;
    if (f == SIZE)
        return TURN_WIN;
    score--;
    if (score <= 0)
        return TURN_LOST;
    return TURN_AGAIN;
}

void Starting_Random(unsigned int seed, int secret)
{
    int i, no;

    srand(seed);
    original = secret ? secret : (rand() % 9000) + 1000;
    no = original;
    for (i = 0; i < SIZE; i++) {
        Soriginal[i] = no % 10;
        no /= 10;
    }
    score = TRY;
    tries = 0;
    show_secret = 0;
}

static void print_try(int i)
{
    if (i < tries)
        printf("   %2d   %d   %dF %dH", i + 1, guesses[i], fulls[i], halves[i]);
    else
        printf("   %2d   ----   -- --", i + 1);
}

/* the whole game screen, drawn again after every guess (fits 80x24) */
void print_once(const char *notice)
{
    int i, half = TRY / 2;

    clear_screen();
    printf("\n   4-DIGIT FINDER%42sTRIES LEFT : %02d\n\n", "", score);
    printf("   Secret number :  ");
    if (show_secret)
        printf("%d", original);
    else
        for (i = 0; i < SIZE; i++)
            printf("%s ", HIDDEN);
    printf("\n\n");
    printf("    #  GUESS   CLUE          #  GUESS   CLUE\n");
    for (i = 0; i < half; i++) {
        print_try(i);
        printf("      ");
        print_try(i + half);
        printf("\n");
    }
    printf("\n   F = right digit, right place     H = right digit, wrong place\n");
    if (notice && *notice)
        printf("\n   %s\n", notice);
    else
        printf("\n\n");
}

/* "vatsal  jagani" -> "Vatsal  Jagani"; keeps printable characters only */
void title_case(const char *in, char *out, size_t size)
{
    size_t j = 0;
    int new_word = 1;

    if (size == 0)
        return;
    while (*in == ' ')
        in++;
    for (; *in && j + 1 < size; in++) {
        unsigned char c = (unsigned char)*in;
        if (c < 32 || c == 127)
            continue;
        out[j++] = (char)(new_word ? toupper(c) : c);
        new_word = (c == ' ');
    }
    while (j > 0 && out[j - 1] == ' ')
        j--;
    out[j] = '\0';
}

/* same layout as the old record4digit.txt, so old records still read fine */
int write_record(FILE *info, const char *name, int final_score, time_t when)
{
    int i;

    if (fprintf(info, "Player Name :%s\n", name) < 0)
        return -1;
    fprintf(info, "Played Date:%s", ctime(&when));
    fprintf(info, "Score:%d\n", final_score);
    for (i = 0; i <= 50; i++)
        fputc('_', info);
    return fputc('\n', info) == EOF ? -1 : 0;
}

void record(void)
{
    char line[LINE_LEN], name[NAME_LEN];
    FILE *info;
    int c;

    printf("\n   Enter your name : ");
    if (!read_line(line, sizeof line))
        return;
    title_case(line, name, sizeof name);
    if (name[0] == '\0')
        strcpy(name, "Player");

    info = fopen(RECORD_FILE, "a");
    if (info == NULL || write_record(info, name, score, time(NULL)) != 0)
        printf("   Couldn't save your score to %s\n", RECORD_FILE);
    if (info != NULL)
        fclose(info);

    printf("   Want to see past records? (y/N) : ");
    if (!read_line(line, sizeof line) || (line[0] != 'y' && line[0] != 'Y'))
        return;
    info = fopen(RECORD_FILE, "r");
    if (info == NULL)
        return;
    clear_screen();
    printf("\n\t\t\tPAST RECORDS\n\n");
    while ((c = getc(info)) != EOF)
        putchar(c);
    fclose(info);
    printf("\n\t\t\tPRESS ENTER TO EXIT\n");
    wait_enter();
}


#ifndef FINDER_NO_MAIN
int main(int argc, char *argv[])
{
    char line[LINE_LEN], notice[LINE_LEN];
    char s[] = "THANKS TO PLAY AND GOOD LUCK FOR NEXT TIME ";
    unsigned int seed = (unsigned int)time(NULL);
    int secret = 0, result = TURN_AGAIN, i;
    long value;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--skip-intro") == 0) {
            skip_intro = 1;
        } else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) {
            seed = (unsigned int)strtoul(argv[++i], NULL, 10);
        } else if (strcmp(argv[i], "--secret") == 0 && i + 1 < argc
                   && parse_guess(argv[i + 1], &value) && value >= 1000 && value <= 9999) {
            secret = (int)value;   /* for tests: play against a known number */
            i++;
        } else {
            printf("Usage: %s [--skip-intro] [--seed N]\n", argv[0]);
            return 2;
        }
    }

    setvbuf(stdout, NULL, _IONBF, 0);   /* show the typing effect letter by letter */
#ifdef _WIN32
    system("color F");
#endif

    if (!skip_intro)
        starting();
    Starting_Random(seed, secret);

    notice[0] = '\0';
    while (result == TURN_AGAIN) {
        print_once(notice);
        printf("   Your guess (1000-9999, q to quit) : ");
        if (!read_line(line, sizeof line) || line[0] == 'q' || line[0] == 'Q')
            break;
        notice[0] = '\0';
        if (!parse_guess(line, &value)) {
            snprintf(notice, sizeof notice, "Type a number from 1000 to 9999.");
        } else if (value == CHEAT_CODE) {
            show_secret = 1;
        } else if (value < 1000 || value > 9999) {
            snprintf(notice, sizeof notice, "%ld isn't 4 digits. Type a number from 1000 to 9999.", value);
        } else {
            result = play_turn((int)value);
        }
    }

    if (result == TURN_WIN) {
        show_secret = 1;
        print_once("YOU FOUND THAT NO.  YOU WIN!");
        printf("   YOUR SCORE is : %02d\n", score);
        record();
    } else if (result == TURN_LOST) {
        show_secret = 1;
        print_once("SORRY, YOU DIDN'T FIND IT.");
        printf("   The no. was : %d\n", original);
    }

    printf("\n\n\t");
    printer(s);
    printf("\n");
    waitL(3);
    return 0;
}
#endif
