#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"

int __cdecl FUN_00A1E020(void* context, const char* value, int* out);

namespace DirtySDK {

struct LockerFileInfo {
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
};

struct LockerFile {
    LockerFileInfo info;
    int date;
    int id;
};

struct LockerApiRef {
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
    char pad62e88[0x14];        // 0x62e88
    int error;                  // 0x62e9c
    char gameFilter[0x40];      // 0x62ea0
    int state;                  // 0x62ee0
    char xmlBuf[0x20000];       // 0x62ee4
    char metaBuf[0x800];        // 0x82ee4
};

static int FUN_00A1CEE0(LockerApiRef* api) {
    int urlBuf[0x300];
    char* url = (char*)urlBuf;
    ds_snzprintf(url, 0xc00, "%s?site=easo&cmd=%s&lkey=%s", api->url, "put", api->lkey);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&name=", api->curFile.info.name);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&desc=", api->curFile.info.desc);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&type=", api->curFile.info.type);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&idnt=", api->curFile.info.idnt);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&perm=", api->curFile.info.perm);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&attr=", api->curAttr);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&locs=", api->curFile.info.locs);
    ProtoHttpUrlEncodeStrParm(url, 0xc00, "&pers=", api->curPers);
    ProtoHttpUrlEncodeIntParm(url, 0xc00, "&vers=", api->curFile.info.vers);
    ds_strnzcat(url, api->metaBuf, 0xc00);
    if (api->overwrite != 0) {
        ProtoHttpUrlEncodeIntParm(url, 0xc00, "&over=", 1);
    }
    if (api->gameFilter[0] != '\0') {
        ProtoHttpUrlEncodeStrParm(url, 0xc00, "&game=", api->gameFilter);
    }
    api->totalSize = api->curFile.info.size;
    if (ProtoHttpPost(api->http, url, 0, api->curFile.info.size, 0) < 0) {
        return -1;
    }
    api->state = 5;
    return 0;
}

// FUNCTION: 0x00A1DC20
void __cdecl LockerApiStartUpload(LockerApiRef* api, const LockerFileInfo* file, const char* pers, int overwrite, const char* metaData) {
    if (api->state == 0) {
        api->curFile.info = *file;
        memset(api->metaBuf, 0, sizeof(api->metaBuf));
        if (metaData != 0) {
            ds_strnzcpy(api->metaBuf, metaData, sizeof(api->metaBuf));
        }
        api->error = 0;
        api->curAttr = file->attr | 0x10000;
        if (pers != 0) {
            ds_strnzcpy(api->curPers, pers, sizeof(api->curPers));
        } else {
            ds_strnzcpy(api->curPers, api->pers, sizeof(api->curPers));
        }
        api->overwrite = overwrite;
        if (api->curFile.info.desc[0] == '\0') {
            FUN_00A1CEE0(api);
        } else {
            if (FUN_00A1E020(api->filter, api->curFile.info.desc, &api->filterReqId) == -1) {
                api->state = 6;
            }
        }
    }
}

}
