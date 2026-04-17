# Roguelike
A tech demo focused on building and testing a robust Entity Component System (ECS) architecture in C++. 
The project uses SFML for window management, sprite handling, and OpenGL integration. 
Tested on Linux and Windows.

## Features:
- Custom performant ECS implementation: uses sparse vectors for constant time component lookup and lower memory usage than a traditional sparse set.
- Multithreaded field-of-view (FOV) algorithm: Entities are only visible within line-of-sight. Vision blocking is controlled via a component property. Previously explored tiles remain visible, but do not update enemy positions unless currently observed.
- Texture atlas: All the entity textures are batched into a single texture, eliminating texture swaps and improving rendering performance. This supports animated entities (e.g., braziers in the main menu).
- CRT-inspired shader: The main render texture has a scanline effect, screen curvature and chromatic aberration applied.
- Enemy AI: Pathfinding is implemented using A* combined with an "Energy" system, where slower entities take actions less often than faster ones.
- Proper deterministic SAVE/LOAD system: The game saves the current RNG state and restores it on load, mitigating save-scumming.
- Multithreaded procedural dungeon level generation.
## Controls:
- Use the mouse in the main menu
- WASD to move/attack in straight directions, QEZC for diagonals.
- Arrow keys to pan view, mouse scroll to zoom.
- 'X' to return to the menu
- Console contains logs of player/enemy health states.

<img width="765" height="660" alt="image" src="https://github.com/user-attachments/assets/6e651baf-0bf2-4307-9c5f-c62bdd08d329" />

## Building
The provided CMakeLists.txt automatically downloads dependencies and configures the project.

Tested on:
*Windows 10
*Linux (Manjaro)
## Notes
* SFML requires use of an older OpenGL version; upgrading would require rewriting the rendering pipeline.
* A UI system was planned but ultimately removed due to conflicts with the CRT shader distortion.
* The player character is represented by a '@' symbol - in reference to the original Rogue.
* The project name originated as a placeholder (“Title”) and stuck.
