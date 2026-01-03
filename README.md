# README
This repo is inspired by [https://learnopengl.com/](https://learnopengl.com/).

# compile
Before Compile this repo, install [libfg](https://github.com/feifei-111/fg.git) first
```sh
cmake . -B build -DCHAP=${target chapter, e.g. chap1} -DCMAKE_PREFIX_PATH=${INSTALL_PATH}
cmake --build build
./build/main
```

# Introduction
1. chap1: 
    - basic usage of opengl 
    - using affine, view, projection transforms 
    - simulating flashlight 
2. chap2: load model and texture
