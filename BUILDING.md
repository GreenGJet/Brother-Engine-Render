# Como compilar
Requisitos: compilador C++17 (g++ 13 testado) e CMake 3.20+.
```bash
mkdir build && cd build
cmake .. -DBROTHER_BUILD_DEMOS=ON
cmake --build .
./BrotherSandbox
```
Sem CMake (verificado em 2026-12-05): compile os arquivos de `ENGINE_SOURCES` do CMakeLists.txt mais `demos/Sandbox/main.cpp` com `g++ -std=c++17 -Iinclude`.
Observação: CMake não pôde ser testado neste ambiente.
