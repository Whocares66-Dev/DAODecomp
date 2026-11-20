struct FUN_00982E00_type { int Forward(); bool Check(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };

void FUN_0094F110(void*, const char*);
struct GASLoadVarsProto { static void sendAndLoad(void*); };
// FUNCTION: 0x009BCA40
void GASLoadVarsProto::sendAndLoad(void* p) {
    if (!((FUN_00982E00_type*)p)->Check(0x1b)) {
        ((FUN_00982E40*)p)->Run("LoadVars", 0, 0);
        return;
    }
    int result = ((FUN_00982E00_type*)p)->Forward();
    if (result) FUN_0094F110((void*)(result + 0x14), "LoadVars.sendAndLoad is not implemented.");
}

