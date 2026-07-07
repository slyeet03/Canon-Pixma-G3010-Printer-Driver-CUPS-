#include "pdf.h"
#include <qpdf/qpdf-c.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int count_pages(char *fileName) {
  // initializing the qpdf
  qpdf_data qpdf = qpdf_init();
  // reading the pdf
  QPDF_ERROR_CODE err = qpdf_read(qpdf, fileName, NULL);

  // if readingf failed
  if (qpdf_has_error(qpdf)) {
    qpdf_error e = qpdf_get_error(qpdf);
    fprintf(stderr, "[manualduplex] qpdf error: %s\n",
            qpdf_get_error_full_text(qpdf, e));
    qpdf_cleanup(&qpdf);
    return -1;
  }

  int pages = qpdf_get_num_pages(qpdf);

  if (pages < 0 && qpdf_has_error(qpdf)) {
    qpdf_error e = qpdf_get_error(qpdf);
    fprintf(stderr, "[manualduplex] qpdf error getting page count: %s\n",
            qpdf_get_error_full_text(qpdf, e));
  }

  qpdf_cleanup(&qpdf);

  return pages;
}
