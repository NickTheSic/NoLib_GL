@echo off
pushd build
set defines= -D_WINDOWS
set links= -lopengl32 -luser32 -lgdi32
@echo on


g++ -g -ggdb -Wall -pedantic %defines% ../src/main.cpp -o main.exe %links%


@echo off
popd
@echo on
