#include <stdlib.h>
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
struct Node { void* name; Node* next; };
extern Node DAT_00C3EF34;
class type_info { public: void* vftable; char* name; static void __cdecl _Type_info_dtor(type_info*); };
#pragma optimize("s", on)
// Removes and frees the cached type name under the type-info lock.
// FUNCTION: 0x008EDE15
void __cdecl type_info::_Type_info_dtor(type_info* info) {
    _lock(14);
    __try {
        char* name = info->name;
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
            free(info->name);
            info->name = 0;
        }
    } __finally { _unlock(14); }
}






