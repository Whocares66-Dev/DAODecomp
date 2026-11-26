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

// Receives HTTP response body into xmlBuf and checks the LOCKER XML error status when complete.
// FUNCTION: 0x00A1C980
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
    if (done == 0) {
        return 0;
    }
    int code = (ProtoHttpStatus(api->http, 0x636f6465, 0, 0) / 100) * 100;
    if (done >= 0 && code == 200) {
        if (api->bodySize > 0 && api->recvPos == api->bodySize) {
            if (api->bodySize < 0x20000) {
                api->xmlBuf[api->bodySize] = 0;
            } else {
                api->xmlBuf[0x1ffff] = 0;
            }
            return FUN_00A1C930(api, 0) != 0 ? -1 : 4;
        }
        return 0;
    }
    api->error = 1;
    return -1;
}

int LockerApiRecv_Caller(LockerApi* api) {
    int res = FUN_00A1C980(api);
    if (res > 0) {
        api->state = 0;
    }
    return res;
}

}
