// bug05_broken.cpp -- a driver owns its channels, each channel owns its driver
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

struct Channel;

struct Driver {
    std::string name;
    std::vector<std::shared_ptr<Channel>> channels;  // driver -> channels
    explicit Driver(std::string n) : name(std::move(n)) {}
    ~Driver() { std::printf("  ~Driver(%s)\n", name.c_str()); }
};

struct Channel {
    int id;
    std::shared_ptr<Driver> driver;  // channel -> driver ("so it can report")
    Channel(int i, std::shared_ptr<Driver> d) : id(i), driver(std::move(d)) {}
    ~Channel() { std::printf("  ~Channel(%d)\n", id); }
    void report(const char* what) const {
        std::printf("%s/ch%d: %s\n", driver->name.c_str(), id, what);
    }
};

void attach_channel(const std::shared_ptr<Driver>& drv, int id) {
    drv->channels.push_back(std::make_shared<Channel>(id, drv));
}

int main() {
    {
        auto drv = std::make_shared<Driver>("eth0");
        attach_channel(drv, 0);
        attach_channel(drv, 1);
        drv->channels[1]->report("link up");
        std::printf("drv.use_count() = %ld, ch0.use_count() = %ld\n",
                    drv.use_count(), drv->channels[0].use_count());
        std::puts("main: closing the driver scope");
    }
    std::puts("main: done");
}
