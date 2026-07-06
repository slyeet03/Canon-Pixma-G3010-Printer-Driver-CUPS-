# Manual Duplex CUPS Filter

A custom CUPS filter that adds manual duplex printing support to printers that do not have built-in duplex hardware.
This project intercepts PDF print jobs before they are converted into printer specific data, automatically splits the document into front and back pages, prints the front pages first, pauses for the user to flip the paper, and then prints the remaining pages.
The goal is to make manual duplex printing feel as seamless as possible while remaining compatible with the standard CUPS printing pipeline.

# Why This Exists

There was no CUPS driver for my Canon PIXMA G3010 printer that would allow manual duplexing since the printer doesn't have duplex as an option. So to make my life easier I made this CUPS filter that would allow anyone to do duplex printing on printers that doesn't even have that option.

# How It Works

## Standard CUPS Pipeline

Normally, a PDF print job follows a pipeline similar to:

```text
Application
      │
      ▼
    PDF File
      │
      ▼
  CUPS Scheduler
      │
      ▼
    PDF Filters
      │
      ▼
 Raster Filter
      │
      ▼
Printer Driver Filter
      │
      ▼
    Backend
      │
      ▼
    Printer
```

Each filter simply reads input, transforms it, and passes the result to the next filter.

## Modified Pipeline

This project inserts a custom PDF filter before rasterization.

```text
Application
      │
      ▼
    PDF File
      │
      ▼
 Manual Duplex Filter
      │
      ├──────────────┐
      │              │
      ▼              ▼
 Odd Pages      Even Pages
      │              │
      │        Submitted as
      │         Held Job
      │
      ▼
Normal CUPS Pipeline
      │
      ▼
 Printer
      │
      ▼
User flips paper
      │
      ▼
Held Job Released
      │
      ▼
Printer prints back sides
```

# Processing Flow

When a print job enters the filter:

1. Receive the PDF from CUPS.
2. Determine whether duplex printing was requested.
3. Ignore processing if this is already a generated second pass job.
4. Split the PDF into:
   - Odd pages
   - Even pages
5. Send the odd page PDF through the normal CUPS pipeline.
6. Submit the even page PDF as a new held print job.
7. Display a macOS dialog instructing the user to flip and reload the paper.
8. Release the held job after confirmation.
9. The printer prints the reverse sides.

# Technologies Used

- C
- CUPS API
- qpdf
- AppleScript (`osascript`)
- macOS Printing System

# Installation

1. Build the filter.

```bash
make
```

2. Copy the executable into the CUPS filter directory.

```bash
sudo cp manualduplex /usr/libexec/cups/filter/
```

3. Modify the printer PPD to register the filter.

Right before the `*cupsFilter:` line add:

```ppd
*cupsPreFilter: "application/pdf 0 /usr/libexec/cups/filter/manualduplex"
```

4. Install or update the printer using the modified PPD.

5. Restart CUPS or re-add the printer if necessary.

# Limitations

- Currently designed for macOS.
- Requires CUPS.
- Requires `qpdf`.
- Page ordering may require calibration for different printer models.
- Intended for printers without automatic duplex hardware.

# License

This project is released under the MIT License.
