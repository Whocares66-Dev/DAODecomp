struct Callback {
    virtual void unused();
    virtual void invoke(int, void*);
};
struct Data { int a, b, c, d; bool e; };
struct Object { int pad0; Callback* callback; int pad8[303]; bool flag; int value; };
// Dispatches a callback with the current value when enabled.
// FUNCTION: 0x00432B00
void __fastcall FUN_00432B00(Object* self) {
    if (self->flag) {
        Data data = {0, 0, 0, self->value, true};
        self->callback->invoke(0x12, &data);
    } else {
        self->callback->invoke(7, 0);
    }
}
