#include <iostream>
#include <chrono>

namespace Log {
    static std::chrono::time_point<std::chrono::high_resolution_clock> debug_time_start = {};
    static bool debug_time_ready = false;

    static std::string interval()
    {
        if (!debug_time_ready) {
            debug_time_start = std::chrono::high_resolution_clock::now();
            debug_time_ready = true;
            return {};
        }

        auto debug_time_end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = debug_time_end - debug_time_start;
        debug_time_ready = false;
        return std::to_string((double)elapsed.count());
    }

    template <typename T>
    inline void info(T msg)
    {
        std::cout << "\033[1;32m[INFO] : \033[1;37m" << msg << "\033[0m" << std::endl;
    }

    template <typename T>
    inline void warning(T msg)
    {
        std::cout << "\033[1;33m[WARN] : \033[1;37m" << msg << "\033[0m" << std::endl;
    }
}
