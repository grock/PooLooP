#!/bin/bash

# KrocK
# Compiles the PooLooP application with G++.

clear

echo "Creating resource headers..."
xxd -i assets/ttf-hack/Hack-Bold.ttf > Hack-Bold.h
xxd -i assets/ttf-hack/Hack-BoldItalic.ttf > Hack-BoldItalic.h
xxd -i assets/ttf-hack/Hack-Italic.ttf > Hack-Italic.h
xxd -i assets/ttf-hack/Hack-Regular.ttf > Hack-Regular.h
xxd -i assets/click.wav > ../click.h
xxd -i assets/metronome_click_signal.png > metronome_click_signal.h
xxd -i assets/pooloop_logo.png > pooloop_logo.h
xxd -i assets/record_signal.png > record_signal.h

echo "Creating build directory..."
mkdir -p build

echo "Compiling..."
g++ -c global.cpp logging.cpp sample.cpp jack.cpp main.cpp `wx-config --cxxflags`

echo "Linking..."
g++ global.o logging.o sample.o jack.o main.o -o build/PooLooP -ljack `wx-config --libs`

echo "Moving files to Build directory..."
mv *.o build

echo "Compilation completed."
