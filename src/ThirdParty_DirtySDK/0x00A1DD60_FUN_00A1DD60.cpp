#include <string.h>
namespace DirtySDK {
int ds_snzprintf(char*, int, const char*, ...);
int ProtoHttpUrlEncodeStrParm(char*, int, const char*, const char*);
int ProtoHttpUrlEncodeIntParm(char*, int, const char*, int);
int ProtoHttpPost(void*, const char*, const char*, int, int);
}
__forceinline char* FindRecord(char* p, int id) {
    for (int i = 0; i < *(int*)(p + 0x22c); ++i) {
        if (*(int*)(p + 0x3cc + i * 0x194) == id) return p + 0x23c + i * 0x194;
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





