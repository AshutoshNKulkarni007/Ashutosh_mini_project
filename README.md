# Ashutosh_mini_project# 2D Console Graphics Editor

A lightweight, interactive console-based vector graphics editor written in C. It allows you to draw and manage geometric shapes (Lines, Rectangles, Circles, and Triangles) rendered directly onto a text-based ASCII canvas.

The application uses classic computer graphics algorithms to draw clean shapes on a discrete grid, maintaining a list of shapes that can be listed, redrawn, or deleted.

---

## 🚀 Features

* **Interactive CLI Menu**: Intuitive menu interface to build, view, and inspect drawings.
* **Supported Shapes**:
  * 📏 **Line**: Plotted using **Bresenham's Line Algorithm**.
  * 🔴 **Circle**: Plotted using the **Midpoint Circle Algorithm** (Bresenham's).
  * ⬜ **Rectangle**: Drawn using wireframe boundaries.
  * 🔺 **Triangle**: Renders by connecting three coordinate vertices.
* **ASCII Canvas Grid**: Renders shapes on a $60 \times 20$ grid using `*` for plotted pixels and `_` for empty space, complete with axis coordinate guides.
* **Vector-like State Management**: Shapes are stored as structs in a list, making it easy to **List** all objects and **Delete** specific shapes dynamically.
* **Robust Input Validation**: Custom input parsing protects the program from crashing due to invalid characters or out-of-bounds inputs.

---

## 🛠️ Compilation & Running

### Prerequisites
Make sure you have GCC (or any standard C compiler) installed on your system.

### Command Line
1. Open your terminal in the project directory.
2. Compile using:
   ```bash
   gcc main.c -o main.exe -Wall -Wextra -std=c99
   ```
3. Run the compiled executable:
   ```bash
   .\main.exe
   ```

### 💻 VS Code (Recommended)
This repository includes pre-configured settings in `.vscode/`:
* Press **`F5`** (or go to **Run > Start Debugging**) to build and run the application automatically.
* The build configuration is set to always compile `main.c` regardless of which workspace file is currently active.

---

## 🎮 How to Use

When you launch the program, you will be presented with the main menu:

```text
============================================
            2D GRAPHICS EDITOR
============================================
1. Add an Object
2. Delete an Object
3. Display the Canvas
4. List All Objects
5. Clear Canvas (Delete All)
6. Exit
============================================
```

### 1. Adding Shapes
Select **`1`** to add a new shape. You can choose from:
* **Line**: Enter start $(x, y)$ and end $(x, y)$ coordinates.
* **Rectangle**: Enter the top-left $(x, y)$ coordinates, width, and height.
* **Circle**: Enter center $(x, y)$ coordinates and a radius.
* **Triangle**: Enter three coordinates corresponding to its vertices.

### 2. Rendering the Canvas
Select **`3`** to render your shapes onto the screen. The editor clears the screen buffer, draws all active shapes in sequence, and outputs the result with axes indicators.

### 3. Managing Objects
* Select **`4`** to list all currently added shapes and their coordinates.
* Select **`2`** to delete a specific shape by its list index.
* Select **`5`** to clear the entire canvas.

---

## 📂 Project Structure

```text
├── .vscode/
│   ├── launch.json  # VS Code debugger settings
│   └── tasks.json   # Build tasks configuration
├── main.c           # Core C source file containing logic and drawing algorithms
├── main.exe         # Compiled executable
└── README.md        # Documentation
```
