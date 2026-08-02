// bug04_sizeof.cpp -- a unique_ptr is a pointer with a destructor, nothing more
#include <cstdio>
#include <memory>
#include "sensor.hpp"

using T = SensorBuffer;

int main() {
    auto lambda_deleter = [](T* p) { delete p; };
    std::printf("%-46s = %zu\n", "sizeof(SensorBuffer*)", sizeof(T*));
    std::printf("%-46s = %zu\n", "sizeof(unique_ptr<SensorBuffer>)",
                sizeof(std::unique_ptr<T>));
    std::printf("%-46s = %zu\n", "sizeof(unique_ptr<SensorBuffer, lambda>)",
                sizeof(std::unique_ptr<T, decltype(lambda_deleter)>));
    std::printf("%-46s = %zu\n", "sizeof(unique_ptr<SensorBuffer, void(*)(T*)>)",
                sizeof(std::unique_ptr<T, void (*)(T*)>));
    std::printf("%-46s = %zu\n", "sizeof(shared_ptr<SensorBuffer>)",
                sizeof(std::shared_ptr<T>));
}
