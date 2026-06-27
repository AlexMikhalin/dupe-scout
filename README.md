# dupe-scout

`dupe-scout` is a lightweight C++20 command-line utility for finding duplicate files in a folder tree.

It scans files recursively, groups candidates by file size, hashes only files that can actually have duplicates, and prints a compact report. It can also write the same result as JSON for later processing.

## Features

- Recursive cross-platform directory scanning with `std::filesystem`
- Size-based pre-grouping to avoid unnecessary hashing
- Streaming file hashing for large files
- Human-readable console report
- JSON report export
- CMake build and CTest-based unit tests

## Build

```bash
cmake -S . -B build
cmake --build build
```

On Windows with a multi-config generator, use:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Usage

```bash
dupe-scout scan <path> [--min-size <size>] [--json <report.json>]
```

Examples:

```bash
dupe-scout scan ~/Downloads --json report.json
dupe-scout scan C:\Users\Alex\Downloads --min-size 1MB
dupe-scout scan sample --json report.json
```

Accepted size units: `B`, `KB`, `MB`, `GB`, `TB`, plus binary spellings like `KiB`, `MiB`, `GiB`, and `TiB`.

## Console Output

```text
Scanned: 12438 files
Duplicates found: 384 files
Potential space to free: 2.7 GB

Group #1
  size: 18.4 MB
  hash: a3f9107a8b2c4d1e
  files:
    /Downloads/video.mp4
    /Backup/video_copy.mp4
```

## JSON Output

```json
{
  "scannedFiles": 12438,
  "skippedFiles": 0,
  "duplicateFiles": 384,
  "potentialSpaceToFreeBytes": 2899102925,
  "groups": [
    {
      "sizeBytes": 19293798,
      "hash": "a3f9107a8b2c4d1e",
      "files": [
        "/Downloads/video.mp4",
        "/Backup/video_copy.mp4"
      ]
    }
  ]
}
```

A sample report is available at `examples/report.json`.

## Sample Dataset

The `sample/` folder contains a small test tree with two duplicate groups and a few unique files. It is useful for checking the CLI output without scanning a large personal folder.

```bash
dupe-scout scan sample
```

## How It Works

1. Walk the target directory recursively.
2. Ignore files smaller than `--min-size`, when the option is provided.
3. Group files by byte size.
4. Hash only size groups with at least two files.
5. Report hash groups that contain more than one file.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

The tests cover deterministic file hashing and duplicate detection through temporary test folders.
