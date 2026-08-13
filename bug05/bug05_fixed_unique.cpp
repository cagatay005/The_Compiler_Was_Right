// bug05_fixed_unique.cpp -- Fix B: one-way ownership, raw back pointer
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

struct Driver;

struct Channel {
    int id;
    Driver* driver;  // observer: the driver always outlives its channels
    Channel(int i, Driver* d) : id(i), driver(d) {}
    ~Channel() { std::printf("  ~Channel(%d)\n", id); }
    void report(const char* what) const;
};

struct Driver {
    std::string name;
    std::vector<std::unique_ptr<Channel>> channels;  // the only owner
    explicit Driver(std::string n) : name(std::move(n)) {}
    ~Driver() { std::printf("  ~Driver(%s)\n", name.c_str()); }
    Channel& attach_channel(int id) {
        return *channels.emplace_back(std::make_unique<Channel>(id, this));
    }
};

void Channel::report(const char* what) const {
    std::printf("%s/ch%d: %s\n", driver->name.c_str(), id, what);
}

int main() {
    {
        Driver drv{"eth0"};  // no heap allocation needed for the driver itself
        drv.attach_channel(0);
        drv.attach_channel(1).report("link up");
        std::puts("main: closing the driver scope");
    }
    std::puts("main: done");
}
