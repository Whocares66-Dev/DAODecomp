struct FeslObject { void invoke(int, int); };
typedef void (FeslObject::*Callback)(int, int);
struct FeslContainer {
 int unk0; FeslObject** unk4; FeslObject** unk8; int padC[11]; FeslObject* unk38; int unk3C;
 void FUN_00437E20(Callback cb, int a, int b);
};
// Calls a callback on each non-null entry and the additional object.
// FUNCTION: 0x00437E20
void FeslContainer::FUN_00437E20(Callback cb, int a, int b) {
 FeslObject** end = unk8;
 ++unk3C;
 for (FeslObject** p = unk4; p != end; ++p) if (*p) ((*p)->*cb)(a,b);
 if (unk38) (unk38->*cb)(a,b);
 --unk3C;
}
