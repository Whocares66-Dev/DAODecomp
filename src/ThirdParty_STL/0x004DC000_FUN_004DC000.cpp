#include <map>
struct {
    std::map<int, int> tree;
    int unkC;
    void* unk10;
    // Initializes an empty tree and records the supplied pointer.
    // FUNCTION: 0x004DC000
    __declspec(noinline) void* FUN_004DC000(void* p) {
        tree.std::map<int, int>::map();
        unk10 = p;
        return this;
    }
} object;
void* force_emit(void* p) { return object.FUN_004DC000(p); }
