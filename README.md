
# CPPMake
### A C++ API inspired by CMake, where you write your build configuration directly in C++.

## What is CPPMake?

Ever wanted to describe your build process directly in C++ instead of writing a separate build configuration language?

That's the idea behind CPPMake!

CPPMake is a small C++ build system that allows you to define projects, configure files, manage dependencies and build your applications using a C++ API.

Instead of writing a separate build script, you interact with CPPMake directly through C++.

The goal is simple:

**Describe what you want to build, and let CPPMake handle the build process.**

## Getting Started

Want to see what using CPPMake actually looks like?

Here's a small example:

```cpp
#include <cppmake.hpp>

int main() {
    project helloWorld;

    File main("./src/main.cpp", "helloWorld", File::FileType::Executable);

    helloWorld.addFile(main);
    helloWorld.build();
}
```

That's the general idea!

You create a project, add the files you want to build, and call `build()`.

Compiler configurations allow CPPMake to work with different compiler setups without having to hardcode compiler-specific flags into your project.

## Documentation

Want to learn how to use the API?

Head over to the `docs` directory.

I'd recommend starting with `maindocs.txt` and following the documentation from there.

The API is intentionally small, and getting familiar with it shouldn't take more than 10 minutes.

There are also examples and explanations to help you understand how everything fits together.

## A Small Warning

CPPMake is still a young project, but it's usable!

For now, I'd recommend using it for **small projects and personal projects**. It might not be ready to handle larger and more complex projects just yet.

There may still be bugs, missing features and occasional breaking changes as development continues.

If you encounter a bug, please report it in the GitHub Issues tab. Feedback is always appreciated!

CPPMake is provided without warranty under the terms of the GNU General Public License v3.0.

## Want to Contribute?

Contributions are welcome!

CPPMake is still in its early stages, which means there is plenty of room for improvements, new features, refactoring and ideas.

You don't necessarily need to pick an issue to contribute. If you see something that could be improved, feel free to work on it.

There is just one small request:

Whenever you contribute, document your changes in:

`./docs/changes.txt`

Write down what you changed and, preferably, how it works.

This makes reviewing contributions considerably easier and helps keep track of how the project evolves.

Before contributing, please take some time to read the documentation in the `docs` directory. It'll help you understand how CPPMake works and make contributing much easier.

And who knows? Maybe you'll come up with an idea I haven't thought of yet!

## License

CPPMake is licensed under the **GNU General Public License v3.0 (GPL-3.0)**.

You are free to use, modify and distribute the project under the terms of this license.

As always, the software comes without warranty, as described in the GNU General Public License.

---

Thanks for taking a look at CPPMake!

Whether you're here to use it, experiment with it, report bugs or contribute something new, you're welcome.
