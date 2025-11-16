# Building the Project

## Prerequisites

### Required

- **CMake 3.22+**: Build system generator
- **C++17 Compiler**: 
  - Windows: MSVC 2019 or later
  - macOS: Clang 8+ (Xcode 10+)
  - Linux: GCC 8+ or Clang 8+

### Optional

- **JUCE Framework**: For full functionality
  - Can be added as git submodule
  - Or set `JUCE_DIR` environment variable

## Build Steps

### Windows (Visual Studio)

```powershell
# Create build directory
mkdir build
cd build

# Generate Visual Studio solution
cmake .. -G "Visual Studio 17 2022" -A x64

# Build Release configuration
cmake --build . --config Release

# Or open in Visual Studio
start DAWProject.sln
```

### macOS (Xcode)

```bash
mkdir build
cd build
cmake .. -G Xcode
cmake --build . --config Release
# Or open in Xcode
open DAWProject.xcodeproj
```

### Linux (Make)

```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## CMake Options

- `CMAKE_BUILD_TYPE`: Debug, Release, RelWithDebInfo, MinSizeRel
- `CMAKE_CXX_STANDARD`: C++ standard (default: 17)
- `BUILD_TESTING`: Enable tests (default: ON)

## Troubleshooting

### JUCE Not Found

If JUCE is not found:

1. Add JUCE as submodule:
   ```bash
   git submodule add https://github.com/juce-framework/JUCE.git JUCE
   ```

2. Or set environment variable:
   ```bash
   export JUCE_DIR=/path/to/JUCE
   ```

3. Or uncomment JUCE setup in root CMakeLists.txt

### Compiler Warnings as Errors

The project treats warnings as errors. To temporarily disable:

```bash
cmake .. -DCMAKE_CXX_FLAGS="-Wno-error"
```

But this is **not recommended** - fix the warnings instead!

