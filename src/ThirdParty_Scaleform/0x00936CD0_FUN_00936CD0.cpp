struct Item { unsigned char type; void FUN_00983360(); };
struct FUN_00936CD0_Class {
    Item* current;
    Item* end;
    void FUN_00926290();
    void FUN_00936CD0(unsigned count);
};
// Removes entries from the current stack.
// FUNCTION: 0x00936CD0
void FUN_00936CD0_Class::FUN_00936CD0(unsigned count) {
    for (; count > 0; --count) {
        if (current->type >= 5) current->FUN_00983360();
        current = (Item*)((char*)current - 0x10);
        if (current < end) FUN_00926290();
    }
}
