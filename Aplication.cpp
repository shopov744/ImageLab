#include "Aplication.h"
#include "FilterFactory.h"
#include <iostream>
#include <cstring>
#include <filesystem>
#include <cstdlib>
Application::Application() : running(true) {}

int Application::tokenize(char* line, char* tokens[], int maxTokens) {
    int count = 0;
    char* token = std::strtok(line, " \t\r\n");

    while (token && count < maxTokens) {
        tokens[count++] = token;
        token = std::strtok(nullptr, " \t\r\n");
    }
    return count;
}

void Application::execute(char* line) {
    char* t[8]{};
    int n = tokenize(line, t, 8);

    if (n == 0) return;

    if (std::strcmp(t[0], "load") == 0) {
        if (n < 2) {
            std::cout << "Usage: load <path> [more paths...]\n"; return;
        }

        for (int i = 1; i < n; ++i) {
            bool ok = manager.load(MyString(t[i]));
            std::cout << (ok ? "Loaded: " : "Error: cannot load ") << t[i] << "\n";
        }
    } else if (std::strcmp(t[0], "add-filter") == 0) {
        if (n < 3) {
            std::cout << "Usage: add-filter <image> <filter> [value]\n"; return;
        }

        LoadedImage* img = manager.get(MyString(t[1]));

        if (!img) {
            std::cout << "Error: image not found.\n"; return;
        }

        Filter* f = FilterFactory::create(MyString(t[2]), n >= 4 ? MyString(t[3]) : MyString());

        if (!f) {
            std::cout << "Error: unknown filter.\n"; return;
        }

        img->addFilter(f);
        std::cout << "Added filter '" << t[2] << "' to '" << t[1] << "'.\n";

    } else if (std::strcmp(t[0], "remove-filter") == 0) {
        if (n < 3) {
            std::cout << "Usage: remove-filter <image> <filter-index>\n"; return;
        }

        LoadedImage* img = manager.get(MyString(t[1]));

        if (!img) {
            std::cout << "Error: image not found.\n"; return;
        }

        try {
            img->removeFilter(std::atoi(t[2])); std::cout << "Filter removed successfully.\n";
        }

        catch (...) {
            std::cout << "Error: invalid filter index.\n";
        }

    } else if (std::strcmp(t[0], "show-filters") == 0) {

        if (n < 2) {
            std::cout << "Usage: show-filters <image>\n"; return;
        }

        LoadedImage* img = manager.get(MyString(t[1]));

        if (!img) {
            std::cout << "Error: image not found.\n"; return;
        }

        img->showFilters();

    } else if (std::strcmp(t[0], "show-all-filters") == 0) {
        manager.showAllFilters();

    } else if (std::strcmp(t[0], "run") == 0) {
        if (n < 2) {
            std::cout << "Usage: run <image>\n"; return;
        }

        LoadedImage* img = manager.get(MyString(t[1]));

        if (!img) {
            std::cout << "Error: image not found.\n"; return;
        }

        img->runFilters();

        MyString outputName = img->buildFilterOutputName();
        bool ok = img->save(outputName);

        if (ok)
            std::cout << "Image processed and saved as " << outputName << ".\n";
        else
            std::cout << "Error: result was not saved.\n";

    } else if (std::strcmp(t[0], "run-all") == 0) {
        manager.runAll();

    }  else if (std::strcmp(t[0], "help") == 0) {
        std::cout << "Commands:\n"
                  << "load <path> [more paths...]\n"
                  << "add-filter <image> <filter> [value]\n"
                  << "remove-filter <image> <filter-index>\n"
                  << "show-filters <image>\nshow-all-filters\nrun <image>\nrun-all\n"
                  << "Filters: blur, sharpen, sobel, sobel-binary [threshold], threshold [value], negative, normalize\n";

    } else if (std::strcmp(t[0], "quit") == 0) {
        running = false;
        std::cout << "Exiting ImageLab. Unsaved changes are lost.\n";

    } else {
        std::cout << "Error: unknown command. Type help.\n";
    }
}

void Application::run() {
    std::cout << "Current directory: "
              << std::filesystem::current_path()
              << std::endl;

    std::cout << "ImageLab started. Type help for commands.\n";

    char line[1024];
    while (running) {
        std::cout << "> ";
        if (!std::cin.getline(line, sizeof(line))) break;
        execute(line);
    }
}
