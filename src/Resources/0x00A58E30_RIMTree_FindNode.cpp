#include <map>
#include <string>
namespace ECBase { class ECString { public: bool EqualsNoCase(ECString* other); }; }
class RIMTree;
template<class V> class WStringMap {
public:
    std::map<std::wstring,V> map;
    int unkC[7];
    V fallback;
    V& FUN_006003E0(void* key);
};
class RIMTree {
public:
    std::wstring name;
    WStringMap<RIMTree*> children;
    bool HasNoChildren() const;
    RIMTree* FindNode(void* name);
};
__declspec(noinline) bool RIMTree::HasNoChildren() const {
    unsigned n = *reinterpret_cast<const volatile unsigned*>(reinterpret_cast<const char*>(&children) + 8);
    return n == 0;
}
// FUNCTION: 0x00A58E30
RIMTree* RIMTree::FindNode(void* name)
{
    RIMTree* self = this;
    if (reinterpret_cast<ECBase::ECString*>(this)->EqualsNoCase(reinterpret_cast<ECBase::ECString*>(name)) == true && HasNoChildren() == true)
        return this;
    WStringMap<RIMTree*>& childMap = children;
    RIMTree* c = childMap.FUN_006003E0(name);
    if (c != 0 && c->HasNoChildren() == true) return c;
    struct Scan { std::map<std::wstring,RIMTree*>::const_iterator it; unsigned char valid; } scan;
    if (childMap.map.size() != 0) {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid) {
            RIMTree** value = scan.valid ? const_cast<RIMTree**>(&scan.it->second) : &self->children.fallback;
            RIMTree* child = *value;
            void* key = name;
            RIMTree* r = child->FindNode(key);
            if (r) return r;
            if (!scan.valid) return 0;
            ++scan.it;
            if (scan.it == childMap.map.end()) break;
        }
    }
    return 0;
}

