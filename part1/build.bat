@echo off

mkdir ..\build
pushd ..\build
cl -Zi ..\part1\sim8086.c
popd