#include <vector>
#include <fstream>

#ifndef TEST_h
#define TEST_h
/**
 * @brief A simple test class meant to organize unit tests
 * 
 */
class Test {
    private:
        /**
         * @brief The list of test functions we're going to evaluate
         * 
         */
        std::vector<bool (*)()> test_functions;
    public:
        /**
         * @brief Construct a new Test object
         * 
         * @param _evaluate The callback for the evaluation function
         * @param _test_functions The vector of test functions we're going to evaluate
         */
        Test(std::vector<bool (*)()> _test_functions) {
            this->test_functions = _test_functions;
        }
        /**
         * @brief Runs the evaluation script
         * 
         * @return int* An array with two values [0] => Tests passed | [1] => Total Tests 
         */
        int* evaluate(bool verbose, std::ofstream* output){
            int tests_passed = 0;
            int total_tests = (int)this->test_functions.size();
            int result;
            for (int i = 0; i < total_tests; i++) {
                
                result = this->test_functions[i]();
                *output << "\r" << std::flush;
                if (verbose) {
                    *output << "[ TEST # " << (i + 1) << " ] ";
                }
                if (result) {
                    tests_passed++;
                    if (verbose) {
                        *output << "[ PASSED ] ";
                    }
                } else {
                    if (verbose) {
                        *output << "[ FAILED ] ";
                    }
                }
                if (verbose) {
                    *output << std::endl;
                }
            }
            int* results = (int*)malloc(sizeof(int) * 2);
            *results = tests_passed;
            *(results + 1) = total_tests;
            return results;
        }
};

#endif