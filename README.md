# cppargparse

A lightweight C++ command-line argument parser.

## Features

- Simple API
- Boolean, string, and integer arguments
- Fixed-length string support
- Built-in help message (`--help`)
- No external dependencies

## Example

```cpp
#include "cppargparse.hpp"
#include <iostream>

int main(int argc, const char* argv[]) {
    bool flag = false;
    char str[10];
    int num = 0;

    cpp_arg_parse::submit::Boolean("--flag", "Example flag", &flag);
    cpp_arg_parse::submit::StringN("--str", "Example string", str, 9);
    cpp_arg_parse::submit::Integer("--num", "Example number", &num);

    cpp_arg_parse::parse::help();
    cpp_arg_parse::parse::args(argc, argv);

    std::cout << flag << " " << str << " " << num << std::endl;
}
```

## Usage

### Boolean
```cpp
submit::Boolean("--flag", "Description", &bool_var);
```

### Integer
```cpp
submit::Integer("--num", "Description", &int_var);
```

### String
```cpp
submit::String("--str", "Description", buffer);
```

### StringN
```cpp
submit::StringN("--str", "Description", buffer, max_length);
```
> max_length is max number of characters excluding null terminator

## Help Output
```cpp
cpp_arg_parse::parse::help();
```

## Build
```bash
make
```
```bash
g++ cppargparse.cpp file.cpp -o app
```

## Notes

- Uses raw pointers (`void*`) internally
- No type safety guarantees
- Buffer sizes must be managed by the user
- Argument order is not preserved in help output

## License
- See LICENSE for details