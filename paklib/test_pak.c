/* Round trip through libpak: create a pak, insert two files, reopen it and
 * extract them again. */
#include <pak.h>

#define CHECK(cond) \
  do { \
    if (!(cond)) { \
      fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__, #cond); \
      return 1; \
    } \
  } while (0)

static const char first[] = "first\n\r\n\0binary";
static const char second[] = "the second file";

static int write_file(const char *name, const char *data, size_t size)
{
  FILE *f = fopen(name, "wb");
  CHECK(f != NULL);
  CHECK(fwrite(data, 1, size, f) == size);
  CHECK(fclose(f) == 0);
  return 0;
}

static int same_content(const char *name, const char *data, size_t size)
{
  char buf[64];
  FILE *f = fopen(name, "rb");
  CHECK(f != NULL);
  CHECK(fread(buf, 1, sizeof(buf), f) == size);
  CHECK(fclose(f) == 0);
  CHECK(memcmp(buf, data, size) == 0);
  return 0;
}

int main(void)
{
  pakfile *pak;

  CHECK(write_file("first.bin", first, sizeof(first)) == 0);
  CHECK(write_file("second.txt", second, sizeof(second)) == 0);

  createPak("test.pak");
  pak = openPak("test.pak");
  CHECK(pak != NULL);
  CHECK(checkPak(pak) == 0);
  CHECK(insertPak("first.bin", "data/first.bin", pak) == 0);
  CHECK(insertPak("second.txt", "data/second.txt", pak) == 0);
  closePak(pak);

  pak = openPak("test.pak");
  CHECK(pak != NULL);
  CHECK(checkPak(pak) == 0);
  CHECK(inPak("data/missing", pak) == NULL);
  CHECK(extractPak("data/first.bin", "first.out", pak) == 0);
  CHECK(extractPak("data/second.txt", "second.out", pak) == 0);
  closePak(pak);

  CHECK(same_content("first.out", first, sizeof(first)) == 0);
  CHECK(same_content("second.out", second, sizeof(second)) == 0);
  return 0;
}
