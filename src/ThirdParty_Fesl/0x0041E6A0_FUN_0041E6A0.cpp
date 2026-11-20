struct Interface {
    virtual void unused();
    virtual void send(int, int, const void*);
};
extern void* DAT_00C1DA20;
extern char* __fastcall FUN_00431850(void*);
// Sends connection and local hardware data through the interface.
// FUNCTION: 0x0041E6A0
void __fastcall FUN_0041E6A0(Interface* self) {
    int state = *(int*)FUN_00431850(DAT_00C1DA20);
    if (state == 0 || state == 1)
        self->send(0x434f4e4e, 0x45564e53, 0);
    char* data = FUN_00431850(DAT_00C1DA20);
    self->send(0x48445752, 0x4c4f434c, data + 0x44a);
}
