
# Writing a Compiler Configuration

One of CPPMake's main goals is to avoid locking users into a single compiler.

Instead of hardcoding compiler flags into the build system, CPPMake uses JSON configuration files to describe how a compiler works and which flags are available.

This means you can create your own compiler configuration for GCC, Clang, or another compatible compiler.

You can find an example configuration in the root directory of CPPMake: `clangxx.json`.

This document explains how to create your own.

## JSON Structure

A compiler configuration consists of three main sections:

- General compiler information.
- Compiler capabilities.
- Available flags and their properties.

Let's start with a small example:

```json
{
    "compilerCommand": "clang++",
    "multipleSourceFiles": true,
    "multipleObjectFiles": true,
    "flagsAvailable": {
        "-I": {
            "args": {
                "min": 1,
                "max": 1
            },
            "argumentFormat": "attached",
            "description": "Add an include directory.",
            "job": "include",
            "stage": "preprocessor"
        }
    }
}
```

## General Configuration

These properties describe the compiler itself.

### `compilerCommand`

```json
"compilerCommand": "clang++"
```

The executable used to invoke the compiler.

For example:

- `"clang++"` for Clang.
- `"g++"` for GCC.
- `"c++"` for a system-default C++ compiler, if available.

This is the command CPPMake will use when invoking the compiler.

### `multipleSourceFiles`

```json
"multipleSourceFiles": true
```

Indicates whether the compiler supports receiving multiple source files in a single invocation.

### `multipleObjectFiles`

```json
"multipleObjectFiles": true
```

Indicates whether the compiler supports receiving multiple object files in a single invocation.

These options describe the capabilities of the configured compiler and should reflect what it actually supports.

## The `flagsAvailable` Object

This is where most of the configuration happens.

Every entry inside `flagsAvailable` represents a compiler flag that CPPMake can recognize.

For example:

```json
"-I": {
    "args": {
        "min": 1,
        "max": 1
    },
    "argumentFormat": "attached",
    "description": "Add an include directory.",
    "job": "include",
    "stage": "preprocessor"
}
```

Each flag has five properties.

### 1. `args`

```json
"args": {
    "min": 1,
    "max": 1
}
```

Defines how many arguments the flag accepts.

- `min`: Minimum number of arguments.
- `max`: Maximum number of arguments.

For example:

```json
"-Wall": {
    "args": {
        "min": 0,
        "max": 0
    }
}
```

`-Wall` doesn't require any additional arguments.

On the other hand:

```json
"-I": {
    "args": {
        "min": 1,
        "max": 1
    }
}
```

`-I` requires exactly one argument: the include directory.

### 2. `argumentFormat`

```json
"argumentFormat": "attached"
```

Determines how CPPMake formats the flag and its arguments when constructing the compiler command.

There are three formats used in the example configuration.

**`attached`**

The argument is placed directly next to the flag.

For example:

```bash
-Iinclude
-DMY_DEFINE
-L./lib
```

**`space`**

The argument is separated from the flag by a space.

For example:

```bash
-isystem /usr/include
-o main
-target aarch64-linux-gnu
```

**`equals`**

The argument is separated from the flag using an equals sign.

For example:

```bash
-std=c++26
-fuse-ld=mold
-fsanitize=address
```

Choose the format that your compiler expects.

### 3. `description`

```json
"description": "Add a directory to the header search path."
```

A human-readable description of what the flag does.

This is primarily documentation for users and makes compiler configurations easier to understand and maintain.

### 4. `job`

```json
"job": "include"
```

This is arguably one of the most important properties.

A job gives a flag a recognizable name inside CPPMake.

Instead of referring to the actual compiler flag, you can refer to its job.

For example:

```cpp
main.addFlagByJob("include", "include");
```

Instead of having to write:

```cpp
main.addFlag("-I", "include");
```

Jobs are particularly useful for CPPMake's built-in operations, which need to find specific compiler flags without knowing which compiler is being used.

You can also assign multiple flags to the same job.

For example, `-Wall` and `-Wextra` both use the `warnings` job in the example configuration.

**Important:** Job names are identifiers, not compiler flags. Their spelling must match the names expected by CPPMake.

### 5. `stage`

```json
"stage": "preprocessor"
```

Describes which part of the compilation process the flag belongs to.

The example configuration uses stages such as:

- `preprocessor`
- `compile`
- `link`

For example:

| Stage | Example flags |
|---|---|
| `preprocessor` | `-I`, `-D`, `-U` |
| `compile` | `-fPIC`, `-c`, `-std`, `-g` |
| `link` | `-o`, `-shared`, `-l`, `-L` |

Use the appropriate stage when defining your flags.

## Flags Required by CPPMake

Some flags aren't merely optional conveniences. CPPMake needs certain jobs to exist to perform specific operations.

For example:

| Job | Purpose |
|---|---|
| `fPIC` | Required when compiling shared library objects. |
| `sharedlib` | Required when linking shared libraries. |
| `object` | Required when compiling object files. |
| `output` | Specifies the output file. |
| `library` | Links against libraries. |
| `include` | Adds include directories. |
| `link-directory` | Adds library search directories. |

These are examples taken from the provided `clangxx.json` configuration.

Make sure the job names match what your version of CPPMake expects. A flag being present in the JSON does not automatically mean every built-in operation can find it.

## About Jobs and `not-added`

You might notice some entries in `clangxx.json` have this:

```json
"job": "not-added"
```

This is simply a placeholder name I used when I didn't have a specific job in mind.

**There is nothing special about `not-added`.**

You can assign any job name you want, even something ridiculously long like:

```json
"job": "aRandomJobThatDoesntOverlapWithOtherJobs"
```

You can then use it normally:

```cpp
main.addFlagByJob("aRandomJobThatDoesntOverlapWithOtherJobs", "someArgument");
```

As long as the job exists in your compiler configuration, CPPMake can find it.

## Recommendation: Prefer Jobs Over Direct Flags

Although CPPMake supports both `addFlag()` and `addFlagByJob()`, I strongly recommend using `addFlagByJob()` whenever possible.

Why?

Imagine you're developing a project using Clang:

```cpp
main.addFlag("-D", "MY_DEFINE");
```

Everything works perfectly.

Now someone wants to build your project using a compiler that uses `/D` instead of `-D` for defining macros.

They would have to modify your build configuration or source code to accommodate that compiler.

That's not ideal.

Instead, consider this:

```cpp
main.addFlagByJob("define", "MY_DEFINE");
```

Your Clang configuration could contain:

```json
"-D": {
    "args": { "min": 1, "max": 1 },
    "argumentFormat": "attached",
    "description": "Define a preprocessor macro.",
    "job": "define",
    "stage": "preprocessor"
}
```

While another compiler configuration could use:

```json
"/D": {
    "args": { "min": 1, "max": 1 },
    "argumentFormat": "attached",
    "description": "Define a preprocessor macro.",
    "job": "define",
    "stage": "preprocessor"
}
```

Notice something?

**The build code doesn't need to change at all!**

The developer only needs to provide a different compiler configuration.

This is exactly why jobs exist: they separate what you want to accomplish from how a particular compiler accomplishes it.

Of course, `addFlag()` is still useful when you need a specific compiler flag that you don't want to abstract away.

But whenever portability matters, prefer jobs.

## Creating a Configuration for Another Compiler

Now that you understand the structure, creating a configuration for another compiler should be relatively straightforward.

For example, if you want to create a GCC configuration:

1. Copy `clangxx.json`.
2. Change `compilerCommand` to `g++`.
3. Review the available flags and make sure GCC supports them.
4. Adjust argument formats where necessary.
5. Keep the jobs required by CPPMake.
6. Save the result as something like `gcc.json`.

You can then load the configuration through your compiler configuration system.

Remember that not every compiler supports every flag. Always check the documentation of the compiler you're configuring.

## Final Notes

A compiler configuration is essentially a translation layer between CPPMake and the compiler.

CPPMake knows what it wants to accomplish, while the configuration tells it which flags to use and how to format them.

**You don't need to modify CPPMake to support another compiler. You just need to provide a configuration that describes how that compiler works.**

For a complete working example, take a look at `clangxx.json` in the root directory of CPPMake.
