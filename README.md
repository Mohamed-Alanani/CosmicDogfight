# 🚀 Cosmic Dogfight

**Cosmic Dogfight** is a fast-paced, 1v1 local multiplayer 2D space shooter built entirely in **C++** using the modern **Allegro 5** game programming library. 

This project was developed as a Game Development course final project to demonstrate proficiency in engine programming, sprite manipulation, collision math, and input handling.

## 🎮 Gameplay
Two players battle head-to-head in a single-screen arena. The game features an asymmetrical "Mixed Input" control scheme, where Player 1 pilots their ship using a keyboard while Player 2 uses the mouse. 

### Controls
*   **Player 1 (Green Laser):**
    *   **Move:** `W` `A` `S` `D`
    *   **Fire:** `SPACEBAR`
*   **Player 2 (Red Laser):**
    *   **Move:** `Mouse Movement`
    *   **Fire:** `Left Mouse Click`

## ⚙️ Technical Features
This project implements several core game development mechanics from scratch:
*   **Asymmetrical Input Handling:** Simultaneously polls discrete keyboard events and continuous mouse axes to control independent entities.
*   **Sprite Manipulation & Animation:** Dynamically scales high-resolution images, uses radians-based rotation for ship orientation, and slices sprite sheets in real-time to create animated engine flames.
*   **Collision Detection:** Utilizes Axis-Aligned Bounding Box (AABB) math for accurate laser-to-ship hit registration.
*   **Procedural Graphics:** Renders a continuously scrolling starfield background using Allegro's drawing primitives based on randomized speed and depth values.
*   **Audio Engine:** Integrates Allegro's audio codec add-ons for asynchronous laser and explosion sound effects.

## 🛠️ Built With
*[C++](https://isocpp.org/) - Core programming language
*   [Allegro 5](https://liballeg.org/) - Game engine/graphics library
*   **Visual Studio 2022** - IDE & Compiler

## 🚀 Getting Started (To Build and Run)
To compile and run this project locally on your machine:
1. Clone this repository to your local machine.
2. Open the `CosmicDogfight.sln` file in **Visual Studio 2022**.
3. Ensure the **Allegro 5** library is installed via the NuGet Package Manager (`Project -> Manage NuGet Packages`).
4. Ensure the Allegro Add-ons (Image, Primitives, Font, TTF, Audio, Acodec) are enabled in the project properties.
5. Make sure the `assets` folder is in the same directory as the source code.
6. Press `F5` (or click **Local Windows Debugger**) to build and run the game!

## 🎨 Credits
*   **Game Assets:** Spaceship sprites and explosion sheets sourced from [OpenGameArt.org](https://opengameart.org/).
*   **Developer:** [Your Name / Team Names Here]
