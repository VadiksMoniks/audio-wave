# **audio-wave**

Simple C++ audio player to play music

<!--![Screenshot](screen1.png)


![Screenshot](screen2.png)-->
<p align="center">
  <img src="screen1.png" width="45%">
  <img src="screen2.png" width="45%">
</p>

## **Key Features**
- You can use it as desktop player to play music
- Supports .wav and .mp3
- Repeat and Shuffle modes
- Reading id3 tags from .mp3
- Automaticaly updating playlist after adding or removing songs from `music` folder
- Hiding playlist
- Volume level control

---

## Quick Start (Windows)

Last builded version is currently available for Windows only.
https://github.com/VadiksMoniks/audio-wave/releases/tag/v1.1.0

1. Download the application archive and extract it.
2. Add your songs to the `music` folder so they appear in the playlist.
3. Run the application.

## Building from Source

### Dependencies

| Library | Purpose / files | Source |
|---------|-----------------|--------|
| Qt 6| Required to build and run the project | [qt.io](https://www.qt.io/download) |
| SDL2 | Audio library | [libsdl.org](https://www.libsdl.org/) |
| minimp3 | `minimp3.h`, `minimp3_ex.h` | [lieff/minimp3](https://github.com/lieff/minimp3) |

### Steps

1. Clone or download this repository.
2. Download `minimp3.h` and `minimp3_ex.h` and add them into `Libraries` folder inside this project.
3. Install Qt and SDL2.
4. Set the path to SDL2 in `CMakeLists.txt` (line 13).

## Feedback

I'd be glad to hear your opinion. Feedback and critique are welcome!