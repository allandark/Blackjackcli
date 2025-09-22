# Blackjack Game



## Setup
### Dependencies
- CMake
- Powershell
- MSVC compiler

### Build
Setup git repo
```
git clone
git submodule update --init --recursive 
```

CMake build (powershell) from root repo dir
```
New-Item build -ItemType Directory
cd build
cmake ../
cmake --build .
```