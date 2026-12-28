#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "bestline.h"

static void test_character_width(void) {
    assert(bestlineCharacterWidth('a') == 1);
    assert(bestlineCharacterWidth(' ') == 1);
    assert(bestlineCharacterWidth(0x3042) == 2); /* U+3042 HIRAGANA LETTER A */
    assert(bestlineCharacterWidth(0x4E2D) == 2); /* U+4E2D CJK UNIFIED IDEOGRAPH */
}

static void test_case_conversion(void) {
    assert(bestlineUppercase('a') == 'A');
    assert(bestlineUppercase('z') == 'Z');
    assert(bestlineUppercase('A') == 'A');
    assert(bestlineUppercase('0') == '0');

    assert(bestlineLowercase('A') == 'a');
    assert(bestlineLowercase('Z') == 'z');
    assert(bestlineLowercase('a') == 'a');
    assert(bestlineLowercase('0') == '0');
}

static void test_separators(void) {
    assert(bestlineIsSeparator(' '));
    assert(bestlineIsSeparator('/'));
    assert(!bestlineNotSeparator(' '));

    assert(!bestlineIsSeparator('a'));
    assert(!bestlineIsSeparator('0'));
    assert(bestlineNotSeparator('a'));
    assert(bestlineNotSeparator('0'));
}

static void test_completions(void) {
    bestlineCompletions lc = {0, NULL};
    bestlineAddCompletion(&lc, "hello");
    bestlineAddCompletion(&lc, "hello world");
    assert(lc.len == 2);
    assert(strcmp(lc.cvec[0], "hello") == 0);
    assert(strcmp(lc.cvec[1], "hello world") == 0);
    bestlineFreeCompletions(&lc);
}

static void test_history(void) {
    char path[] = "/tmp/bestline_test_XXXXXX";
    int fd = mkstemp(path);
    assert(fd >= 0);
    close(fd);

    assert(bestlineHistoryAdd("first command"));
    assert(bestlineHistoryAdd("second command"));
    assert(bestlineHistorySave(path) == 0);
    bestlineHistoryFree();

    assert(bestlineHistoryLoad(path) == 0);
    bestlineHistoryFree();
    unlink(path);
}

int main(void) {
    test_character_width();
    test_case_conversion();
    test_separators();
    test_completions();
    test_history();
    return 0;
}
