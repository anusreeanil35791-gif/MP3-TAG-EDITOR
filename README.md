# MP3 Tag Reader and Editor

## Overview
A command-line application developed in C to read and modify ID3v2 metadata stored in MP3 files.

## Features
- View MP3 metadata.
- Modify song title.
- Modify artist name.
- Modify album name.
- Modify release year.
- Modify genre.
- Modify comments.
- Display help and usage instructions.

## Technologies Used
- C Programming
- File Handling
- Structures
- Pointers
- String Manipulation
- Binary File Operations
- Endianness Conversion

## ID3 Tags Supported

| Frame ID | Description |
|---|---|
| TIT2 | Song Title |
| TPE1 | Artist |
| TALB | Album |
| TYER | Year |
| TCON | Genre |
| COMM | Comment |

## Compilation

```bash
make
```

## Usage

### View MP3 Details
```bash
./mp3_editor -v sample.mp3
```

### Edit MP3 Details
```bash
./mp3_editor -e -t "New Title" sample.mp3
./mp3_editor -e -a "New Artist" sample.mp3
./mp3_editor -e -A "New Album" sample.mp3
./mp3_editor -e -y "2026" sample.mp3
./mp3_editor -e -m "Rock" sample.mp3
./mp3_editor -e -c "New Comment" sample.mp3
```

### Help
```bash
./mp3_editor --help
```

## Concepts Implemented
- ID3v2 metadata parsing
- Binary file handling
- Big-endian to little-endian conversion
- File pointers and structures
- Dynamic memory concepts
- Command-line argument validation
- File modification using temporary files
