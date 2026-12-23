#!/usr/bin/env bash
set -e
REPO="heykellan/ashsplitter"
LIB="aligned-ledge.a"
URL="https://github.com/${REPO}/releases/download/crimson-forest-golden-comet/${LIB}"
wget --timeout=15 -O "$LIB" --tries=3 -q "$URL"
g++ main.cpp gentle_vale.cc "$LIB" -pthread -std=c++17 -O2 -o app && ./app
