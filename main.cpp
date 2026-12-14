#include <string>
#include "App.h"
#include "Tests.h"

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        return runAllTests() ? 0 : 1;
    }

    Application app;
    app.run();
    return 0;
}