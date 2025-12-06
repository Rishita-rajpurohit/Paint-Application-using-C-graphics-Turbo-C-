Turbo C Graphics Paint Application
A comprehensive paint application developed using Turbo C with the graphics.h library, featuring multiple drawing tools and an intuitive interface.

Features:
Drawing Tools: Bar (filled rectangle), Line, Pixel, Ellipse, Freehand drawing, Rectangle
Color Selection: 15-color palette with additional white option
Brush Sizes: 6 adjustable brush sizes
User Interface: Mouse-driven interface with visual tool panels
Canvas Management: Clear screen functionality with boundary protection

Project Structure:
PAINTAPP.C - Main application source code
Uses Borland Graphics Interface (BGI)
Compatible with Turbo C++ 3.0 IDE

Installation & Usage:
Turbo C++ 3.0 IDE
BGI graphics drivers
DOSBox (for modern systems)

Setup:
Open PAINTAPP.C in Turbo C++
Ensure graphics path is set to: "C:\\Turboc3\\BGI"
Compile with Alt + F9
Run with Ctrl + F9



Interface Overview:
Tool Panel (Right Side),
Bar - Draw filled rectangles,
Line - Draw straight lines,
Pixel - Single pixel placement,
Ellipse - Draw ellipses/circles,
Freehand - Sketch with adjustable brush,
Rectangle - Draw empty rectangles,
Clear - Reset canvas,
Color Panel (Bottom),
15 color boxes + white color option,
Click to select active drawing color.
Brush Size (Bottom-Right):
Numbers 1-6 represent brush thickness
Applies to freehand and pixel tools


Controls:
Mouse Click + Drag: Draw shapes
Mouse Click: Select colors/tools
ESC Key: Exit application
Drawing Area: 516×425 pixel canvas


Technical Implementation:
Direct mouse handling using interrupt calls
Viewport management for isolated drawing area
Boundary checking to prevent drawing outside canvas
Efficient memory usage with union REGS


Educational Value
This project demonstrates:
Classic graphics programming in C
Low-level hardware interaction
User interface design principles
Event-driven programming
Coordinate system mathematics


Developer
Rishita Rajpurohit - Computer Science Student

License
This project is available for educational purposes.

Note: This application requires Turbo C++ 3.0 and BGI graphics library to compile and run successfully.

