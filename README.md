# C++ Music Player

A simple cross-platform music player built with C++17, supporting common audio formats with playlist management, playback control, volume adjustment, and loop modes.

## Features

- **Audio Format Support**: MP3, WAV, FLAC, OGG and more (via miniaudio library)
- **Playlist Management**: Add, remove, and navigate through songs
- **Playback Control**: Play, pause, stop, resume, seek
- **Volume Control**: Adjustable volume (0.0 - 1.0)
- **Play Modes**: 
  - Single: Play once and stop
  - Loop One: Repeat current song
  - Loop All: Repeat entire playlist
- **Progress Control**: Seek to any position in the track
- **Cross-Platform**: Works on Windows, Linux, and macOS

## Dependencies

- **CMake** 3.10 or higher
- **C++17** compatible compiler
- **miniaudio** (single-header audio library, included)

### Platform-specific Dependencies

- **Windows**: No additional dependencies (uses WinMM)
- **Linux**: pthread, m, dl
- **macOS**: CoreAudio, AudioToolbox, CoreFoundation frameworks

## Building the Project

### Windows

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Linux/macOS

```bash
mkdir build
cd build
cmake ..
make
```

## Running the Player

After building, run the executable:

```bash
# Windows
.\build\Debug\MusicPlayer.exe

# Linux/macOS
./build/MusicPlayer
```

## Usage

### Commands

```
add <filepath>     - Add a song to playlist
remove <index>     - Remove song at index
list               - Display playlist
play [index]       - Play song at index (or current)
pause              - Pause playback
resume             - Resume playback
stop               - Stop playback
next               - Play next song
prev               - Play previous song
seek <seconds>     - Seek to position (in seconds)
volume <0.0-1.0>   - Set volume (0.0 to 1.0)
mode <0-2>         - Set play mode (0:Single, 1:Loop One, 2:Loop All)
status             - Show current status
clear              - Clear playlist
help               - Show help
quit               - Exit player
```

### Example Session

```
> add C:\Music\song1.mp3
Added: C:\Music\song1.mp3

> add C:\Music\song2.mp3
Added: C:\Music\song2.mp3

> list

========== Playlist ==========
 -> [0] song1.mp3
    [1] song2.mp3
=============================
Play Mode: Loop All
=============================

> play 0
Playing song at index 0

> volume 0.5
Volume set to 50%

> mode 1
Play mode set to: Loop One

> status

========== Status ==========
Current: C:\Music\song1.mp3
Index: 0 / 1
State: Playing
Time: 00:45 / 03:22
Volume: 50%
Play Mode: Loop One
============================

> next
Playing next song

> quit
Goodbye!
```

## Project Structure

```
player/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── miniaudio.h      # Audio library
│   ├── AudioPlayer.h    # Audio player class
│   └── Playlist.h       # Playlist management class
└── src/
    ├── main.cpp         # Main program with UI
    ├── AudioPlayer.cpp  # Audio player implementation
    └── Playlist.cpp     # Playlist implementation
```

## Architecture

### AudioPlayer Class
- Manages audio engine and playback
- Provides controls for play, pause, stop, seek
- Handles volume adjustment
- Reports playback status and progress

### Playlist Class
- Manages collection of audio files
- Controls playback order based on play mode
- Provides navigation (next/previous)
- Displays playlist information

## Supported Audio Formats

- MP3
- WAV
- FLAC
- OGG/Vorbis
- And more formats supported by miniaudio

## Troubleshooting

### Audio file not playing
- Ensure the file path is correct and accessible
- Check if the audio format is supported
- Verify the audio file is not corrupted

### Build errors on Windows
- Make sure you have a C++17 compatible compiler (Visual Studio 2017 or later)
- Run CMake from the Visual Studio Developer Command Prompt

### Build errors on Linux
- Install required development libraries:
  ```bash
  sudo apt-get install build-essential cmake
  ```

## License

This project uses the miniaudio library (public domain/MIT-0).

## Credits

- **miniaudio** by David Reid - https://github.com/mackron/miniaudio
