# clargs

It is time to parse those args with clargs.

## Features

- Short (`-q`) and long (`--query`) options
- Flags and options that take values
- Required options
- Collects all errors instead of stopping at the first

## Quick start

```cpp
#include <clargs/clargs.h>
#include <iostream>

int main(int argc, char* argv[]) {
  Clargs clargs;
  clargs
    .AddOption("query", "-q", "--query", true, OptionType::PARAM)
    .AddOption("verbose", "-v", "--verbose", false, OptionType::FLAG);

  if (!clargs.Parse(argc, argv)) {
    for (const auto& err : clargs.GetErrors()) {
      std::cerr << "error with " << err.flag << "\n";
    }
    return 1;
  }

  const Option* query = clargs.GetOption("query");
  std::cout << "Searching for: " << query->param << "\n";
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
