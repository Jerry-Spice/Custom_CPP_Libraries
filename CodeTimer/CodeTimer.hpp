#include <chrono>
#include <cstdlib>
#include <string>
#include <fstream>

#ifndef CODE_TIMER_h
#define CODE_TIMER_h

class CodeTimer {
    private:
        std::chrono::_V2::system_clock::time_point start;
        std::chrono::_V2::system_clock::time_point stop;
        std::chrono::milliseconds duration;
    public:
        CodeTimer(std::string function_call, std::ofstream* output) {
            this->start = std::chrono::high_resolution_clock::now();
            int returnCode = system(function_call.c_str());
            this->stop = std::chrono::high_resolution_clock::now();
            this->duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
            double duration_scaled = duration.count();
            std::string scale = "ms";
            if (duration_scaled >= 1000) {
                scale = "s";
                duration_scaled /= 1000;
                if (duration_scaled >= 60) {
                    scale = "mins";
                    duration_scaled /= 60;
                    if (duration_scaled >= 60) {
                        scale = "hrs";
                        duration_scaled /= 60;
                    }
                }
            }
            

            if (returnCode == 0) {
                *output << "'" << function_call << "' Executed Successfully in " << duration.count() << scale << std::endl;
            } else {
                *output << "'" << function_call << "' did not execute successfully and returned error code '" << std::to_string(returnCode) << "'" << std::endl;
            }
        }


};

#endif