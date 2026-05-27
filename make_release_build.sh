#/bin/env bash

rm -r ../Rubix-Cube-release/
rm -r build/

mkdir build
cd build
cmake ..
make -j 8

cmake --install . --prefix ../../Rubix-Cube-release
