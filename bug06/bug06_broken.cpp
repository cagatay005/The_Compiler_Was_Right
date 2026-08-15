// bug06_broken.cpp -- a texture cache that remembers every texture it ever saw
#include <cstdio>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "memstat.hpp"
#include "texture.hpp"

class TextureCache {
    std::unordered_map<std::string, std::weak_ptr<Texture>> entries_;
public:
    std::shared_ptr<Texture> get(const std::string& name) {
        if (auto alive = entries_[name].lock()) return alive;  // cache hit
        auto tex = std::make_shared<Texture>();  // "one allocation is faster"
        for (auto& px : tex->rgba) px = 0xff00ff00;               // "decode"
        entries_[name] = tex;  // the cache only watches, it doesn't own
        return tex;
    }
    std::size_t size() const { return entries_.size(); }
    void clear() { entries_.clear(); }
};

int main() {
    TextureCache cache;
    report("start");
    {
        std::vector<std::shared_ptr<Texture>> scene;
        for (int i = 0; i < 100; ++i)
            scene.push_back(cache.get("tex" + std::to_string(i)));
        report("scene loaded (100 textures)");
    }
    std::printf("scene closed: %d of 100 ~Texture() ran, cache holds %zu\n",
                Texture::destroyed, cache.size());
    report("after scene closed");
    cache.clear();
    report("after cache.clear()");
    malloc_trim(0);  // ask glibc to give free pages back to the kernel
    report("after malloc_trim(0)");
}
