#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"
#include "DirtySDK/Xml.h"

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
    int vers;
    int attr;
    int size;
    int locs;
    int perm;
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
    ProtoHttpRef* http;         // 0x00000
    void* filter;               // 0x00004
    int memGroup;               // 0x00008
    char url[0x100];            // 0x0000c
    char lkey[0x80];            // 0x0010c
    char pers[0x20];            // 0x0018c
    char curPers[0x20];         // 0x001ac
    LockerDirectory directory;  // 0x001cc
    LockerDirectory metaDirectory; // 0x3174c
    LockerFile curFile;         // 0x62ccc
    int curFileId;              // 0x62e60
    int curAttr;                // 0x62e64
    int overwrite;              // 0x62e68
    int filterMode;             // 0x62e6c
    int filterReqId;            // 0x62e70
    void (__cdecl* eventCb)(LockerApi*, int, LockerFile*, void*); // 0x62e74
    void* eventUser;            // 0x62e78
    int chunkSize;              // 0x62e7c
    int sentSize;               // 0x62e80
    int totalSize;              // 0x62e84
    int recvPos;                // 0x62e88
    int bodySize;               // 0x62e8c
    char pad62e90[8];           // 0x62e90
    int lastEvent;              // 0x62e98
    int error;                  // 0x62e9c
    char gameFilter[0x40];      // 0x62ea0
    int state;                  // 0x62ee0
    char xmlBuf[0x20000];       // 0x62ee4
    char metaBuf[0x800];        // 0x82ee4
};

static inline LockerFile* FUN_00A1C8F0(LockerApi* api, int id, int* pIndex) {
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

static void FUN_00A1CAA0(LockerFile* file, const char* xml, int idx) {
    file->id = idx;
    file->date = XmlAttribGetInteger(xml, "date", 0);
    XmlAttribGetString(xml, "name", (unsigned char*)file->name, sizeof(file->name), (const unsigned char*)"");
    XmlAttribGetString(xml, "desc", (unsigned char*)file->desc, sizeof(file->desc), (const unsigned char*)"");
    XmlAttribGetString(xml, "game", (unsigned char*)file->game, sizeof(file->game), (const unsigned char*)"");
    XmlAttribGetString(xml, "type", (unsigned char*)file->type, sizeof(file->type), (const unsigned char*)"");
    XmlAttribGetString(xml, "idnt", (unsigned char*)file->idnt, sizeof(file->idnt), (const unsigned char*)"");
    file->vers = XmlAttribGetInteger(xml, "vers", 0);
    file->attr = XmlAttribGetInteger(xml, "attr", 0);
    file->size = XmlAttribGetInteger(xml, "size", 0);
    file->locs = XmlAttribGetInteger(xml, "locs", 0);
    file->perm = XmlAttribGetInteger(xml, "perm", 0);
}

static int FUN_00A1CBA0(LockerDirectory* dir, LockerApi* api) {
    int gameBuf[8];
    int persBuf[8];
    const char* xml = XmlFind(api->xmlBuf, "LOCKER");
    if (xml == 0) {
        api->error = 1;
        return -1;
    }
    api->error = XmlAttribGetInteger(xml, "error", 1);
    if (api->error != 0) {
        return -1;
    }
    int numFiles = XmlAttribGetInteger(xml, "numFiles", 0);
    int maxFiles = XmlAttribGetInteger(xml, "maxFiles", 0);
    int numBytes = XmlAttribGetInteger(xml, "numBytes", 0);
    int maxBytes = XmlAttribGetInteger(xml, "maxBytes", 0);
    XmlAttribGetString(xml, "game", (unsigned char*)gameBuf, 32, (const unsigned char*)"");
    XmlAttribGetString(xml, "pers", (unsigned char*)persBuf, 32, (const unsigned char*)"");
    if (numFiles > 500) {
        numFiles = 500;
    }
    if (maxFiles == 0) {
        maxFiles = 500;
    }
    dir->numFiles = numFiles;
    dir->maxFiles = maxFiles;
    dir->numBytes = numBytes;
    dir->maxBytes = maxBytes;
    ds_strnzcpy(dir->game, (const char*)gameBuf, 0x40);
    ds_strnzcpy(dir->pers, (const char*)persBuf, 0x20);
    const char* fileXml = XmlFind(xml, "LOCKER.FILE");
    if (fileXml != 0) {
        int i;
        for (i = 0; i < numFiles; ++i) {
            FUN_00A1CAA0(&dir->files[i], fileXml, i);
            fileXml = (const char*)XmlNext((unsigned char*)fileXml);
            if (fileXml == 0) {
                break;
            }
        }
        if (i != numFiles - 1) {
            api->error = 100;
            return -1;
        }
    }
    return 0;
}

static int FUN_00A1CD40(LockerApi* api) {
    int res = FUN_00A1C980(api);
    if (res <= 0) {
        return res;
    }
    if (FUN_00A1CBA0(&api->directory, api) < 0) {
        memset(&api->directory, 0, sizeof(api->directory));
        return -1;
    }
    return 1;
}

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

static int FUN_00A1D120(LockerApi* api) {
    int res = FUN_00A1C980(api);
    if (res == 0) {
        return 0;
    }
    if (res == 4) {
        const char* xml = XmlFind(api->xmlBuf, "LOCKER.FILE");
        if (xml != 0) {
            LockerFile* file = FUN_00A1C8F0(api, api->curFileId, 0);
            int prevLocs = file->locs;
            FUN_00A1CAA0(file, xml, api->curFileId);
            if (file->locs != prevLocs) {
                res = 1;
            }
        }
    }
    return res;
}

static int FUN_00A1D1C0(LockerApi* api) {
    int code = ProtoHttpStatus(api->http, 0x636f6465, 0, 0);
    if (code != -1) {
        if (code != 200) {
            switch (code) {
                case 401:
                    api->error = 8;
                    break;
                case 404:
                    api->error = 7;
                    break;
                default:
                    api->error = 1;
                    break;
            }
            return -1;
        }
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) != 0) {
            return 1;
        }
        if (api->recvPos < api->bodySize) {
            api->eventCb(api, 3, &api->curFile, api->eventUser);
            return 0;
        }
        int done = ProtoHttpStatus(api->http, 0x646f6e65, 0, 0);
        if (done != 0) {
            if (done >= 0 && api->recvPos == api->bodySize) {
                return 4;
            }
            api->error = 1;
            return -1;
        }
    }
    return 0;
}

static int FUN_00A1D2B0(LockerApi* api) {
    int res = FUN_00A1C980(api);
    if (res == -1) {
        return -1;
    }
    int rem = api->totalSize - api->sentSize;
    if (rem > api->chunkSize) {
        rem = api->chunkSize;
    }
    if (rem > 0) {
        api->eventCb(api, 2, &api->curFile, api->eventUser);
    }
    if (api->sentSize < api->totalSize) {
        return res;
    }
    if (res == 4 && strcmp(api->curPers, api->directory.pers) == 0) {
        const char* xml = 0;
        FUN_00A1C930(api, &xml);
        const char* fileXml = XmlFind(xml, "LOCKER.FILE");
        if (fileXml != 0) {
            LockerFile temp;
            FUN_00A1CAA0(&temp, fileXml, api->directory.numFiles);
            int i;
            for (i = 0; i < api->directory.numFiles; ++i) {
                if (strcmp(temp.name, api->directory.files[i].name) == 0 &&
                    strcmp(temp.type, api->directory.files[i].type) == 0 &&
                    strcmp(temp.game, api->directory.files[i].game) == 0 &&
                    ds_stricmp(temp.idnt, api->directory.files[i].idnt) == 0 &&
                    temp.size == api->directory.files[i].size) {
                    temp.id = i;
                    break;
                }
            }
            if (i < api->directory.maxFiles) {
                api->directory.files[i] = temp;
                if (i == api->directory.numFiles) {
                    api->directory.numFiles++;
                }
                return 1;
            }
        }
    }
    return res;
}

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

static int FUN_00A1D5B0(LockerApi* api) {
    int res = FUN_00A1C980(api);
    if (res > 0) {
        if (FUN_00A1CBA0(&api->metaDirectory, api) < 0) {
            memset(&api->metaDirectory, 0, sizeof(api->metaDirectory));
            return -1;
        }
        res = 4;
    }
    return res;
}

// Polls the active LockerApi HTTP/filter operation, updates directory byte totals on completion, and notifies the callback.
// FUNCTION: 0x00A1D5F0
void __cdecl FUN_00A1D5F0(LockerApi* api) {
    int event = 0;
    if (api->state != 0) {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) == 0) {
            switch (api->state) {
                case 1:
                    event = FUN_00A1CD40(api);
                    break;
                case 2:
                    event = FUN_00A1D120(api);
                    break;
                case 3:
                case 6:
                    event = FUN_00A1D0B0(api);
                    break;
                case 4:
                    event = FUN_00A1D1C0(api);
                    break;
                case 5:
                    event = FUN_00A1D2B0(api);
                    break;
                case 7:
                    event = FUN_00A1D510(api);
                    break;
                case 8:
                    event = FUN_00A1D5B0(api);
                    break;
                default:
                    break;
            }
        } else {
            event = -1;
            api->error = 101;
        }
        if (event != 0) {
            LockerFile* file = (api->state != 1) ? &api->curFile : 0;
            if (event == 1) {
                int total = 0;
                for (int i = 0; i < api->directory.numFiles; ++i) {
                    total += api->directory.files[i].size;
                }
                api->directory.numBytes = total;
            }
            api->eventCb(api, event, file, api->eventUser);
            api->state = 0;
            memset(&api->curFile, 0, sizeof(api->curFile));
            api->curFileId = -1;
            api->sentSize = 0;
            api->totalSize = 0;
            api->recvPos = 0;
            api->bodySize = 0;
        }
    }
    api->lastEvent = event;
}

}
