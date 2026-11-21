#include <hash_map>
namespace ECResMan {
class ResourceMap : public stdext::hash_map<int, int> {
public:
    int unk28;
    int unk2C;
    void* Find(const int& key);
};
}
// FUNCTION: 0x008170B0
void* ECResMan::ResourceMap::Find(const int& key)
{
    if (!empty()) {
        iterator it = find(key);
        if (it != end()) {
            return &it->second;
        }
    }
    return &unk2C;
}
