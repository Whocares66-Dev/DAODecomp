struct Buffer {
    int pad[6];
    int id;
};

extern Buffer** DAT_00C3EC30;
void FUN_008DA780(Buffer*, Buffer*);
void __cdecl operator_delete(void* p);

// Clears the global slots for two buffers, then frees them.
// FUNCTION: 0x008DBF00
void FUN_008DBF00(Buffer* first, Buffer* second)
{
    FUN_008DA780(first, second);
    if (first) {
        DAT_00C3EC30[first->id] = 0;
        operator_delete(first);
    }
    if (second) {
        DAT_00C3EC30[second->id] = 0;
        operator_delete(second);
    }
}
