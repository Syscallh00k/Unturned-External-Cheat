# Unturned External — Game Cheat

> **Disclaimer**
> This project is intended *strictly for educational purposes only*.
> It demonstrates concepts in **reverse engineering** and **game memory manipulation**.
> **Do not** use this in multiplayer or live environments.

---

## Auto-Resolving Offsets

The cheat automatically dumps and resolves all offsets at runtime. Instead of hardcoding addresses that break on every patch, it disassembles `UnityPlayer.dll` & `GameAssembly.dll` in memory and resolves the globals it needs with Zydis, then resolves the game classes through Mono.

Symbols resolved this way:

- `physx::NpPhysics::mInstance`
- `gRendererUpdateManager`
- `SkinnedMeshRendererManager::s_Instance`
- `TypeManager::ms_Instance`
- `Object::ms_TypeToObjectSet`
- `Object::ms_IDToPointer`
- `GameObjectManager::s_Instance`

Class names are pulled from `Assembly-CSharp` at runtime too, around 40 of them. If the game updates and moves a symbol, only the PDB path needs refreshing, not the source.

---

## Preview

# Source Diagram
![Menu](img/diagram.png)

# Raycasting 
![Menu](img/more_raycasting.webp)

# More Raycasting
![Menu](img/raycast.webp)

# Weapon & Hand Chams | Video
[![Preview Video](https://img.youtube.com/vi/QET96TBrvVE/maxresdefault.jpg)](https://www.youtube.com/watch?v=QET96TBrvVE)

# Player & Zombie Chams | Video
[![Preview Video](https://img.youtube.com/vi/ynIRoeu5dUM/maxresdefault.jpg)](https://www.youtube.com/watch?v=ynIRoeu5dUM)

# External Perfect Raycasting - Engine PhysX Recreation | Video
[![Preview Video](https://img.youtube.com/vi/lOGjlpwDf6Y/maxresdefault.jpg)](https://www.youtube.com/watch?v=lOGjlpwDf6Y)

# External PSilent | Video
[![Preview Video](https://img.youtube.com/vi/DU3cgd5--DI/maxresdefault.jpg)](https://www.youtube.com/watch?v=DU3cgd5--DI)

---

## Features

### Visuals - Players

* **Full Box** — Color Slider
* **Corner Box**
* **Follow Box**
* **Filled Box**
* **Chams** — Rainbow, Blur (Through Walls), Red Glow, White (Through Walls), Soul Crystal Red, Ghost, Big Boom, Green Glass, Skeleton, Orange Holo, Toxic Waste
* **View Angles** — Color Slider
* **Bounds Expansion** — Slider
* **Distance** — Color Slider
* **Username** — Color Slider
* **Held Item** — Color Slider
* **Health Bar**
* **Max Distance** — Slider

### Visuals - Zombies

* **Full Box** — Color Slider
* **Corner Box**
* **3D Box**
* **Follow Box**
* **Filled Box**
* **Chams** — Material dropdown
* **View Angles** — Color Slider
* **Bounds Expansion** — Slider
* **Distance** — Color Slider
* **Health Bar**
* **Max Distance** — Slider

### Visuals - Animals

* **Full Box** — Color Slider
* **Corner Box**
* **Filled Box**
* **Chams** — Material dropdown
* **Distance** — Color Slider
* **Name** — Color Slider
* **Health Bar**
* **Max Distance** — Slider
* **Bounds Expansion** — Slider

### Visuals - Items

* **Name**
* **Distance**
* **Durability**
* **Amount**
* **Rarity**
* **Type**
* **Top Line** — Color Slider
* **Bottom Line** — Color Slider
* **Max Distance** — Slider
* **Type Filter** — Multi dropdown, 50 item types

### Combat

* **Memory Aimbot**
* **PSilent TP**
* **Bullet TP**
* **Target Zombies**
* **Target Line** — Color Slider
* **Target Text** — Color Slider
* **FOV Circle** — Color Slider
* **FOV Size** — Slider
* **Max Distance** — Slider

### Miscellaneous

* **No Recoil**
* **No Spread**
* **No Scope Sway**
* **Instant Hit**
* **Instant Aim**
* **High Accuracy**
* **Fast Shot**
* **No Fire Delay**
* **No Weapon Jam**
* **No Gun Restraints**
* **Super Melee**
* **Infinite Stamina** — offline only
* **Free Cam**
* **Hand Chams** — Material dropdown
* **Weapon Chams** — Material dropdown
* **Local Player Chams** — Material dropdown
* **Fov Changer** — Slider
* **Time Changer** — Slider
* **Remove Rain**
* **Remove Snow**
* **Bypass Integrity Checks**

---

## Keys

| Key | Action |
| --- | --- |
| UP | Open and close the menu |
| X button | Aimbot activation |
| F2 | Dump material list |
| F9 | Close the cheat |
| END | Close the cheat |

---

## TODO 
  For auto updating to work properly, ur going to need to change both 'unity_pdb' & 'physx_pdb' variables,
  containing a path directory to the games engine 'UnityPlayer.pdb' & 'PhysX.pdb' which is located in 'utils/disection/dumper.h' & 'utils/disection/disassembler.h'
  You can find how to obtain these pdbs from this github repo '/Syscallh00k/Unity-2022.3.62f3-PhysX-4.1'

  For fixing the games item list, you need to go to '/main.cpp' line 74, and change the path to our item list. 
  You can dump a fresh list using the script located in 'Item Data - py' within the source directory 

--- 

## Build

Requirements: Windows 10 or 11 x64, Visual Studio 2022 or MinGW with C++20, CMake 3.28 or newer, and a driver build that provides the read interface.

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Links against `d3d9`, `d3dx9`, `dwmapi`, `psapi`, `dbghelp`, and the prebuilt `libZydis.a` / `libZycore.a`.

Run as administrator. The cheat checks for elevation at startup and exits if it doesn't have it.

---

## How it works

* External process, no DLL injection
* Memory reads go through a kernel driver
* Overlay is a transparent DX9 window that follows the game window
* ImGui for rendering, Win32 and DX9 backends
* Game state is cached on background threads behind SRW locks, so rendering never blocks on memory reads
* Chams work by swapping Unity material instance IDs onto the skinned mesh renderers
* `items.txt` is generated from the game bundles by the Python scripts in `Item Data - py`

---

## Notes

* Driver communication is not included. `utils/driver/communication.h` is a stub, nothing links until you add your own.
* A few paths are hardcoded and need changing before your first build: the PDB paths in `utils/disection/dumper.h`, and the `items.txt` path in `main.cpp`.
* `-debug` uses normal API calls instead of the driver, useful for testing offline.
* `-hide` hides the console, `-s` skips startup sleeps.
* Designed for learning about memory manipulation.
