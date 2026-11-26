#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Xml.h"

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

struct LockerDirectory {
    char pers[0x20];
    char game[0x40];
    int numFiles;
    int maxFiles;
    int numBytes;
    int maxBytes;
    LockerFile files[500];
};

struct LockerApi {
    ProtoHttpRef* http;
    char pad04[0x1c8];
    LockerDirectory directory;
    LockerDirectory metaDirectory;
    LockerFile curFile;
    int curFileId;
    char pad62e64[0x62e88 - 0x62e64];
    int recvPos;
    int bodySize;
    char pad62e90[0xc];
    int error;
    char pad62ea0[0x40];
    int state;
    char xmlBuf[0x20000];
};

static LockerFile* FUN_00A1C8F0(LockerApi* api, int id, int* pIndex) {
    for (int i = 0; i < api->directory.numFiles; ++i) {
        if (api->directory.files[i].id == id) {
            if (pIndex != 0) {
                *pIndex = i;
            }
            return &api->directory.files[i];
        }
    }
    return 0;
}

static int FUN_00A1C930(LockerApi* api, const char** ppXml) {
    const char* xml = XmlFind(api->xmlBuf, "LOCKER");
    if (xml == 0) {
        api->error = 1;
        return 1;
    }
    if (ppXml != 0) {
        *ppXml = xml;
    }
    api->error = XmlAttribGetInteger(xml, "error", 1);
    return api->error;
}

static int FUN_00A1C980(LockerApi* api) {
    if (api->bodySize == 0) {
        int res = ProtoHttpStatus(api->http, 0x626f6479, 0, 0);
        if (res > 0x20000) {
            api->error = 100;
            return -1;
        }
        if (res > 0) {
            api->bodySize = res;
        }
    }
    if (api->recvPos < api->bodySize) {
        int res = ProtoHttpRecv(api->http, api->xmlBuf + api->recvPos, 1, api->bodySize - api->recvPos);
        if (res > 0) {
            api->recvPos += res;
        }
    }
    int done = ProtoHttpStatus(api->http, 0x646f6e65, 0, 0);
    if (done != 0) {
        int code = ProtoHttpStatus(api->http, 0x636f6465, 0, 0);
        if (done < 0 || (code / 100) * 100 != 200) {
            api->error = 1;
            return -1;
        }
        if (api->bodySize > 0 && api->recvPos == api->bodySize) {
            if (api->bodySize < 0x20000) {
                api->xmlBuf[api->bodySize] = 0;
            } else {
                api->xmlBuf[0x1ffff] = 0;
            }
            return FUN_00A1C930(api, 0) != 0 ? -1 : 4;
        }
    }
    return 0;
}

// Completes a delete request, removing the deleted file entry from the directory and reindexing.
// FUNCTION: 0x00A1D510
static int FUN_00A1D510(LockerApi* api) {
    int index = 0;
    int res = FUN_00A1C980(api);
    if (res > 0) {
        LockerFile* file = FUN_00A1C8F0(api, api->curFileId, &index);
        if (index != api->directory.numFiles - 1) {
            memmove(file, file + 1, (api->directory.numFiles - index - 1) * sizeof(LockerFile));
            for (int i = 0; i < api->directory.numFiles - 1; ++i) {
                api->directory.files[i].id = i;
            }
        }
        api->directory.numFiles--;
        res = 1;
    }
    return res;
}

void LockerApiUpdate_Caller(LockerApi* api) {
    if (api->state != 0) {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) == 0) {
            int r = 0;
            if (api->state == 7) {
                r = FUN_00A1D510(api);
            }
            if (r != 0) {
                api->state = 0;
            }
        }
    }
}

}
