class FeslContext {
public:
    void FUN_004422B0(void* node);
};
class ContextAt18 { public: void __thiscall FUN_0041CEC0(void* p, int n); };
// Iteratively walks child links and releases each node.
// FUNCTION: 0x004422B0
void FeslContext::FUN_004422B0(void* node)
{
    while (node != 0) {
        FUN_004422B0(*(void**)node);
        void* next = *((void**)node + 1);
        ((ContextAt18*)((char*)this + 0x18))->FUN_0041CEC0(node, 0x14);
        node = next;
    }
}

