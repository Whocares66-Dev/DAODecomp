struct RefCountBase { int pad0[3]; int refCount; };
struct HandleVTable { int pad0[4]; RefCountBase* object; };
struct HandleSource { HandleVTable* vtable; };
struct FUN_0092DDB0 { int flags; RefCountBase* object; int unk08, unk0C, unk10, unk14, unk18, unk1C; FUN_0092DDB0(HandleSource* source); };
// FUNCTION: 0x0092DDB0
FUN_0092DDB0::FUN_0092DDB0(HandleSource* source) {
    object = source->vtable->object;
    ++object->refCount;
    unk08 = 0; unk0C = 0; unk10 = 0; unk14 = 0; unk18 = 0; unk1C = 0;
    *((volatile unsigned char*)&source + 2) = 0;
    *((volatile unsigned char*)&source + 1) = 0;
    *(volatile unsigned char*)&source = 0;
    *((volatile unsigned char*)&source + 3) = 0xff;
    flags = (int)source;
}
