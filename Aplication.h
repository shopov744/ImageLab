#pragma once
#include "ImageManager.h"

class Application {
    ImageManager manager;
    bool running;
    void execute(char* line);
    static int tokenize(char* line, char* tokens[], int maxTokens);
public:

    Application();
    void run();
};