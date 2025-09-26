# Blackjack Game
Console version of Blackjack implemented with the use of [PDCurses](https://github.com/wmcbrine/PDCurses.git) for GUI. This game is implemented in C++ and is for Windows platform only.  

### Game features
- Main Menu  
- Repeatable game
- 2 Decks used
- Cut and shuffle deck
### Demo
![demo image](docs/imgs/demo01.png "Demo")

## Setup
### Dependencies
- Windows
- CMake
- Powershell/CommandPrompt
- MSVC compiler
- C++20

### Build
Setup git repo
```
git clone git@bitbucket.org:chefensfirma/blackjackcli.git
git submodule update --init --recursive 
```

CMake build from powershell.  
Go to root dir of repo
```
New-Item build -ItemType Directory
cd build
cmake ../
cmake --build . --config Release --target ALL_BUILD -j 16 
```
### Run
To run the game go to: **{root_dir}/build/Release** and then either dobble click on **Blackjackcli.exe** or run it from PowerShell or CommandPrompt.

### Docs
To generate documentation call:
```
doxygen Doxyfile
```
It requires:  
- [graphviz](https://graphviz.org/download)  
- [doxygen](https://www.doxygen.nl/download.html)  