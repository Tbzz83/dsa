#!/bin/bash

dir="$1"
g++ -Wall -std=c++17 ${dir}/main.cpp -o ${dir}/main.out && ./${dir}/main.out
