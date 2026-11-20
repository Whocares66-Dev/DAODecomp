struct FlagObject { int pad[25]; unsigned short flags; };
struct Inner { int pad[0x11c / 4]; FlagObject* object; };
struct Owner {
    int pad[0x9c / 4];
    Inner* inner;
    void FUN_0092B8C0(bool enabled);
};
FlagObject* FUN_00920760();

// FUNCTION: 0x0092B8C0
void Owner::FUN_0092B8C0(bool enabled) {
    FlagObject* object = inner->object;
    if (enabled) {
        object = FUN_00920760();
        object->flags |= 2;
        return;
    }
    if (object != 0) {
        object->flags &= 0xfffd;
    }
}

