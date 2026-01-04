#include "lab5.h"
#include "iostream"

int main() {
    Lab5Class lab("Lab5", 800, 640);
    auto code = lab.Init();
    if(code != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }
    code = lab.Run(); //Main window loop
    return code;
}