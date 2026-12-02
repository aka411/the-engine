# TheEngine - A Lightweight Cross platform Engine

[![Windows Build](https://github.com/aka411/the-engine/actions/workflows/windows-build.yml/badge.svg)](https://github.com/aka411/the-engine/actions/workflows/windows-build.yml)
[![Linux Build](https://github.com/aka411/the-engine/actions/workflows/linux-build.yml/badge.svg)](https://github.com/aka411/the-engine/actions/workflows/linux-build.yml)
[![Android Build](https://github.com/aka411/the-engine/actions/workflows/android-build.yml/badge.svg)](https://github.com/aka411/the-engine/actions/workflows/android-build.yml)

TheEngine is a lightweight, modular rendering framework and unified platform abstraction layer currently in active development.

> **Note:** *TheEngine* is a working title, despite the name this is a low-level framework rather than a game engine.

## Project Goals & Architecture

I started this project as a personal, cross-platform rendering system for my experiments and side projects.
Keeping it a framework gives me direct, low-level access to the rendering API, and 
as a solo developer, it keeps the scope realistic. While there is an abstraction layer over Vulkan,
it acts more as a management layer to handle boilerplate and speed up development.



## Minimum Requirements

* **Vulkan:** Version 1.3 support required
* **Operating Systems:** 
  * **Windows**
  * **Linux**
  * **Android** (Minimum API level 26 and Vulkan 1.3 support)
  
* **Build System:** CMake (Minimum version 3.31.6)
* **Compiler:** C++ 20 compliant compiler

> **Note:** Vulkan 1.3 is a strict runtime requirement.
Compilation does not require Vulkan hardware/driver support on the host machine,
but running the application requires a Vulkan 1.3 capable device.