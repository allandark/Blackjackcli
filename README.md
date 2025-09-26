# Blackjack Game



## Setup
### Dependencies
- CMake
- Powershell
- MSVC compiler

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
cmake --build . --config Debug --target ALL_BUILD -j 16 
```

### Docs
To generate documentation call:
```
doxygen Doxyfile
```
It requires:  
- [graphviz](https://graphviz.org/download)  
- [doxygen](https://www.doxygen.nl/download.html)  