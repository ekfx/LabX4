![v1.7-3](assets/checkpoints/v1.7-3.png)

# LabX4 (Finished)
A Laboratory Series that I started 9/21/2026. Inspired in S.T.A.L.K.E.R. acronyms for the lore experiments, I used it to create a linear progress between my learning in Compute Graphics, Physics, Low-level, machine understanding, memory, CPU and Cache, GPU, RAM and others.

This not offers a product perfectly and it isn't my goal with that series. Check below to know more about that project series.

# About the Code
Some instructions to know about the code and compile.

### Technologies
* C++26 with reflection
* GLFW
* GLM
* OpenGL 4.6 
* portable-file-dialog
* Dear ImGui
* Assimp (but not used yet)

### Classes and Structures
* Application
* Game (inherit from Application)
* Window
* Camera
* ShaderProgram
* ShaderObject
* Uniforms (Constant, Material, Light, LightingMap and others)
* Keyboard
* Mouse
* Display
* Image
* Texture
* ERR
* VertexArrayObject
* VertexBufferObject
* Buffer (OpenGL buffers)
* Clock

### How to compile
First download the packages, I'm using MSYS2 UCRT:
```bash
pacman -S mingw-w64-ucrt-x86_64-glm mingw-w64-ucrt-x86_64-assimp mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-ninja
```
```
```

You can use the CMake commands to compile, I didn't make a toolchain for Windows out of laziness indeed.
```bash
mkdir build && cmake -S . && cmake -B build && cmake --build build && ./build/LaX4
```

# About Artificial Intelligence usage
Yes, I used, but not to write the code, generally I used to documentation, to good practices about architecture, some times to creative leisure. But never to rent my knowledge and reasoning, the only times I do that is when I have the problem, and for hours I couldn't resolve, and I let the AI help me, except by it, I always try to not use to write, create or think for me to create the code. Now I'm using AdGuard DNS to block my access to AIs and avoid the use and improve my own capacity of search for resources and solve problems from scratch (or almost).

# Checkpoints by Version
v1.1:
![v1.1](assets/checkpoints/v1.1.png)

---

v1.2:
![v1.2](assets/checkpoints/v1.2.png)

---

v1.3:
![v1.3](assets/checkpoints/v1.3.png)

---

v1.4:
![v1.4](assets/checkpoints/v1.4.png)

---

v1.4.1 (Not Released):
![v1.4.1](assets/checkpoints/v1.4.1.png)

---

v1.5:
![v1.5](assets/checkpoints/v1.5.png)

---

v1.6:
![v1.6](assets/checkpoints/v1.6.png)

---

v1.7 (All Images):
![v1.7](assets/checkpoints/v1.7.png)
![v1.7-1](assets/checkpoints/v1.7-1.png)
![v1.7-2](assets/checkpoints/v1.7-2.png)
![v1.7-3](assets/checkpoints/v1.7-3.png)
![v1.7-4](assets/checkpoints/v1.7-4.png)

