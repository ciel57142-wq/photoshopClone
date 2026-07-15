# PhotoClone

A minimal Photoshop-style editor built with C++20 and Qt 6. The twist:
AI assists with **granular, per-selection operations** (segment, inpaint,
upscale, etc.) rather than generating whole images — and you pick which
**model** runs each operation. Both **local** and **remote** inference are
supported behind one abstraction.

This is a working scaffold: layers, a brush, rubber-band selection,
open/save, and the full AI pipeline wired end-to-end. The two providers
currently apply visible placeholder effects (grayscale for Local, sepia for
Remote) so you can watch a selection flow through `AITask -> provider ->
new layer`. Swap those stubs for real inference when ready.

## What works right now
- Multi-layer document with compositing
- Brush tool (color + size)
- Rectangular selection (marquee)
- AI panel: pick a model, run an op on the current selection, result lands
  non-destructively on a new layer
- Model dropdown merges models from **all** providers (Local + Remote)
- Open an image / Save the flattened result as PNG

## Prerequisites

Install Qt 6 and a C++ compiler + CMake.

- **Windows:** Qt online installer (select Qt 6.x + MSVC or MinGW) and CMake.
  Easiest: open the folder in **Qt Creator** and press Run.
- **macOS:** `brew install qt cmake`
- **Linux (Debian/Ubuntu):**
  `sudo apt install qt6-base-dev cmake build-essential`

## Build

```bash
mkdir build && cd build
# Point CMAKE_PREFIX_PATH at your Qt if CMake can't find it, e.g.:
#   -DCMAKE_PREFIX_PATH=$HOME/Qt/6.7.0/gcc_64      (Linux)
#   -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt        (macOS, Apple Silicon)
#   -DCMAKE_PREFIX_PATH=C:/Qt/6.7.0/msvc2019_64     (Windows)
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build . --config Release
```

Run the produced `photoclone` (or `photoclone.exe`) binary.

## Project layout

```
src/
  core/    Document, Layer, Command (undo interface)
  ai/      AIProvider abstraction, AITask, LocalProvider, RemoteProvider, ModelRegistry
  ui/      MainWindow, CanvasWidget, LayerPanel, AIPanel
```

## Where to take it next
1. **Undo/redo** — wrap each edit in a `Command`, push onto a `QUndoStack`.
2. **Real local inference** — link ONNX Runtime in `LocalProvider`, load SAM
   for segmentation / Real-ESRGAN for upscale.
3. **Real remote inference** — in `RemoteProvider::run`, POST the region +
   mask + params to your endpoint with `QNetworkAccessManager`, decode the
   returned image.
4. **Freeform/lasso selection + masks** — feed `AITask::mask` for inpaint.
5. **More tools** — eraser, clone stamp, gradient.

## License
Do whatever you like with it.
