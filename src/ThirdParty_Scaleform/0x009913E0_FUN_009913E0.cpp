struct StateFlags { int pad[25]; unsigned char flags; };
struct UnknownObject { int pad[0x11c / 4]; StateFlags* state; };
// Returns false when the current state has flag bit 0 clear.
// FUNCTION: 0x009913E0
int __fastcall FUN_009913E0(UnknownObject* self) {
    StateFlags* p = self->state;
    if (p && !(p->flags & 1)) return 0;
    return 1;
}
