
# File

The `File` class represents an individual file inside a CPPMake project.

It tells CPPMake what to do with a file, what the resulting output should be called, and which additional flags, libraries, or directories should be used when building it.

In short, **a `File` describes what you want to build, while `project` takes care of building it.**

## Getting Started

Creating a `File` is straightforward:

```cpp
File main("./src/main.cpp", "main", File::FileType::Executable);
```

The constructor takes three arguments:

```cpp
File(std::filesystem::path inputPath, std::string outputName, FileType fType);
```

| Parameter | Description |
|---|---|
| `inputPath` | Path to the source file. |
| `outputName` | Name of the resulting build artifact. |
| `fType` | Determines what kind of file CPPMake should produce. |

## File Types

Every `File` needs a type. This determines how CPPMake handles it during the build process.

### Executable

```cpp
File main("main.cpp", "main", File::FileType::Executable);
```

Compiles the source into an executable.

The resulting binary is placed in the `build/bin` directory.

### Object

```cpp
File object("math.cpp", "math.o", File::FileType::Object);
```

Compiles the source file into an object file using the `-c` flag.

The resulting object file is placed in the `build/obj` directory.

### Header

```cpp
File header("include/math.hpp", "math.hpp", File::FileType::Header);
```

Represents a header file.

Header files are not compiled or linked. They are intended to be handled by CPPMake's installation and preinstallation processes.

**Note:** If you want to make a header available during compilation, use `addIncludeDirectory()` instead.

### Sharedlib

```cpp
File library("library.cpp", "mylibrary.so", File::FileType::Sharedlib);
```

Builds a shared library.

CPPMake automatically adds position-independent code compilation (`-fPIC`) and the shared linking flag (`-shared`) to the build process.

The resulting shared library is placed in the `build/lib` directory.

## Adding Flags

You can add compiler flags to individual files using `addFlag()`.

```cpp
main.addFlag("-D", "MY_DEFINE");
main.addFlag("-std", "c++26");
main.addFlag("-I", "include");
```

The function accepts a variadic number of arguments:

```cpp
template<class... t>
void addFlag(const std::string& job, t&&... args);
```

The first argument identifies the compiler flag, while the remaining arguments are passed as its values.

**Important:** Flags must exist in your compiler configuration. If CPPMake cannot find the requested flag, it will throw an exception.

## Adding Flags By Job

Sometimes you don't want to refer to compiler flags directly.

For that purpose, CPPMake provides `addFlagByJob()`.

```cpp
main.addFlagByJob("define", "MY_DEFINE");
```

Instead of passing the actual compiler flag (such as `-D`), you pass a job name defined in your compiler configuration.

This allows compiler configurations to define reusable operations without requiring users to remember the underlying flags.

```cpp
template<class... t>
void addFlagByJob(const std::string& job, t&&... args);
```

**Important:** Both the job and its associated flag must exist in the compiler configuration. Otherwise, an exception will be thrown.

## Libraries and Directories

The `File` class provides three convenience functions for commonly used compiler options.

These functions internally use `addFlagByJob()`, meaning their corresponding jobs must exist in your compiler configuration.

### `addLibrary()`

```cpp
void addLibrary(const std::string& library);
```

Adds a library to the file.

This corresponds to the classic `-l` compiler option.

```cpp
main.addLibrary("fmt");
main.addLibrary("boost_filesystem");
```

For example, adding `fmt` results in the equivalent of:

```bash
-lfmt
```

### `addLibraryDirectory()`

```cpp
void addLibraryDirectory(const std::filesystem::path& library);
```

Adds a directory where the linker should search for libraries.

This corresponds to the `-L` compiler option.

```cpp
main.addLibraryDirectory("./lib");
```

Equivalent to:

```bash
-L./lib
```

### `addIncludeDirectory()`

```cpp
void addIncludeDirectory(const std::filesystem::path& path);
```

Adds an include directory for header files.

This corresponds to the `-I` compiler option.

```cpp
main.addIncludeDirectory("./include");
```

Equivalent to:

```bash
-I./include
```

### Configuration Requirements

For the three convenience functions to work, your compiler configuration must define the following jobs:

- `library`
- `libraryDir`
- `includeDir`

If any of these jobs are missing, CPPMake will throw an exception.

## Complete Example

Let's put everything together:

```cpp
#include <cppmake.hpp>

int main() {
    // Configure your compiler here.

    project helloWorld;

    File main("./src/main.cpp", "main", File::FileType::Executable);

    main.addFlag("-I", "include");
    main.addFlag("-std", "c++26");

    helloWorld.addFile(main);
    helloWorld.build();
}
```

For this example, CPPMake would perform the equivalent of the following commands:

```bash
clang++ -Iinclude -std=c++26 -o ./build/obj/main.o -c ./src/main.cpp

clang++ ./build/obj/main.o -o ./build/bin/main
```

The exact commands depend on your compiler configuration and the files registered with the project.

## API Reference

| Function | Description |
|---|---|
| `File(path, name, type)` | Creates a file entry. |
| `addFlag(job, args...)` | Adds a compiler flag directly. |
| `addFlagByJob(job, args...)` | Adds a flag through a configured job. |
| `addLibrary(library)` | Adds a library to link against. |
| `addLibraryDirectory(path)` | Adds a library search directory. |
| `addIncludeDirectory(path)` | Adds an include directory. |

## A Small Note About Operators

The `File` class also implements `operator==` and `operator!=`.

These operators were originally intended for CPPMake's incremental build cache system.

Since the cache system is currently removed, these operators aren't part of the intended user-facing API and can be ignored.
