# RISC-V Single-Cycle CPU Simulator (C++)

## Build
g++ -std=c++17 -O2 -Wall -Wextra *.cpp -o cpusim

## Run
./cpusim traces/25instMem-r.txt
./cpusim traces/25instMem-swr.txt
./cpusim traces/25instMem-jswr.txt

## Output
The program prints `(a0,a1)` exactly, e.g. `(5,1)`.
