#include "CodeTimer.hpp"
#include "IncludedLibraries/Test/Test.hpp"
#include <fstream>
#include <iostream>

#define OUTPUT "Log.txt"
#define TEST_OUTPUT "TestCodeTimer.log"

bool testConstructor() {
    std::ofstream output(OUTPUT, std::ofstream::out | std::ofstream::trunc);
    CodeTimer* timer = new CodeTimer("./samplecode.out", &output);
    output.close();
    return timer != nullptr;
}

bool testTiming() {
    std::ofstream output(OUTPUT, std::ofstream::app);
    CodeTimer* timer = new CodeTimer("sleep 0.1", &output);
    output.close();
    std::ifstream verification(OUTPUT);

    bool flag = false;
    std::string result;
    while (std::getline(verification, result)) {
        if (result.compare("'sleep 0.1' Executed Successfully in 100ms") == 0) {
            flag = true;
        }
    }
    verification.close();

    return flag;;
}

int main () {
    Test test = Test({
        &testConstructor,
        &testTiming
    });
    
    std::ofstream output(TEST_OUTPUT);
    test.evaluate(true, &output);
    output.close();

    return 0;
}