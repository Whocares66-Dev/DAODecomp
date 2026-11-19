struct It { void* p; void* c; };
struct Pair { It a; It b; };
struct Tag {};
namespace std {
class _Tree {
public:
    void* equal_range(Pair* result, void* key);
};
void __cdecl _Distance(It first, It last, unsigned int& count, Tag t);
}

class CCObject {
public:
    int pad0[0xA3];
    std::_Tree eventTree;
    bool IsEventEnabled(unsigned int key);
};

// FUNCTION: 0x00698490
bool CCObject::IsEventEnabled(unsigned int key)
{
    Pair r;
    eventTree.equal_range(&r, &key);
    key = 0;
    Tag t;
    std::_Distance(r.a, r.b, key, t);
    return key == 0;
}
