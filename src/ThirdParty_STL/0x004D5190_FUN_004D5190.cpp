struct Triple { int first; int second; int third; };
// FUNCTION: 0x004D5190
bool FUN_004D5190(const Triple* a, const Triple* b) {
    return (a->third == b->third) & (a->second == b->second) & (a->first == b->first);
}
