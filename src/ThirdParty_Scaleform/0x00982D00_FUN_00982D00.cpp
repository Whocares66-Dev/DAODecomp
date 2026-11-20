class ScaleformTarget { public: int pad[30]; };
class Fallback { public: int pad[30]; ScaleformTarget* result; };
class ScaleformOwner { public: int unk0; int flag4; int unk8; int unk0C; int Method(ScaleformTarget*); };
class ScaleformCaller { public: int unk0; ScaleformOwner* owner; ScaleformTarget* FUN_00982D00(Fallback*); };
ScaleformTarget* __fastcall FUN_00930D10(char* object);
// FUNCTION: 0x00982D00
ScaleformTarget* ScaleformCaller::FUN_00982D00(Fallback* fallback)
{
    if (owner != 0) {
        ScaleformTarget* target = FUN_00930D10((char*)fallback);
        if (owner->Method(target)) return (ScaleformTarget*)((char*)owner + 0x0c);
    }
    return (ScaleformTarget*)((char*)fallback->result + 0x10);
}
