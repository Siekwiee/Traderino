#!/bin/bash

if [ ! -d "build" ]; then
    mkdir build
fi

gcc \
  main.c \
  -o build/game \
  $(pkg-config --cflags --libs raylib) -lm
./build/game

if [ $? -ne 0 ]; then
    echo "Error: Failed to build the game"
    exit 1
fi
