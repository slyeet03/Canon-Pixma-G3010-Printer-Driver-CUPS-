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
[manualduplex] argv[1] = 43
[manualduplex] argv[2] = shobhit
[manualduplex] argv[3] = sample.pdf
[manualduplex] argv[4] = 1
[manualduplex] argv[5] = AP_ColorMatchingMode=AP_VendorColorMatching
AP_D_InputSlot= nocollate com.apple.print.DialogDismissedBy=Print
com.apple.print.DocumentTicket.PMSpoolFormat=application/pdf
com.apple.print.JobInfo.PMApplicationName=Preview
com.apple.print.JobInfo.PMJobName=sample.pdf
com.apple.print.JobInfo.PMJobOwner=shobhit
com.apple.print.pageRange=All\\ 3\\ Pages
com.apple.print.PageToPaperMappingAllowScalingUp..b.
com.apple.print.PageToPaperMappingMediaName=A4
com.apple.print.PageToPaperMappingType..n.=1 com.apple.print.PDEsUsed=Preview
com.apple.print.PrinterInfo.PMColorDeviceID..n.=17640
com.apple.print.PrintSettings.PMColorSpaceModel..n.=1
com.apple.print.PrintSettings.PMCopies..n.=1
com.apple.print.PrintSettings.PMCopyCollate..b.
com.apple.print.PrintSettings.PMDestinationType..n.=1
com.apple.print.PrintSettings.PMDuplexing..n.=2
com.apple.print.PrintSettings.PMFirstPage..n.=1
com.apple.print.PrintSettings.PMLastPage..n.=2147483647
com.apple.print.PrintSettings.PMPageRange..a.0..n.=1
com.apple.print.PrintSettings.PMPageRange..a.1..n.=2147483647
com.apple.print.totalPages..n.=3 DestinationPrinterID=g3010_manualduplex
Duplex=DuplexNoTumble DuplexBindingEdge..n.=2 media=A4 PaperInfoIsSuggested..b.
noPDFIsProtected..b. pserrorhandler-requested=standard
sides=two-sided-long-edge --> point of interest
job-uuid=urn:uuid:1282bcae-7b40-3d40-5647-37766bf42859
job-originating-host-name=localhost date-time-at-creation=
date-time-at-processing= time-at-creation=1783843146
time-at-processing=1783843146 document-name-supplied=sample.pdf
job-impressions=3 com.apple.print.PrintSettings.PMTotalSidesImaged..n.=3
com.apple.print.PrintSettings.PMTotalBeginPages..n.=3 PageSize=A4 [manualduplex]
argv[6] = /private/var/spool/cups/d00043-001*/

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
