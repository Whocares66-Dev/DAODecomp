#include <map>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target; char weak; char pad[3];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
struct Object;
struct VTable { void* unused; void (__fastcall *destroy)(Object*, int); };
struct Object { int pad[2]; VTable* table; };
struct Key {
    Object* p;
    int extra;
    ~Key() { if (p) p->table->destroy(p, 0); }
    bool operator<(const Key&) const;
};
struct Value { Multithreading::SynchSafePointer<int> p; int extra; };
// FUNCTION: 0x00529040 std::_Tree::_Erase
template class std::map<Key, Value>;

