# Multi-Mode Smart File Compressor in C

A menu-driven command-line file compression and decompression utility written in standard C using 1D/2D character arrays, `<string.h>`, and file I/O (`fopen`, `fgets`, `fputs`).

## Features

- **5 Lossless Compression / Encoding Modes:**
  1. **Run-Length Encoding (`R`)** — Compresses consecutive repeated characters (e.g., `AAAAABBB` -> `R5A3B`).
  2. **Word-Dictionary Tokenizing (`D`)** — Replaces common C/English keywords (`return`, `printf`, `while`, `int`, `the`, `and`) with compact tokens (`~0`..`~5`).
  3. **Space Compaction (`B`)** — Collapses runs of spaces into `^N` markers.
  4. **Pair Folding (`V`)** — Folds repeated 2-character sequences (e.g., `ababab` -> `#3ab`).
  5. **Raw Passthrough (`N`)** — Stores short or incompressible inputs unchanged when compression adds overhead.
- **Auto-Best Mode (`6`):** Evaluates all 5 modes on the input and automatically picks the shortest output.
- **Auto-Decompress (`7`):** Reads the 1-byte header tag (`'R'`, `'D'`, `'B'`, `'V'`, `'N'`) at index `0` and restores the original file.

## Build & Run

```bash
gcc Compressor.c -o compressor
./compressor
```

On Windows:

```powershell
gcc Compressor.c -o compressor.exe
.\compressor.exe
```

## Usage

Choose an option from the menu (`1`–`7`), then enter the input file path and output file path:

```text
1:RLE(R) 2:Dict(D) 3:Space(B) 4:Pair(V) 5:Raw(N) 6:Auto 7:Decompress 0:Exit
> 6
Input file & Output file: sample.txt sample.cmp
Compressed! Header='D' | 240 bytes -> 185 bytes
```
