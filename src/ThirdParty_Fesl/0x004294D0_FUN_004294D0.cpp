class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf { public: char pad[0x18]; unsigned unk18; char pad1[0xc]; unsigned unk28; void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
void FUN_00420C20(unsigned, unsigned, char*, unsigned, unsigned);
// Initializes a FESL request with user IDs and an action.
// FUNCTION: 0x004294D0
void __stdcall FUN_004294D0(FeslObject* obj, unsigned lid, unsigned gid, unsigned a, unsigned b, int action, unsigned timo)
{
    int buffer[64];
    obj->Reset();
    obj->unk18 = 0x52455356;
    obj->unk28 = 3;
    ((char*)buffer)[0] = 0;
    FUN_00420C20(a, b, (char*)buffer, 256, 59);
    obj->FUN_00424580("LID", lid);
    obj->FUN_00424580("GID", gid);
    obj->FUN_00424690("UIDS", (char*)buffer);
    obj->FUN_00424580("TIMO", timo);
    switch (action) {
    case 0: obj->FUN_00424690("ACTION", "HLD"); break;
    case 1: obj->FUN_00424690("ACTION", "REL"); break;
    case 2: obj->FUN_00424690("ACTION", "RAL"); break;
    }
}
