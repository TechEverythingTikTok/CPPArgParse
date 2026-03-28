#include <iostream>
#include <stdio.h>
#include "cppargparse.hpp"

int main(int argc, const char* argv[]) {
    cpp_arg_parse::default_usage = "Usage: example --arg1 --arg2";
    bool boolean = false;
    char src[12] = {0};
    int number = 0;

    cpp_arg_parse::submit::Boolean("--boolean", "Get boolean (flag)", &boolean);
    cpp_arg_parse::submit::StringN("--string", "Get string (src)", src, 5);
    cpp_arg_parse::submit::Integer("--integer", "Get integer (int)", &number);

    cpp_arg_parse::parse::help();
    cpp_arg_parse::ReturnType t = cpp_arg_parse::parse::args(argc, argv);

    if (t != cpp_arg_parse::ReturnType::Success) {
        return 1;
    }

    std::cout << boolean << std::endl << number << std::endl;
    printf("%s\n", src);

    return 0;
}