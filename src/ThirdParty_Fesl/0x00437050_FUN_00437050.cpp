typedef unsigned int uint;
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); void FUN_004244C0(); };
struct Buffer { int data[64]; };
struct FeslParam { __int64 value; int flag; };
extern void* DAT_00C1D9E4;
extern void* FUN_0041E260();
#define VCALL(obj, slot, type) ((type)(*(void***)(obj))[slot])
// Sends a request using the object's field and the current Fesl context.
// FUNCTION: 0x00437050
void __fastcall FUN_00437050(char* self) {
    if (FUN_0041E260()) {
        void* p = FUN_0041E260();
        if (VCALL(p,2,int (__thiscall*)(void*))(p) == 5 || VCALL((p = FUN_0041E260()),2,int (__thiscall*)(void*))(p) == 4) {
            Buffer buffer;
            FeslFields fields;
            fields.FUN_00424460((unsigned char*)&buffer, 256);
            FeslParam param;
            self += 4;
            for (int i=0;i<3;++i) ((int*)&param)[i]=0;
            void* ptr = self;
            void* a = VCALL(DAT_00C1D9E4,18,void* (__thiscall*)(void*))(DAT_00C1D9E4);
            void* b = VCALL(a,10,void* (__thiscall*)(void*))(a);
            param.value = VCALL(b,2,__int64 (__thiscall*)(void*))(b);
            param.flag = 1;
            void* c = VCALL(DAT_00C1D9E4,24,void* (__thiscall*)(void*))(DAT_00C1D9E4);
            VCALL(c,14,void (__thiscall*)(void*,FeslFields*,__int64*,void**,int))(c,&fields,&param.value,&ptr,1);
            c = VCALL(DAT_00C1D9E4,24,void* (__thiscall*)(void*))(DAT_00C1D9E4);
            c = VCALL(c,0,void* (__thiscall*)(void*))(c);
            VCALL(c,3,void (__thiscall*)(void*,FeslFields*))(c,&fields);
            fields.FUN_004244C0();
        }
    }
}

