// bug05_fixed_weak.cpp -- Fix A: the back link observes, it doesn't own
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

struct Channel;

struct Driver {
    std::string name;
    std::vector<std::shared_ptr<Channel>> channels;  // driver -> channels (owns)
    explicit Driver(std::string n) : name(std::move(n)) {}
    ~Driver() { std::printf("  ~Driver(%s)\n", name.c_str()); }
};

struct Channel {
    int id;
    std::weak_ptr<Driver> driver;  // channel -> driver (observes)
    Channel(int i, std::weak_ptr<Driver> d) : id(i), driver(std::move(d)) {}
    ~Channel() { std::printf("  ~Channel(%d)\n", id); }
    void report(const char* what) const {
        if (auto drv = driver.lock())  // a temporary owner, only while reporting
            std::printf("%s/ch%d: %s\n", drv->name.c_str(), id, what);
        else
            std::printf("?/ch%d: %s (driver already gone)\n", id, what);
    }
};

void attach_channel(const std::shared_ptr<Driver>& drv, int id) {
    drv->channels.push_back(std::make_shared<Channel>(id, drv));
}

int main() {
    std::shared_ptr<Channel> survivor;  // someone keeps one channel longer
    {
        auto drv = std::make_shared<Driver>("eth0");
        attach_channel(drv, 0);
        attach_channel(drv, 1);
        drv->channels[1]->report("link up");
        std::printf("drv.use_count() = %ld, ch0.use_count() = %ld\n",
                    drv.use_count(), drv->channels[0].use_count());
        survivor = drv->channels[1];
        std::puts("main: closing the driver scope");
    }
    survivor->report("late status");
    survivor.reset();
    std::puts("main: done");
}
