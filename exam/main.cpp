#include "exam.h"

int main() {
    ExamProject* app = new ExamProject("ExamProject", 1024, 768);
    auto code = app->Init();
    if(code != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }
    code = app->Run(); //Main window loop
    
    //If the code returned from Run is 2, we run the application again
    while(code == 2) {
        delete app;
        app = new ExamProject("ExamProject", 1024, 768);
        app->ResetVariables();
        code = app->Init();
        if(code != EXIT_SUCCESS) {
            return EXIT_FAILURE;
        }
        code = app->Run(); 
    }
    
    return code;
}