# Multi-Mode Smart File Compressor in C

![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Paradigm](https://img.shields.io/badge/Interface-CLI-2ea44f?style=flat-square)
![Compression](https://img.shields.io/badge/Compression-Lossless%20(5%20Modes)-blue?style=flat-square)

A menu-driven command-line file compression and decompression utility written in standard C using 1D/2D character arrays, `<string.h>`, and file I/O (`fopen`, `fgets`, `fputs`).

## Pipeline Overview

```mermaid
flowchart LR
    A["Input File"] --> B["Read Buffer (MAX_IN=1000)"]
    B --> C{"Mode Selection"}
    C -->|"1-5"| D["Single Encoder (R / D / B / V / N)"]
    C -->|"6: Auto-Best"| E["Run All 5 & Pick Shortest"]
    D --> F["Prepend 1-Byte Header Tag"]
    E --> F
    F --> G["Write Compressed File"]
    G -->|"7: Decompress"| H["Read Tag [0] & Restore Losslessly"]
```

## Compression Modes

Every compressed output starts with a **1-byte metadata header tag** at index `0` (`'R'`, `'D'`, `'B'`, `'V'`, or `'N'`). During decompression, the program inspects this tag to automatically select the matching decoder and restore the original file losslessly.

| Tag | Mode | Strategy | Example |
| :---: | :--- | :--- | :--- |
| `R` | **Run-Length Encoding** | Collapses consecutive identical characters (up to 9) | `AAAAABBB` &rarr; `R5A3B` |
| `D` | **Dictionary Tokenizing** | Replaces common keywords (`return`, `printf`, `while`, `int`, `the`, `and`) with 2-byte tokens | `int ` &rarr; `~3 ` |
| `B` | **Space Compaction** | Collapses multi-space indentation runs (up to 9) | `    ` &rarr; `^4` |
| `V` | **Pair Folding** | Folds repeated 2-character patterns | `ababab` &rarr; `#3ab` |
| `N` | **Raw Passthrough** | Preserves input unchanged when compression adds overhead | `hi` &rarr; `Nhi` |

- **Auto-Best Mode (`6`):** Evaluates all 5 encoders (`encRLE`, `encDict`, `encSpace`, `encPair`, `encRaw`) and selects whichever produces the shortest `strlen()`.
- **Auto-Decompress (`7`):** Reads `in[0]` and routes to the matching decoder via `decompress()`.

## Build & Run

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

> [!NOTE]
> Buffer limits are sized for lightweight CLI text files (`MAX_IN = 1000`, `MAX_OUT = 2048`), and marker prefixes (`~`, `^`, `#`) are reserved in modes `D`, `B`, and `V`.
