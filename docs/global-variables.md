
# globalVariables

`globalVariables` is CPPMake's global configuration manager.

For now, its main responsibility is storing the default compiler configuration used by CPPMake.

You don't need to create an instance of anything. CPPMake already provides a global instance called `globalVariables`.

## Setting the Default Compiler

Before building your project, you need to tell CPPMake which compiler configuration to use.

There are two ways to do this.

### 1. Load a Compiler Configuration From a JSON File

```cpp
globalVariables.setDefaultCompiler("./compiler/clangxx.json");
```

This loads the compiler configuration from the specified JSON file.

You can create your own compiler configurations, as explained in the compiler configuration documentation.

### 2. Provide an Existing Compiler Object

If you already have a compiler object loaded, you can pass it directly:

```cpp
compilerClassBackend::compilerBase compiler;

compiler.loadConfig("./compiler/clangxx.json");

globalVariables.setDefaultCompiler(compiler);
```

This is useful when you want to configure the compiler yourself before giving it to CPPMake.

## Important Notes

There are a few things worth knowing about `globalVariables`.

**You can only set the default compiler once.**

Attempting to set another compiler after one has already been assigned will throw a `std::runtime_error`.

This is intentional: CPPMake currently expects one default compiler configuration to be available globally.

**Set the compiler before using CPPMake.**

If you attempt to use the compiler configuration before setting it, CPPMake will throw a `std::runtime_error`.

## Complete Example

```cpp
#include <cppmake.hpp>

int main() {
    // Configure the default compiler
    globalVariables.setDefaultCompiler("./compiler/clangxx.json");

    // Create a project
    project helloWorld;

    // Create and register a file
    File main("./src/main.cpp", "helloWorld",
              File::FileType::Executable);

    helloWorld.addFile(main);

    // Build!
    helloWorld.build();
}
```

## API Reference

| Function | Description |
|---|---|
| `setDefaultCompiler(path)` | Loads and sets the default compiler from a JSON configuration. |
| `setDefaultCompiler(compiler)` | Sets the default compiler using an existing compiler object. |

---

**That's it!**

`globalVariables` is intentionally simple. Set your default compiler once, and CPPMake can use that configuration throughout the build process.
