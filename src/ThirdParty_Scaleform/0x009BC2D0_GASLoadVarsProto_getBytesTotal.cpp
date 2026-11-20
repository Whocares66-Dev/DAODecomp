#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); };
#pragma pack(pop)
struct Object { char pad[0x38]; double total; };
struct Args { int unk0; Value* result; char* object; bool Check(int); void Run(const char*, int, int); };
struct GASLoadVarsProto { static void getBytesTotal(void*); };
// FUNCTION: 0x009BC2D0
void GASLoadVarsProto::getBytesTotal(void* p) {
    Args* args = (Args*)p;
    if (!args->Check(0x1b)) { args->Run("LoadVars", 0, 0); return; }
    Object* obj = args->object ? (Object*)(args->object - 0x10) : 0;
    Value* result = args->result;
    if (obj->total < 0.0) { result->FUN_00983360(); result->type = 0; return; }
    double n = obj->total;
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3;
    result->number = n;
}

