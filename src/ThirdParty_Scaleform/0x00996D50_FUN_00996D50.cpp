struct Result { unsigned* unk0; unsigned unk4; unsigned index; unsigned unkC; unsigned unk10; };
class ScaleformObject {
public:
 bool ProcessFlags();
 unsigned FUN_009AF500();
 void FUN_009B0180(Result*, float);
 unsigned FUN_00996D50(int, float);
};
// Converts a relative position to an index and validates it.
// FUNCTION: 0x00996D50
unsigned ScaleformObject::FUN_00996D50(int unused, float offset) {
 ProcessFlags();
 ScaleformObject* p = (ScaleformObject*)((char*)this + 0x2c);
 float pos = (float)p->FUN_009AF500() + offset;
 Result result;
 p->FUN_009B0180(&result, pos);
 if (!result.unk0 || result.index >= result.unk0[1] || (int)result.index < 0) return -1;
 return result.index;
}
