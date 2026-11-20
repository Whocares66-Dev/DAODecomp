#include <string.h>
namespace DirtySDK {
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

