#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK {

struct LockerFile {
    char name[0x80];
    char desc[0x80];
    char game[0x40];
    char type[0x10];
    char idnt[0x28];
    int size;
    int vers;
    int attr;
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
    ProtoHttpRef* http;
    char pad04[0x1c8];
    LockerDirectory directory;
    LockerDirectory metaDirectory;
    char pad62ccc[0x62e88 - 0x62ccc];
    int recvPos;
    int bodySize;
    char pad62e90[0xc];
    int error;
    char pad62ea0[0x40];
    int state;
    char xmlBuf[0x20000];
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
    file->perm = XmlAttribGetInteger(xml, "perm", 0);
    file->size = XmlAttribGetInteger(xml, "size", 0);
    file->vers = XmlAttribGetInteger(xml, "vers", 0);
    file->attr = XmlAttribGetInteger(xml, "attr", 0);
    file->locs = XmlAttribGetInteger(xml, "locs", 0);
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

// Receives HTTP response and parses the Locker directory XML; clears directory on parse failure.
// FUNCTION: 0x00A1CD40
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

void LockerApiUpdate_Caller(LockerApi* api) {
    if (api->state != 0) {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) == 0) {
            int r = 0;
            if (api->state == 1) {
                r = FUN_00A1CD40(api);
            } else if (api->state == 2) {
                r = FUN_00A1D5B0(api);
            }
            if (r != 0) {
                api->state = 0;
            }
        }
    }
}

}
