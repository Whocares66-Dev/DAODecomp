struct State {
    unsigned char flags;
    struct Object {
        int unk0, unk4;
        struct Operations {
            int unk0;
            void (__fastcall *release)(Object*, int);
        } *ops;
    } *object;
};

// Releases the referenced object when required and replaces the flags.
// FUNCTION: 0x009CEB90
void __fastcall FUN_009CEB90(State* self, int, unsigned char flags) {
 if ((self->flags & 0x10) && self->object) self->object->ops->release(self->object, 0);
 self->flags = flags;
}
