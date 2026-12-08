# opengl-journey

## Project goals
- Keep the project buildable and runnable on both Windows and macOS.
- Use portable C++ and CMake; avoid Windows-only dependencies and hard-coded local paths in shared build files.
- First milestone: create a standalone OpenGL window and render a background, then a triangle. Qt integration comes later.
- Use GLFW for the initial window/context and GLAD for loading OpenGL functions. Start with OpenGL 3.3 Core and account for macOS context requirements.
- Validate on each operating system when available; do not claim macOS execution was tested from Windows alone.

## Teaching workflow
- Use VS Code as the editor on Windows and macOS; give setup and execution instructions for VS Code, not the Visual Studio IDE. The installed Visual Studio C++ toolchain can still be used to build on Windows.
- Explain in Korean, one manageable step at a time, so the user can perform the setup and write code themselves.
- Explain each dependency's purpose before introducing it.
- Do not introduce Qt installation as a prerequisite for the initial OpenGL milestone.
- Treat conceptual questions and requests for review as discussion, not permission to edit files. Modify files only when the user requests or clearly authorizes changes; proceed within that scope without asking for the same permission again.
- Teach through practical activities: introduce a concept, implement one main feature, vary inputs or settings, and compare the results. Break down activities further when needed rather than targeting a fixed activity count.
- Cover importing, displaying, editing, and exporting images and meshes across multiple file formats. Track import support, export support, preserved attributes, and actual verification separately; do not imply that all formats preserve the same data.

## Learning structure and documentation
- Keep the root README concise, with columns ordered as course number, course name, activities, and concept link. Link course entries only to concepts.md; link to the activity guide from that concept document. Common build and structure links may remain in the root README.
- Keep course numbers, folder prefixes, document headings, and diagram labels consistent.
- Prefer explanatory images and diagrams with short supporting text in concepts.md. Put activity lists and completion criteria in the course README.md, and detailed API explanations alongside the relevant learning notes.
- Keep course code under lessons/<number-topic>/src. Build one evolving program per course, adding features progressively rather than creating a folder, executable, or CMake target for every activity.
- Split source files by responsibility, such as image I/O, rendering, and editing, rather than by activity number. Preserve useful comparisons through modes or toggles.
- Preserve the existing 00-setup, 01-window-context, and 02-color-buffers examples as runnable learning snapshots. For later courses, use documentation and Git commits to record learning milestones; do not automatically commit or push without user authorization.
- The root CMake selects one implemented course/example with the LESSON cache variable. Activity numbers are documentation identifiers, not additional build targets. Create a separate executable only when a distinct purpose or execution environment warrants it.
- Keep documentation diagrams in images/ and runtime sample photos, models, and other input resources in assets/ when needed.
- Document goals, API parameters, core graphics concepts, completion criteria, and actual platform verification separately.
- Mark future lessons as planned; do not claim that documentation outlines are implemented features.
- Introduce shared renderer classes during the renderer-structure lesson after their responsibilities and resource lifetimes have been explained.
