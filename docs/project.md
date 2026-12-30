# Project

The `project` class is the core of CPPMake.

It provides a simple interface for defining and managing a project. You can register the files that belong to your project and let CPPMake handle the rest.

Rather than manually managing the build process, you simply describe your project and call `build()`.

## Getting Started

Creating a project is straightforward:

    project myProject;

Once created, you can start adding files to it.

## Adding Files

A project can contain multiple files. Use `addFile()` to register them:

    project myProject;

    File main("main.cpp", "myProgram", File::FileType::Executable);
    File library("library.cpp", "mylibrary.so", File::FileType::Sharedlib);

    myProject.addFile(main);
    myProject.addFile(library);

Each file registered with the project becomes part of its build configuration.

## Building

Once all the necessary files have been added, building the project is as simple as calling:

    myProject.build();

CPPMake takes care of processing the registered files and producing the resulting build artifacts.

You don't need to manually manage the individual compilation steps.

## Preinstallation

CPPMake also provides a `preinstall()` function:

    myProject.preinstall();

This prepares the project's artifacts for installation.

It is separate from the build process, allowing you to build your project and prepare its installation when needed.

## API Reference

| Function | Description |
|---|---|
| `project()` | Creates a new project. |
| `addFile(const File&)` | Registers a file in the project. |
| `build()` | Builds the project. |
| `preinstall()` | Prepares project artifacts for installation. |

## Complete Example

    #include "project.h"
    #include "filetypes/universalfile.h"

    int main() {
        project myProject;

        File main("main.cpp", "myProgram", File::FileType::Executable);
        File library("library.cpp", "mylibrary.so", File::FileType::Sharedlib);

        myProject.addFile(main);
        myProject.addFile(library);

        myProject.build();
        myProject.preinstall();
    }

## Philosophy

The idea behind `project` is simple:

**Describe what your project contains, then let CPPMake handle building it.**

The project class acts as the entry point to CPPMake's build system, keeping project management straightforward and hiding the complexity of the underlying build process.