# Multi-Mode Smart File Compressor in C

A menu-driven command-line file compression and decompression utility written in standard C using 1D/2D character arrays, `<string.h>`, and file I/O (`fopen`, `fgets`, `fputs`).

## How It Works

Every compressed output starts with a **1-byte metadata header tag** at index `0` (`'R'`, `'D'`, `'B'`, `'V'`, or `'N'`). During decompression, the program inspects this header tag to automatically select the matching decoder and restore the original file losslessly.

| Tag | Mode | Strategy | Example |
| --- | --- | --- | --- |
| `R` | Run-Length Encoding | Collapses consecutive identical characters (up to 9) | `AAAAABBB` -> `R5A3B` |
| `D` | Dictionary Tokenizing | Replaces common words (`return`, `printf`, `while`, `int`, `the`, `and`) with 2-byte tokens | `int ` -> `~3 ` |
| `B` | Space Compaction | Collapses multi-space indentation runs (up to 9) | `    ` -> `^4` |
| `V` | Pair Folding | Folds repeated 2-character patterns | `ababab` -> `#3ab` |
| `N` | Raw Passthrough | Preserves input unchanged when compression adds overhead | `hi` -> `Nhi` |

- **Auto-Best Mode (`6`):** Runs all 5 encoders (`encRLE`, `encDict`, `encSpace`, `encPair`, `encRaw`) on the input and automatically picks whichever output has the smallest `strlen()`.
- **Auto-Decompress (`7`):** Reads the header character and reconstructs the original content via `decompress()`.

## Build & Run

Using GCC (Linux / macOS / Windows MSYS2-MinGW):

```bash
gcc Compressor.c -o compressor
./compressor
```

## Example Session

```text
1:RLE(R) 2:Dict(D) 3:Space(B) 4:Pair(V) 5:Raw(N) 6:Auto 7:Decompress 0:Exit
> 6
Input file & Output file: sample.txt sample.cmp
Compressed! Header='D' | 240 bytes -> 185 bytes

1:RLE(R) 2:Dict(D) 3:Space(B) 4:Pair(V) 5:Raw(N) 6:Auto 7:Decompress 0:Exit
> 7
Input file & Output file: sample.cmp restored.txt
Restored! 185 bytes -> 240 bytes
```

## Notes & Constraints

- Buffer limits are configured for first-year lab/CLI text files (`MAX_IN = 1000`, `MAX_OUT = 2048`).
- Marker symbols (`~`, `^`, `#`) are reserved control prefixes in modes `D`, `B`, and `V`.
