#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"

int __cdecl FUN_00A1E0B0(void* ctx, unsigned index);
void __cdecl FUN_00A1E1D0(void* object, int mode, char* text);

namespace DirtySDK {

struct LockerFile {
    char name[0x80];
    char desc[0x80];
    char game[0x40];
    char type[0x10];
    char idnt[0x14];
    char pad164[0x14];
    int attr;
    int size;
    int locs;
    int perm;
    int vers;
    int date;
    int id;
};

struct LockerApi {
    ProtoHttpRef* http;         // 0x00000
    void* filter;               // 0x00004
    int memGroup;               // 0x00008
    char url[0x100];            // 0x0000c
    char lkey[0x80];            // 0x0010c
    char pers[0x20];            // 0x0018c
    char curPers[0x20];         // 0x001ac
    char pad1cc[0x62ccc - 0x1cc];
    LockerFile curFile;         // 0x62ccc
    int curFileId;              // 0x62e60
    int curAttr;                // 0x62e64
    int overwrite;              // 0x62e68
    int filterMode;             // 0x62e6c
    int filterReqId;            // 0x62e70
    char pad62e74[0x10];        // 0x62e74
    int totalSize;              // 0x62e84
    char pad62e88[0x18];        // 0x62e88
    char gameFilter[0x40];      // 0x62ea0
    int state;                  // 0x62ee0
    char xmlBuf[0x20000];       // 0x62ee4
    char metaBuf[0x800];        // 0x82ee4
};

static int FUN_00A1CD80(LockerApi* api) {
    int urlBuf[0x100];
    char* url = (char*)urlBuf;
    int attr = api->curAttr;
    if (attr == -1) {
        attr = api->curFile.attr;
    }
    ds_snzprintf(url, 0x400, "%s?site=easo&cmd=%s&lkey=%s", api->url, "nfo", api->lkey);
    ProtoHttpUrlEncodeStrParm(url, 0x400, "&name=", api->curFile.name);
    ProtoHttpUrlEncodeStrParm(url, 0x400, "&type=", api->curFile.type);
    ProtoHttpUrlEncodeStrParm(url, 0x400, "&game=", api->curFile.game);
    ProtoHttpUrlEncodeIntParm(url, 0x400, "&attr=", attr);
    ProtoHttpUrlEncodeStrParm(url, 0x400, "&idnt=", api->curFile.idnt);
    ProtoHttpUrlEncodeIntParm(url, 0x400, "&vers=", api->curFile.vers);
    ProtoHttpUrlEncodeIntParm(url, 0x400, "&perm=", api->curFile.perm);
    if (api->curFile.desc[0] != '\0') {
        ProtoHttpUrlEncodeStrParm(url, 0x400, "&desc=", api->curFile.desc);
    }
    if (ProtoHttpPost(api->http, url, 0, 0, 0) < 0) {
        return -1;
    }
    api->state = 2;
    return 0;
}

static int FUN_00A1CEE0(LockerApi* api) {
    int urlBuf[0x300];
    char* url = (char*)urlBuf;
    ds_snzprintf(url, 0xc00, "%s?site=easo&cmd=%s&lkey=%s", api->url, "put", api->lkey);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&name=", api->curFile.name);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&desc=", api->curFile.desc);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&type=", api->curFile.type);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&idnt=", api->curFile.idnt);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&perm=", api->curFile.perm);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&attr=", api->curAttr);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&locs=", api->curFile.locs);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&pers=", api->curPers);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&vers=", api->curFile.vers);
    ds_strnzcat(url, api->metaBuf, 0xc00);
    if (api->overwrite != 0) {
        ProtoHttpUrlEncodeIntParm(url, 0xc00, "&over=", 1);
    }
    if (api->gameFilter[0] != '\0') {
        ProtoHttpUrlEncodeStrParm(url, 0xc00, "&game=", api->gameFilter);
    }
    api->totalSize = api->curFile.size;
    if (ProtoHttpPost(api->http, url, 0, api->curFile.size, 0) < 0) {
        return -1;
    }
    api->state = 5;
    return 0;
}

// Polls the profanity filter request, masks the description if flagged, and dispatches nfo or put POST.
// FUNCTION: 0x00A1D0B0
static int FUN_00A1D0B0(LockerApi* api) {
    int res = FUN_00A1E0B0(api->filter, api->filterReqId);
    if (res != -3) {
        if (res != -1) {
            if (res == 1) {
                FUN_00A1E1D0(api->filter, api->filterMode, api->curFile.desc);
            }
            if (api->state == 3) {
                return FUN_00A1CD80(api);
            }
            if (api->state == 6) {
                return FUN_00A1CEE0(api);
            }
        } else {
            return 0;
        }
    }
    return -1;
}

void LockerApiUpdate_Caller(LockerApi* api) {
    if (api->state != 0) {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) == 0) {
            int r = 0;
            if (api->state == 3 || api->state == 6) {
                r = FUN_00A1D0B0(api);
            }
            if (r != 0) {
                api->state = 0;
            }
        }
    }
}

}
