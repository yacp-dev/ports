#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pithy.h"

static void
test_roundtrip(const char *input, size_t input_len, int level)
{
	size_t max_len = pithy_MaxCompressedLength(input_len);
	assert(max_len > 0);

	char *compressed = malloc(max_len);
	assert(compressed != NULL);

	size_t comp_len = pithy_Compress(input, input_len, compressed, max_len, level);
	assert(comp_len > 0);
	assert(comp_len <= max_len);

	size_t parsed_len = 0;
	assert(pithy_GetDecompressedLength(compressed, comp_len, &parsed_len) == 1);
	assert(parsed_len == input_len);

	char *decompressed = malloc(input_len);
	assert(decompressed != NULL);
	assert(pithy_Decompress(compressed, comp_len, decompressed, input_len) == 1);
	assert(memcmp(input, decompressed, input_len) == 0);

	/* Decompress with too-small output buffer must fail */
	if (input_len > 1) {
		assert(pithy_Decompress(compressed, comp_len, decompressed, input_len - 1) == 0);
	}

	free(decompressed);
	free(compressed);
}

int
main(void)
{
	const char *short_msg = "Hello, pithy compression on Cygwin!";
	size_t short_len = strlen(short_msg);

	/* Repetitive buffer (64 KiB) */
	size_t rep_len = 65536;
	char *rep_buf = malloc(rep_len);
	assert(rep_buf != NULL);
	for (size_t i = 0; i < rep_len; i++) {
		rep_buf[i] = (char)('A' + (i % 26));
	}

	/* Pseudo-random buffer (16 KiB) */
	size_t rnd_len = 16384;
	char *rnd_buf = malloc(rnd_len);
	assert(rnd_buf != NULL);
	uint32_t state = 0x12345678u;
	for (size_t i = 0; i < rnd_len; i++) {
		state = state * 1664525u + 1013904223u;
		rnd_buf[i] = (char)(state >> 24);
	}

	int levels[] = { 0, 3, 6, 9 };
	for (size_t i = 0; i < sizeof(levels) / sizeof(levels[0]); i++) {
		test_roundtrip(short_msg, short_len, levels[i]);
		test_roundtrip(rep_buf, rep_len, levels[i]);
		test_roundtrip(rnd_buf, rnd_len, levels[i]);
	}

	/* Edge cases */
	char small_out[8];
	assert(pithy_Compress(short_msg, 0, small_out, sizeof(small_out), 3) == 0);
	assert(pithy_Compress(short_msg, short_len, small_out, 1, 3) == 0);

	free(rnd_buf);
	free(rep_buf);
	printf("All pithy tests passed.\n");
	return 0;
}
