struct FeslInterface { virtual void unk00(); virtual void unk04(__int64, int); };
struct FeslObject { int unk00; FeslInterface* unk04; unsigned short unk08; int FUN_0041CD10(class FeslHolder*); void FUN_00436AA0(unsigned short); };
struct FeslStream { virtual int vfn0(); virtual int Read(void*, int, int); int pad[0x104]; int unk414; };
struct FeslHolder { int unk0; FeslStream* stream; int FUN_00436AC0(void*); };
// Copies the holder's buffer and 16-bit value, then returns its stream state.
// FUNCTION: 0x0041CD10
int FeslObject::FUN_0041CD10(FeslHolder* holder) {
    holder->FUN_00436AC0((void*)unk04);
    ((FeslObject*)holder)->FUN_00436AA0(unk08);
    return holder->stream->unk414;
}
