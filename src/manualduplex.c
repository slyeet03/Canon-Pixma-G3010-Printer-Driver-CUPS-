#include "pdf.h"
#include "util.h"
#include <stdio.h>
#include <stdlib.h>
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
  logging_args(argc, argv);

  int pages = count_pages(argv[6]);
  if (pages < 0) {
    fprintf(stderr, "[manualduplex] Failed to get page count\n");
    return 1;
  }

  fprintf(stderr, "[manualduplex] PDF contains %d pages\n", pages);

  return 0;
}
