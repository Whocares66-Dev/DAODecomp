#include <string.h>
#include <stddef.h>

// From src/ThirdParty_DirtySDK/0x00A1C780_FUN_00A1C780.cpp
namespace DirtySDK
{
int ds_stricmp(const char*, const char*);
}
struct Entry {
    char a[0x100];
    char b[0x40];
    char c[0x10];
    char d[0x28];
    int n178;
    char pad17c[4];
    int n180;
    int n184;
    char pad188[4];
    int n18c;
};
struct Context {
    char pad[0x62e90];
    unsigned sort;
    int direction;
};
// Compares two records using the selected sort field and direction.
// FUNCTION: 0x00A1C780
int FUN_00A1C780(Context* ctx, Entry* a, Entry* b)
{
    int result;
    switch (ctx->sort) {
    case 0:
        result = DirtySDK::ds_stricmp(b->a, a->a);
        break;
    case 1:
        result = DirtySDK::ds_stricmp(b->b, a->b);
        break;
    case 2:
        result = DirtySDK::ds_stricmp(b->c, a->c);
        break;
    case 3:
        result = b->n180 - a->n180;
        break;
    case 4:
        result = b->n18c - a->n18c;
        break;
    case 5:
        result = b->n178 - a->n178;
        break;
    case 7:
        result = DirtySDK::ds_stricmp(b->d, a->d);
        break;
    case 6:
        result = a->n184 - b->n184;
        break;
    default:
        result = 0;
        break;
    }
    return ctx->direction * result;
}

// From src/ThirdParty_DirtySDK/0x00A1D750_FUN_00A1D750.cpp
struct ProtoHttpRef;
typedef void (*Callback)();
struct State {
    ProtoHttpRef* http;
    void* other;
    int group;
    char name[0x100];
    char pad[0x62e60 - 0x10c];
    int unk62E60;
    char pad2[8];
    int unk62E6C;
    int unk62E70;
    Callback callback;
    void* context;
    int unk62E7C;
    char pad3[0x836e4 - 0x62e80];
};
namespace FESL
{
void* Alloc(unsigned, unsigned, unsigned);
void Free(void*, unsigned, unsigned);
}
namespace DirtySDK
{
int DirtyMemGroupQuery();
ProtoHttpRef* ProtoHttpCreate(int);
int ProtoHttpControl(ProtoHttpRef*, int, int, int, void*);
char* ds_strnzcpy(char*, const char*, size_t);
void NetConnIdleAdd(void (*)(void*), void*);
}
void* FUN_00A1DFE0();
void FUN_00A1D5F0(void*);
namespace Stub
{
void NoOp();
}
// Allocates and initializes the DirtySDK state and registers its idle callback.
// FUNCTION: 0x00A1D750
State* FUN_00A1D750(const char* name, Callback callback, void* context)
{
    int group = DirtySDK::DirtyMemGroupQuery();
    if (!name)
        return 0;
    State* p = (State*)FESL::Alloc(0x836e4, 0x6c636b72, group);
    if (!p)
        return 0;
    {
        memset(p, 0, 0x836e4);
        p->group = group;
        p->unk62E7C = 0x1000;
        p->unk62E60 = -1;
        p->http = DirtySDK::ProtoHttpCreate(0x1000);
        if (!p->http) {
            FESL::Free(p, 0x6c636b72, p->group);
            return 0;
        }
        {
            p->other = FUN_00A1DFE0();
            if (!p->other) {
                FESL::Free(p, 0x6c636b72, p->group);
                return 0;
            }
            {
                p->unk62E6C = 2;
                DirtySDK::ProtoHttpControl(p->http, 0x74696d65, 60000, 0, 0);
                if (!callback)
                    callback = Stub::NoOp;
                p->callback = callback;
                p->context = context;
                DirtySDK::ds_strnzcpy(p->name, name, 0x100);
                DirtySDK::NetConnIdleAdd(FUN_00A1D5F0, p);
                return p;
            }
        }
    }
    return 0;
}

// From src/ThirdParty_DirtySDK/0x00A1D850_FUN_00A1D850.cpp
namespace DirtySDK
{
void __cdecl NetConnIdleDel(void* callback, void* data);
void __cdecl ProtoHttpDestroy(void* client);
}
namespace FESL
{
void __cdecl Free(void* memory, unsigned tag, unsigned size);
}
void FUN_00A1E240(unsigned* param_1);

// FUNCTION: 0x00A1D850
void FUN_00A1D850(unsigned* param_1)
{
    DirtySDK::NetConnIdleDel((void*)0x00A1D5F0, param_1);
    DirtySDK::ProtoHttpDestroy((void*)param_1[0]);
    FUN_00A1E240((unsigned*)param_1[1]);
    FESL::Free(param_1, 0x6c636b72, param_1[2]);
}

// From src/ThirdParty_DirtySDK/0x00A1D890_FUN_00A1D890.cpp
struct Record {
    int pad[0x10c / 4];
    char first[0x80];
    char second[0x20];
};
namespace DirtySDK
{
char* ds_strnzcpy(char* dst, const char* src, unsigned count);
}
// FUNCTION: 0x00A1D890
void FUN_00A1D890(Record* record, const char* first, const char* second)
{
    DirtySDK::ds_strnzcpy(record->first, first, 0x80);
    DirtySDK::ds_strnzcpy(record->second, second, 0x20);
}

// From src/ThirdParty_DirtySDK/0x00A1D8D0_FUN_00A1D8D0.cpp
namespace DirtySDK
{
int ds_snzprintf(char*, int, const char*, ...);
char* ds_strnzcpy(char*, const char*, size_t);
int ProtoHttpUrlEncodeStrParm(char*, int, const char*, const char*);
int ProtoHttpGet(void*, const char*, int);
}
// Starts a directory request using the given persona and optional game.
// FUNCTION: 0x00A1D8D0
void FUN_00A1D8D0(char* p, const char* persona, const char* game)
{
    int storage[64];
    char* url = (char*)storage;
    if (*(int*)(p + 0x62ee0) == 0) {
        memset(p + 0x1cc, 0, 0x31580);
        *(int*)(p + 0x62e9c) = 0;
        DirtySDK::ds_snzprintf(url, 256, "%s?site=easo&cmd=%s&lkey=%s", p + 0xc, "dir", p + 0x10c);
        DirtySDK::ProtoHttpUrlEncodeStrParm(url, 256, "&pers=", persona);
        if (game) {
            DirtySDK::ds_strnzcpy(p + 0x62ea0, game, 0x40);
            DirtySDK::ProtoHttpUrlEncodeStrParm(url, 256, "&game=", game);
        }
        if (DirtySDK::ProtoHttpGet(*(void**)p, url, 0) >= 0)
            *(int*)(p + 0x62ee0) = 1;
    }
}

// From src/ThirdParty_DirtySDK/0x00A1DD60_FUN_00A1DD60.cpp
namespace DirtySDK
{
int ds_snzprintf(char*, int, const char*, ...);
int ProtoHttpUrlEncodeStrParm(char*, int, const char*, const char*);
int ProtoHttpUrlEncodeIntParm(char*, int, const char*, int);
int ProtoHttpPost(void*, const char*, const char*, int, int);
}
__forceinline char* FindRecord(char* p, int id)
{
    for (int i = 0; i < *(int*)(p + 0x22c); ++i) {
        if (*(int*)(p + 0x3cc + i * 0x194) == id)
            return p + 0x23c + i * 0x194;
    }
    return 0;
}
// Finds a record by ID and posts a deletion request.
// FUNCTION: 0x00A1DD60
void FUN_00A1DD60(char* p, int id)
{
    int storage[128];
    char* buf = (char*)storage;
    if (*(int*)(p + 0x62ee0) == 0) {
        char* entry = FindRecord(p, id);
        if (entry) {
            memcpy(p + 0x62ccc, entry, 0x194);
            *(int*)(p + 0x62e60) = id;
            *(int*)(p + 0x62e9c) = 0;
            DirtySDK::ds_snzprintf(buf, 512, "%s?site=easo&cmd=%s&lkey=%s", p + 0xc, "del", p + 0x10c);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, 512, "&name=", entry);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, 512, "&type=", entry + 0x140);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, 512, "&game=", entry + 0x100);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, 512, "&pers=", p + 0x1cc);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, 512, "&idnt=", entry + 0x150);
            DirtySDK::ProtoHttpUrlEncodeIntParm(buf, 512, "&vers=", *(int*)(p + 0x62e54));
            if (DirtySDK::ProtoHttpPost(*(void**)p, buf, 0, 0, 0) >= 0)
                *(int*)(p + 0x62ee0) = 7;
        }
    }
}

// From src/ThirdParty_DirtySDK/0x00A1DF70_FUN_00A1DF70.cpp

struct DirtySDKObject {
    char pad0[0x62ee0];
    int unk62ee0;
};

// FUNCTION: 0x00A1DF70
int FUN_00A1DF70(DirtySDKObject* param_1)
{
    if (param_1->unk62ee0 != 0)
        return 0;
    return -1;
}

// From src/ThirdParty_DirtySDK/0x00A1DFE0_FUN_00A1DFE0.cpp
int DirtyMemGroupQuery();
namespace FESL
{
void* __cdecl Alloc(unsigned int size, unsigned int memtag, int group);
}
// Forwards allocation of a zeroed DirtySDK object.
// FUNCTION: 0x00A1DFE0
void* FUN_00A1DFE0()
{
    int group = DirtyMemGroupQuery();
    void* result = FESL::Alloc(0x3c, 0x70666c74, group);
    if (result == 0)
        return 0;
    memset(result, 0, 0x3c);
    *(int*)result = group;
    *((unsigned char*)result + 0x0c) = 0;
    return result;
}

// From src/ThirdParty_DirtySDK/0x00A1E1D0_FUN_00A1E1D0.cpp
namespace DirtySDK
{
char* ds_strnzcpy(char*, const char*, size_t);
}
// Masks non-space characters or copies the stored text.
// FUNCTION: 0x00A1E1D0
void FUN_00A1E1D0(char* object, int mode, char* text)
{
    if (mode == 1) {
        while (*text) {
            *text = *text == ' ' ? ' ' : '*';
            ++text;
        }
    } else if (mode == 2) {
        if (!object[12])
            DirtySDK::ds_strnzcpy(text, "@/&!", 5);
        else
            DirtySDK::ds_strnzcpy(text, object + 12, 32);
    }
}

// From src/ThirdParty_DirtySDK/0x00A1C8F0_FUN_00A1C8F0.cpp
namespace DirtySDK {

struct LockerFile {
    char pad00[0x190];
    int id;
};

struct LockerApi {
    char pad00[0x22c];
    int count;
    char pad230[0xc];
    LockerFile files[1];
};

// Finds a file entry in LockerApi's directory by id, optionally writing its index.
// FUNCTION: 0x00A1C8F0
static LockerFile* FUN_00A1C8F0(LockerApi* api, int id, int* pIndex) {
    for (int i = 0; i < api->count; ++i) {
        if (api->files[i].id == id) {
            if (pIndex != 0) {
                *pIndex = i;
            }
            return &api->files[i];
        }
    }
    return 0;
}

LockerFile* LockerApiFindFile_Caller(LockerApi* api, int id, int* pIndex) {
    return FUN_00A1C8F0(api, id, pIndex);
}

}
