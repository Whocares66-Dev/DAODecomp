__forceinline bool IsOther(unsigned t) { return t < 2 || t > 5; }
struct RefThingCtor { unsigned char tag; char pad[3]; unsigned char value; int FUN_00983240(int); void FUN_00983360(); };
struct State { int unk0; RefThingCtor* result; void* object; int pad[3]; int arg; int count; char* FUN_00983430(unsigned); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
// Resolves a value and stores the resulting boolean in the output.
// FUNCTION: 0x0099B2E0
void FUN_0099B2E0(State* s) {
    if (s->count >= 1) {
        
        int type = (*(int (__thiscall***)(void*))s->object)[2](s->object);
        if (IsOther(type)) {
            void* owner = s->object ? (char*)s->object - 16 : 0;
            
            void* found = (void*)((RefThingCtor*)s->FUN_00983430(0))->FUN_00983240(s->arg);
            if (found) {
                unsigned char value = (*(unsigned char (__thiscall***)(void*, int, void*, int))found)[20](found, s->arg, owner, 0);
                RefThingCtor* out = s->result;
                out->FUN_00983360();
                out->value = value;
                out->tag = 2;
                return;
            }
        }
    }
    RefThingCtor* out = s->result;
    out->FUN_00983360();
    out->value = 0;
    out->tag = 2;
}

