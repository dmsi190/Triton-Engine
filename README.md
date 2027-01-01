# Triton Engine

Game engine written in C++20.

Inspired by Urho3D, Wicked Engine, HPL1 Engine, UE4.

# Features
- Modern C++20
- GPU-driven rendering
- PBR shading model
- Vulkan 1.2 rendering backend
- Multithreading
- Frustum culling
- Memory allocator (UE4-like)
- Assimp 3D model loading

# Build
## Windows
1. Get CMake 4.4.0-rc3 or higher
2. Get Visual Studio 17 2022
3. For Debug, run "build_debug_win64.bat" (this will build tools static libraries and executables, engine static library and example executables)
4. Built files are located in "bin", "lib" folders respectively

# License
MIT License

Copyright (c) 2023-2027, Dmitry Sirachenko

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
