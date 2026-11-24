#include <hash_map>
namespace ECResMan {
class Resource { public: ~Resource(); };
class ResourceMap : public stdext::hash_map<int, Resource*> {
public:
    void Remove(const int& key);
};
}
// FUNCTION: 0x004CEF80
void ECResMan::ResourceMap::Remove(const int& key)
{
    if (!empty()) {
        iterator it = find(key);
        if (it != end()) {
            Resource* p = it->second;
            erase(it);
            if (p) {
                p->~Resource();
                ::operator delete(p);
            }
        }
    }
}
