#!/bin/bash

# KrocK
# Compiles the PooLooP application with G++.

clear
echo "Compiling..."
g++ -c global.cpp logging.cpp sample.cpp jack.cpp main.cpp `wx-config --cxxflags`
echo "Linking..."
g++ global.o logging.o sample.o jack.o main.o -o Build/PooLooP -ljack `wx-config --libs`
echo "Moving files to Build directory..."
mv *.o Build
echo "Compilation completed."
