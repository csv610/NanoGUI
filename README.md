# NanoGUI (Port)

> **Note**: This repository is a port of the original [NanoGUI](https://github.com/wjakob/nanogui) library by Wenzel Jakob. It has been modified for specific project requirements while maintaining the core functionality and design principles of the original software.

<p align="center">
  <img src="https://raw.githubusercontent.com/wjakob/nanogui/master/include/nanogui/resources/logo.png" alt="NanoGUI Logo" width="200"/>
</p>

<p align="center">
  <a href="https://github.com/wjakob/nanogui/actions">
    <img src="https://img.shields.io/github/actions/status/wjakob/nanogui/main" alt="CI Status"/>
  </a>
  <a href="https://github.com/wjakob/nanogui/releases">
    <img src="https://img.shields.io/github/v/release/wjakob/nanogui" alt="Latest Release"/>
  </a>
  <a href="https://opensource.org/licenses/BSD-2-Clause">
    <img src="https://img.shields.io/github/license/wjakob/nanogui" alt="License"/>
  </a>
  <a href="https://cmake.org/cmake/help/latest/command/cmake.html">
    <img src="https://img.shields.io/badge/C++-20-blue" alt="C++ Standard"/>
  </a>
</p>

---

## Overview

NanoGUI is a minimalistic cross-platform GUI library for OpenGL applications written in C++20. It provides a modern, type-safe interface while maintaining compatibility with existing OpenGL codebases.

### Key Features

- **Minimal Dependencies**: Only requires GLFW, Eigen, and NanoVG
- **Modern C++20**: Uses latest C++ features including concepts, ranges, and coroutines
- **Flexible Layout System**: Box, Grid, and Flex layouts with automatic sizing
- **Built-in Theming**: Customizable visual appearance via Theme class
- **Serialization**: Save/load UI state to JSON
- **Cross-Platform**: Windows, macOS, and Linux support

---

## NanoGUI vs Dear ImGui

| Aspect | NanoGUI | Dear ImGui |
|--------|---------|------------|
| **Stars** | ~4,900 | ~73,000 |
| **Development** | Maintenance only | Very active |
| **License** | GPL v3 | MIT |
| **Paradigm** | Retained mode | Immediate mode |
| **Rendering** | NanoVG (OpenGL) | Custom backends |

### When to Use NanoGUI

- Standalone application GUIs
- Projects requiring saved UI state
- Traditional retained-mode widget model
- Built-in layout system (Box, Grid, Flex)
- Python bindings needed

### When to Use Dear ImGui

- Game tools and editors
- In-game UI
- Rapid prototyping
- Maximum extensibility
- Active maintenance required

**Note**: Dear ImGui is the industry standard for game development tooling (used by Unity, Godot, Unreal). NanoGUI is a traditional retained-mode widget library better suited for standalone applications.

---

## Requirements

| Component | Minimum Version |
|-----------|-----------------|
| C++ Compiler | C++20 compatible |
| CMake | 3.15+ |
| GLFW | 3.3+ |
| Eigen | 3.4+ |
| NanoVG | Latest |

### Platform-Specific Requirements

#### macOS
- Xcode Command Line Tools
- Homebrew (for dependencies)

#### Linux
- X11 development libraries
- OpenGL development libraries

#### Windows
- Visual Studio 2019+ or MinGW-w64

---

## Quick Start

### Clone and Build

```bash
git clone https://github.com/wjakob/nanogui.git
cd nanogui
mkdir build && cd build

# Configure with system Eigen (recommended)
cmake .. -DCMAKE_CXX_STANDARD=20 \
         -DEigen3_DIR=/opt/homebrew/share/eigen3/cmake \
         -DNANOGUI_BUILD_EXAMPLE=ON

# Build
make -j$(nproc)

# Run example
./example1
```

### Using System Eigen (Recommended)

```bash
# macOS
cmake .. -DEigen3_DIR=/opt/homebrew/share/eigen3/cmake

# Linux
cmake .. -DEigen3_DIR=/usr/share/eigen3/cmake
```

---

## Project Structure

```
nanogui/
├── include/nanogui/       # Public headers
│   ├── nanogui.h         # Main include file
│   ├── screen.h          # Screen/window management
│   ├── widget.h          # Base widget class
│   ├── layout.h          # Layout system
│   ├── serializer/       # Serialization support
│   └── ...
├── src/                   # Implementation files
│   ├── screen.cpp
│   ├── widget.cpp
│   └── ...
├── external/           # External dependencies
│   ├── eigen/            # Linear algebra library
│   ├── glfw/             # Window management
│   └── nanovg/           # 2D rendering
├── tests/                # Unit tests
└── build/                # Build directory
```

---

## Usage Example

```cpp
#include <nanogui/nanogui.h>

using namespace nanogui;

int main() {
    init();

    Screen screen({1024, 768}, "My Application");

    Window window(&screen, "Controls");
    window.setPosition({50, 50});
    window.setSize({400, 500});

    // Add widgets
    Label label(&window, "Hello, World!", 24);

    Button button(&window, "Click Me");
    button.setCallback([]() {
        std::cout << "Button pressed!" << std::endl;
    });

    Slider slider(&window);
    slider.setRange(0, 100);
    slider.setCallback([](float value) {
        std::cout << "Slider: " << value << std::endl;
    });

    screen.setVisible(true);
    mainloop();
    shutdown();

    return 0;
}
```

---

## Widget Reference

### Basic Widgets
| Widget | Description |
|--------|-------------|
| `Label` | Text display |
| `Button` | Clickable button (Normal, Pushable, Toggle) |
| `CheckBox` | Binary toggle |
| `RadioButton` | Grouped selection |

### Input Widgets
| Widget | Description |
|--------|-------------|
| `TextBox` | Single-line text input |
| `TextArea` | Multi-line text input |
| `Slider` | Continuous value selector |
| `ComboBox` | Dropdown selection |
| `ColorPicker` | Color selection |
| `ColorWheel` | Hue/saturation picker |

### Container Widgets
| Widget | Description |
|--------|-------------|
| `Window` | Floating window |
| `Panel` | Basic container |
| `GroupBox` | Box with label |
| `StackedWidget` | Tabbed pages |
| `ScrollPanel` | Scrollable content |
| `TabWidget` | Tabbed navigation |

---

## Layout System

### BoxLayout
```cpp
BoxLayout* layout = new BoxLayout(
    Orientation::Horizontal,  // or Vertical
    Alignment::Middle,        // alignment
    10,                       // spacing
    5                         // margin
);
```

### GridLayout
```cpp
GridLayout* layout = new GridLayout(
    Orientation::Horizontal,
    3,                        // columns
    Alignment::Fill,
    5,                        // spacing
    5                         // margin
);
```

---

## Theming

```cpp
Theme* theme = new Theme();
theme->mStandardFontSize = 16;
theme->mButtonFontSize = 20;
theme->mWindowFill = Color(45, 50, 55, 230);
theme->mAccentColor = Color(100, 180, 255, 255);

window->setTheme(theme);
```

---

## Serialization

### Save UI State
```cpp
Serializer serializer;
serializer.save("settings.json", screen);
```

### Load UI State
```cpp
Serializer serializer;
serializer.load("settings.json", screen);
```

---

## Build Options

| Option | Default | Description |
|--------|---------|-------------|
| `CMAKE_CXX_STANDARD` | 20 | C++ standard version |
| `NANOGUI_BUILD_EXAMPLE` | ON | Build example applications |
| `NANOGUI_BUILD_PYTHON` | OFF | Build Python bindings |
| `NANOGUI_USE_GLAD` | OFF | Use GLAD for OpenGL loading |
| `BUILD_SHARED_LIBS` | ON | Build as shared library |

---

## Testing

```bash
# Configure with tests
cmake .. -DNANOGUI_BUILD_TESTS=ON

# Run tests
ctest
```

### Test Coverage
- Layout system tests
- Widget property tests
- Color operations tests
- Serialization tests
- Theme configuration tests
- Event handling tests

---

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add/update tests
5. Submit a pull request

### Code Style
- Follow existing code conventions
- Use `clang-format` for formatting
- Write descriptive commit messages
- Include documentation for new features

## Credits and Contributions

This project is built upon the incredible work of the original NanoGUI contributors.

*   **Original Author**: [Wenzel Jakob](https://github.com/wjakob)
*   **Original Repository**: [wjakob/nanogui](https://github.com/wjakob/nanogui)
*   **Port & Maintenance**: This version includes various fixes (e.g., build system corrections) and updates (e.g., C++20 support, dependency updates) to ensure compatibility with modern environments.

We would like to thank all the contributors of the original project, as well as the authors of the integrated libraries (GLFW, NanoVG, Eigen, and pybind11).

---

## License

NanoGUI is licensed under the BSD 2-Clause license. See `LICENSE` for details.

---

## Acknowledgments

- [Eigen](https://eigen.tuxfamily.org/) - Linear algebra library
- [GLFW](https://www.glfw.org/) - Window management
- [NanoVG](https://github.com/memononen/nanovg) - 2D rendering

---

## Support

- [Issue Tracker](https://github.com/wjakob/nanogui/issues)
- [Documentation](UserGuide.md)
- [Examples](src/example1.cpp)

---

*Built with C++20 and System Eigen3*