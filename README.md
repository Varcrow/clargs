# clargs

It is time to parse those command-line args with clargs.

## Features

- Short (`-q`) and long (`--query`) options
- Flags and options that take one or many values
- Required options
- Collects all errors instead of stopping at the first

## Quick start

```cpp
int main(int argc, char* argv[]) {
  Clargs clargs;

  // Registering different types of options
  clargs
      .RegisterOption("query", "-q", "--query", true, Arity::One)         // Required single value option
      .RegisterOption("files", "-f", "--files", true, Arity::Many)        // Required multi value option
      .RegisterOption("verbose", "-v", "--verbose", false, Arity::Flag);  // Non-required flag option

  // Parsing and checking for errors
  // Note: It's recommended to read errors to users and terminate program since some
  //       requirement is missing
  if (!clargs.Parse(argc, argv)) {
    for (const auto& err : clargs.GetErrors()) { /* report */
    }
    return 1;
  }

  // Getting different values from options
  std::string query = clargs.CollectFirstValue("query");             // Collect a single value
  std::vector<std::string> files = clargs.CollectAllValues("files"); // Collect all values
  bool verbose = clargs.IsValid("verbose");                          // Confirm if a flag was passed

  return 0;
}
```

## Building

Requires CMake 3.21+ and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build
```

## Using in your project

```cmake
# Option 1: FetchContent (no install needed)
include(FetchContent)
FetchContent_Declare(clargs
  GIT_REPOSITORY https://github.com/you/clargs.git
  GIT_TAG v0.1.0)
FetchContent_MakeAvailable(clargs)
target_link_libraries(myapp PRIVATE clargs::clargs)

# Option 2: add_subdirectory (vendored copy)
add_subdirectory(third_party/clargs)
target_link_libraries(myapp PRIVATE clargs::clargs)

# Option 3: installed package
find_package(clargs 0.1 REQUIRED)
target_link_libraries(myapp PRIVATE clargs::clargs)
```

## Documentation

Generate API docs with Doxygen:

```bash
doxygen Doxyfile
```

Then open `build/docs/html/index.html`.

## License

MIT. See [LICENSE](LICENSE).
