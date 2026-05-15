# NanoGUI User Guide

## Table of Contents
1. [Introduction](#introduction)
2. [Installation](#installation)
3. [Your First Application](#your-first-application)
4. [Core Concepts](#core-concepts)
5. [Widgets Reference](#widgets-reference)
6. [Layouts](#layouts)
7. [Theming](#theming)
8. [Serialization](#serialization)
9. [Advanced Topics](#advanced-topics)

---

## Introduction

NanoGUI is a minimalistic GUI library for OpenGL applications. It provides a simple, lightweight interface for creating modern user interfaces while maintaining compatibility with legacy OpenGL code.

### Features
- Minimal dependencies (GLFW, Eigen, NanoVG)
- Modern C++ interface with RAII semantics
- Flexible layout system
- Built-in theming support
- Serialization support for saving/loading UI state

---

## Installation

### Prerequisites
- C++20 compatible compiler
- CMake 3.15+
- GLFW3
- Eigen3
- NanoVG

### Build from Source
```bash
mkdir build && cd build
cmake .. -DCMAKE_CXX_STANDARD=20 -DEigen3_DIR=/path/to/eigen3/cmake
make
```

### System Eigen Configuration
```bash
cmake .. -DEigen3_DIR=/opt/homebrew/share/eigen3/cmake
```

---

## Your First Application

```cpp
#include <nanogui/nanogui.h>
#include <iostream>

using namespace nanogui;

int main() {
    // Initialize NanoGUI (creates GLFW window implicitly)
    init();

    // Create a screen with OpenGL context
    Screen screen({800, 600}, "Hello World");

    // Create a window
    Window window(&screen, "My Window");
    window.setPosition({100, 100});
    window.setSize({400, 300});

    // Add a label to the window
    Label label(&window, "Hello, NanoGUI!", 20);

    // Add a button
    Button button(&window, "Click Me");
    button.setPosition({150, 50});
    button.setSize({100, 30});
    button.setCallback([]() {
        std::cout << "Button clicked!" << std::endl;
    });

    // Main loop
    screen.setVisible(true);
    mainloop();

    // Cleanup
    shutdown();
    return 0;
}
```

---

## Core Concepts

### Widget Hierarchy
Every UI element inherits from `Widget`. The hierarchy follows this pattern:
```
Screen (root)
└── Window
    ├── Label
    ├── Button
    ├── Slider
    ├── TextBox
    └── ... (other widgets)
```

### Widget Properties
- **Position**: Screen coordinates (x, y)
- **Size**: Width and height in pixels
- **Fixed Size**: Override flexible sizing
- **Min/Max Size**: Constraints for layout
- **Theme**: Visual appearance
- **Visible/Enabled**: State controls

### Event Handling
Widgets can override virtual methods to handle events:
- `bool mouseButtonEvent(const Vector2i&, int, int)` - Mouse clicks
- `bool mouseMotionEvent(const Vector2i&, const Vector2i&, int)` - Mouse movement
- `bool keyboardEvent(int, int)` - Keyboard input
- `bool focusEvent(bool)` - Focus changes

---

## Widgets Reference

### Basic Widgets

#### Label
```cpp
Label label(parent, "Text", 16);
```
- Displays text with customizable font size
- Supports automatic word wrapping

#### Button
```cpp
Button button(parent, "Click Me");
button.setCallback([]() { /* handler */ });
```
- Supports multiple button styles: Normal, Pushable, Toggle
- Custom callbacks for click events

#### CheckBox
```cpp
CheckBox checkbox(parent, "Option");
checkbox.setChecked(true);
checkbox.setCallback([](bool checked) { /* handler */ });
```

### Input Widgets

#### TextBox
```cpp
TextBox textbox(parent);
textbox.setValue("Default text");
textbox.setPlaceholder("Enter text...");
textbox.setEditable(true);
```

#### Slider
```cpp
Slider slider(parent);
slider.setRange(0, 100);
slider.setValue(50);
slider.setCallback([](float value) { /* handler */ });
```

#### ComboBox
```cpp
ComboBox combobox(parent);
combobox.setItems({"Option 1", "Option 2", "Option 3"});
combobox.setSelectedIndex(0);
combobox.setCallback([](int index) { /* handler */ });
```

### Container Widgets

#### Window
```cpp
Window window(parent, "Title");
window.setPosition({x, y});
window.setSize({w, h});
window.setModal(true);  // Modal windows block interaction with parent
```

#### Popup
```cpp
PopupButton popup(parent, "Menu");
Popup* popupWindow = popup->popup();
```

#### StackedWidget
```cpp
StackedWidget stacked(parent);
stacked.addChild(new Widget(&stacked));  // Page 0
stacked.addChild(new Widget(&stacked));  // Page 1
stacked.setSelectedIndex(0);
```

---

## Layouts

### BoxLayout
Arranges children in a single row or column.

```cpp
auto layout = new BoxLayout(Orientation::Horizontal, Alignment::Middle, 10, 5);
//                          orientation                    alignment  spacing margin
```

### GridLayout
Arranges children in a grid with specified columns.

```cpp
auto layout = new GridLayout(Orientation::Horizontal, 3, Alignment::Fill, 5, 5);
//                          orientation          columns   alignment
```

### FlexLayout
Advanced layout with per-row column counts.

```cpp
auto layout = new FlexLayout();
layout->setDefaultRowSize(30);
layout->addRow(2, {col1, col2});  // First row has 2 columns
layout->addRow(3, {col1, col2, col3});  // Second row has 3 columns
```

---

## Theming

### Custom Theme
```cpp
Theme* theme = new Theme();
theme->mStandardFontSize = 18;
theme->mButtonFontSize = 22;
theme->mButtonPadding = Vector2i(20, 10);
theme->mWindowFill = Color(40, 45, 50, 230);
theme->mWindowStroke = Color(60, 70, 80, 255);
theme->mAccentColor = Color(100, 150, 200, 255);
```

### Applying Theme
```cpp
window->setTheme(theme);  // Sets theme for window and children
```

### Theme Properties
| Property | Description |
|----------|-------------|
| `mStandardFontSize` | Default text size |
| `mButtonFontSize` | Button text size |
| `mTextBoxFontSize` | TextBox text size |
| `mButtonPadding` | Internal button padding |
| `mWindowFill` | Window background color |
| `mWindowStroke` | Window border color |
| `mAccentColor` | Highlight/selection color |

---

## Serialization

### Saving State
```cpp
Serializer serializer;
serializer.save("ui_state.json", screen);
```

### Loading State
```cpp
Serializer serializer;
serializer.load("ui_state.json", screen);
```

### Serializable Types
- Vector2i, Vector3i, Vector4i
- Matrix2i, Matrix3i, Matrix4i
- Matrix2f, Matrix3f, Matrix4f
- Color
- All widget properties

---

## Advanced Topics

### Custom Widgets
```cpp
class CustomWidget : public Widget {
public:
    CustomWidget(Widget* parent) : Widget(parent) {
        setSize({100, 100});
    }

    void draw(NVGcontext* ctx) override {
        // Custom rendering
    }

    bool mouseButtonEvent(const Vector2i& p, int button, bool down, int modifiers) override {
        // Custom event handling
        return true;
    }
};
```

### Custom Render Loop
```cpp
screen.drawAll();  // Render UI
// Render your OpenGL content here
screen.swapBuffers();
```

### Integration with Existing OpenGL
```cpp
// Before NanoGUI rendering
glUseProgram(yourProgram);
glDrawArrays(GL_TRIANGLES, 0, vertexCount);

// After NanoGUI rendering
screen.drawWidgets();
```

### Screen Callbacks
```cpp
screen.resizeCallback([](int width, int height) {
    glViewport(0, 0, width, height);
});
```

---

## Performance Tips

1. **Minimize Layout Recalculation**: Cache layout results when possible
2. **Use Fixed Sizes**: Specify fixed sizes for known dimensions
3. **Batch Operations**: Use BeginGroup/EndGroup for related updates
4. **Reduce Overdraw**: Keep widget tree shallow
5. **Event Throttling**: Limit mouse motion event frequency

---

## Troubleshooting

### Window doesn't appear
- Check if `screen.setVisible(true)` is called
- Verify `mainloop()` is running
- Ensure context is properly initialized

### Widget not responding to events
- Verify widget is enabled: `widget.setEnabled(true)`
- Check widget has proper parent hierarchy
- Ensure widget position/size is valid

### Layout issues
- Verify widget has valid parent with layout
- Check fixed size constraints
- Ensure adequate widget sizes for content

---

## API Reference

For complete API documentation, see the header files in `include/nanogui/`.

### Key Classes
- `Screen` - Main application screen
- `Window` - Floating window container
- `Widget` - Base class for all UI elements
- `Theme` - Visual appearance configuration
- `Serializer` - Save/load functionality
- `BoxLayout`, `GridLayout`, `FlexLayout` - Layout managers

---

## Examples

Example applications are provided in `src/example*.cpp`:
- `example1.cpp` - Basic controls (buttons, sliders, labels)
- `example2.cpp` - Advanced widgets (color picker, image panel)
- `example3.cpp` - Multiple windows and layouts
- `example4.cpp` - 3D rendering integration

---

*Last Updated: 2026*