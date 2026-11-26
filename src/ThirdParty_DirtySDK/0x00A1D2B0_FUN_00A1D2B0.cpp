#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK {

struct LockerFile {
    int name[0x80 / 4];
    int desc[0x80 / 4];
    int game[0x40 / 4];
    int type[0x10 / 4];
    int idnt[0x14 / 4];
    int pad164[0x14 / 4];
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
    ProtoHttpRef* http;         // 0x00000
    char pad04[0x1a8];
    char persona[0x20];         // 0x001ac
    LockerDirectory directory;  // 0x001cc
    LockerDirectory metaDirectory;
    LockerFile curFile;         // 0x62ccc
    int curFileId;              // 0x62e60
    char pad62e64[0x10];        // 0x62e64
    void (*eventCb)(LockerApi*, int, LockerFile*, void*); // 0x62e74
    void* eventUser;            // 0x62e78
    int maxWrite;               // 0x62e7c
    int writePos;               // 0x62e80
    int totalWrite;             // 0x62e84
    int recvPos;                // 0x62e88
    int bodySize;               // 0x62e8c
    char pad62e90[0xc];         // 0x62e90
    int error;                  // 0x62e9c
    char pad62ea0[0x40];        // 0x62ea0
    int state;                  // 0x62ee0
    char xmlBuf[0x20000];       // 0x62ee4
};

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

// Polls an upload transfer and updates or appends the uploaded LOCKER.FILE entry in the directory.
// FUNCTION: 0x00A1D2B0
static int FUN_00A1D2B0(LockerApi* api) {
    int res = FUN_00A1C980(api);
    if (res == -1) {
        return res;
    }
    int rem = api->totalWrite - api->writePos;
    if (rem > api->maxWrite) {
        rem = api->maxWrite;
    }
    if (rem > 0) {
        api->eventCb(api, 2, &api->curFile, api->eventUser);
    }
    if (api->writePos < api->totalWrite) {
        return res;
    }
    if (res == 4 && strcmp(api->persona, api->directory.pers) == 0) {
        const char* xml = 0;
        FUN_00A1C930(api, &xml);
        const char* fileXml = XmlFind(xml, "LOCKER.FILE");
        if (fileXml != 0) {
            LockerFile file;
            FUN_00A1CAA0(&file, fileXml, api->directory.numFiles);
            int i;
            for (i = 0; i < api->directory.numFiles; ++i) {
                LockerFile* p = &api->directory.files[i];
                if (strcmp((const char*)file.name, (const char*)p->name) == 0 &&
                    strcmp((const char*)file.type, (const char*)p->type) == 0 &&
                    strcmp((const char*)file.game, (const char*)p->game) == 0 &&
                    ds_stricmp((const char*)file.idnt, (const char*)p->idnt) == 0 &&
                    file.perm == p->perm) {
                    file.id = i;
                    break;
                }
            }
            if (i < api->directory.maxFiles) {
                api->directory.files[i] = file;
                if (i == api->directory.numFiles) {
                    api->directory.numFiles++;
                }
                return 1;
            }
        }
    }
    return res;
}

void LockerApiUpdate_Caller(LockerApi* api) {
    if (api->state != 0) {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) == 0) {
            int r = 0;
            if (api->state == 5) {
                r = FUN_00A1D2B0(api);
            }
            if (r != 0) {
                api->state = 0;
            }
        }
    }
}

}
