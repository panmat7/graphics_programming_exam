#include <iostream>
#include "Assignment.h"

int main() {
    AssignmentClass assignment("Assignment", 800, 640); //Creating application
    auto code = assignment.Init(); ///Initializing, if went wrong exiting
    if(code != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }
    code = assignment.Run(); //Main window loop
    return code;
};