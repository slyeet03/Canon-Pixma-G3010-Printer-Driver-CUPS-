// #include "pdf.h"
#include <stdio.h>
#include <unistd.h>

/*
 * output from my pc
 *
[manualduplex] argc=7
[manualduplex] argv[0] = g3010_manualduplex
[manualduplex] argv[1] = 15
[manualduplex] argv[2] = shobhit
[manualduplex] argv[3] = sample.pdf
[manualduplex] argv[4] = 1
[manualduplex] argv[5] = finishings=3 number-up=1
job-uuid=urn:uuid:00c8b251-78f8-3388-5aa5-5f2d2db24fff
job-originating-host-name=localhost date-time-at-creation=
date-time-at-processing= time-at-creation=1783360478
time-at-processing=1783360478 document-name-supplied=sample.pdf [manualduplex]
argv[6] = /private/var/spool/cups/d00015-001
*/
int main(int argc, char *argv[]) {

  fprintf(stderr, "[manualduplex] argc=%d\n", argc);
  for (int i = 0; i < argc; i++) {
    fprintf(stderr, "[manualduplex] argv[%d] = %s\n", i, argv[i]);
  }

  FILE *in = stdin;
  if (argc == 7) {
    in = fopen(argv[6], "rb");
    if (!in) {
      fprintf(stderr, "[manualduplex] ERROR: could not open input file %s\n",
              argv[6]);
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
