struct FUN_00982E20_type { bool Check(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
#pragma pack(push, 4)
struct GASValue { unsigned char type; char pad[3]; double number; void FUN_00983360(); };
#pragma pack(pop)
struct GASLoadVarsObject { char pad[0x30]; double bytesLoaded; };
struct Args { int unk0; GASValue* result; char* object; };
struct GASLoadVarsProto { static void getBytesLoaded(void*); };
// FUNCTION: 0x009BC250
void GASLoadVarsProto::getBytesLoaded(void* p) {
    if (!((FUN_00982E20_type*)p)->Check(0x1b)) {
        ((FUN_00982E40*)p)->Run("LoadVars", 0, 0);
        return;
    }
    Args* args = (Args*)p;
    GASLoadVarsObject* obj = args->object ? (GASLoadVarsObject*)(args->object - 0x10) : 0;
    GASValue* result = args->result;
    if (obj->bytesLoaded < 0.0) {
        result->FUN_00983360();
        result->type = 0;
    } else {
        double value = obj->bytesLoaded;
        if (result->type >= 5) result->FUN_00983360();
        result->type = 3;
        result->number = value;
    }
}
