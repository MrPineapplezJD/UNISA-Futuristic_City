# 🌆 Futuristic City (Computer Graphics Project)

## 📖 Overview
This project was developed as part of **COS3712: Computer Graphics** at UNISA.  
It is a **real-time interactive 3D futuristic city** built using **C++ (OpenGL)** and **FreeGLUT**.  
The project was completed in two parts:

- **Part 1**: City layout, flying cars, drones, and camera controls.  
- **Part 2**: Lighting systems, shading techniques, and texture mapping.

---

## ✨ Features
- 🏙️ **City Layout**: A 5x5 grid of skyscrapers with randomized heights.
- 🚗 **Flying Cars**: Animated cars following square paths around the city.
- 🚁 **Drones**: Animated drones circling above buildings at varying heights.
- 🎮 **Camera Controls**: FPS-style free-look camera with WASD movement and mouse look.
- 🌞 **Day/Night Toggle**: Switch between sunlight and ambient night lighting (`N` key).
- 💡 **Spotlights**: Cars emit headlights and drones emit downward spotlights at night.
- 🎨 **Shading**: Flat shading for buildings, Gouraud shading for drones.
- 🖼️ **Textures**: Glass panel textures for skyscrapers, environment maps for drones.

---

## 📂 File Structure
```
futuristic-city/
│
├── 13434217 - Assessment 2.sln
├── 13434217 - Assessment 2.vcxproj
├──13434217 - Assessment 2.vcxproj.filters
├── 13434217 - Assessment 2.vcxproj.user
├── main.cpp                  # Final source code
├── stb_image.h               # Image loading library
└── README.md                 # Documentation
```

---

## 🚀 How to Run
1. Install **Visual Studio** or any IDE with OpenGL + FreeGLUT support.
2. Clone the repository:
   ```bash
   git clone https://github.com/yourusername/futuristic-city.git

---

## 🎮 Controls
- ⬆️ **Move Forward / Zoom In** → `W`
- ⬇️ **Move Backward / Zoom Out** → `S`
- ⬅️ **Strafe Left** → `A`
- ➡️ **Strafe Right** → `D`
- 🖱️ **Mouse Look** → Move mouse to control pitch and yaw
- 🚗 **Toggle Car Movement** → `C`
- 🚁 **Toggle Drones** → `1`, `2`, `3`, `4` (each drone individually)
- 🌞 **Toggle Day/Night Lighting** → `N`
- ❌ **Exit Program** → `ESC`

---

## 🛠️ Technologies Used
* C++
* OpenGL
* FreeGLUT
* stb_image.h for texture loading

---

## 🎓 Learning Outcomes
* Built a multi-part graphics project with increasing complexity.
* Practiced transformations, projections, and object animations.
* Implemented real-time camera controls.
* Applied lighting, shading, and texture mapping for realism.

---

## 👨‍💻 Author
Developed by Emmanuel Joshua Deoduth  
