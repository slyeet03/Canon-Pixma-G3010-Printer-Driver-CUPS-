#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  fprintf(stderr, "DEBUG: manualduplex called with argc=%d\n", argc);
  for (int i = 0; i < argc; i++) {
    fprintf(stderr, "DEBUG: argv[%d] = %s\n", i, argv[i]);
  }

  FILE *in = stdin;
  if (argc == 7) {
    in = fopen(argv[6], "rb");
    if (!in) {
      fprintf(stderr, "ERROR: could not open input file %s\n", argv[6]);
      return 1;
    }
  }

  char buf[65536];
  size_t n;
  while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
    fwrite(buf, 1, n, stdout);
  }
  fflush(stdout);

  if (in != stdin)
    fclose(in);
  return 0;
}
