#include <string.h>
struct Unnamed_00442770_entry {
    virtual void unk00();
    virtual const char* unk04();
};
struct Unnamed_00442770_node {
    virtual void unk00();
    virtual Unnamed_00442770_entry* unk04();
    Unnamed_00442770_node* next;
};
struct Unnamed_00442770 {
    char pad0[0x18];
    Unnamed_00442770_node* head;
    Unnamed_00442770_entry* FUN_00442770(const char* name);
};
// Finds an entry whose name matches the supplied string.
// FUNCTION: 0x00442770
Unnamed_00442770_entry* Unnamed_00442770::FUN_00442770(const char* name) {
    Unnamed_00442770_entry* result = 0;
    if (!name || !*name) return 0;
    Unnamed_00442770_node* node = head;
    if (node) {
    Unnamed_00442770_node* current = node;
    while (current && !result) {
        Unnamed_00442770_entry* entry = 0;
        if (current) {
            entry = current->unk04();
            current = current->next;
        }
        if (strcmp(entry->unk04(), name) == 0) result = entry;
    }
    }
    return result;
}







