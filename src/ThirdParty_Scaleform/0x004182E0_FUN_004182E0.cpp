#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
struct HandleNode { HANDLE handle; HandleNode* next; };
class GLock {
public:
    ~GLock();
    void FUN_004182E0();
    int pad[5];
    HandleNode* unk14;
    int unk18;
    int unk1C;
};
// Closes and frees all handle nodes, then destroys the lock.
// FUNCTION: 0x004182E0
void GLock::FUN_004182E0() {
    HandleNode* node = unk14;
    while (node) {
        HandleNode* current = node;
        node = node->next;
        CloseHandle(current->handle);
        GMemory::Free(current);
    }
    unk14 = 0;
    unk1C = 0;
    unk18 = 0;
    this->GLock::~GLock();
}

