#include <stdlib.h>
#include "type_info.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
struct Node { void* name; Node* next; };
extern Node DAT_00C3EF34;
#pragma optimize("s", on)
// Removes and frees the cached type name under the type-info lock.
// FUNCTION: 0x008EDE15
void __cdecl type_info::_Type_info_dtor(void* info) {
    _lock(14);
    __try {
        char* name = reinterpret_cast<char*>(static_cast<type_info*>(info)->name);
        if (name) {
            Node* volatile saved;
            Node* node = DAT_00C3EF34.next;
            Node* prev = &DAT_00C3EF34;
            do {
                saved = node;
                if (!node) break;
                if (node->name == name) {
                    prev->next = node->next;
                    free(node);
                    break;
                }
                prev = node;
            } while (true);
            free(reinterpret_cast<void*>(static_cast<type_info*>(info)->name));
            static_cast<type_info*>(info)->name = 0;
        }
    } __finally { _unlock(14); }
}






