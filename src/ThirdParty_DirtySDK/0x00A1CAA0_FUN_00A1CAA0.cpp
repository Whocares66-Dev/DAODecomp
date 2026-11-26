#include <string.h>
#include "DirtySDK/Util.h"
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
    void* http;
    char pad04[0x1c8];
    LockerDirectory directory;
    LockerDirectory metaDirectory;
    char pad62ccc[0x62e9c - 0x62ccc];
    int error;
    char pad62ea0[0x44];
    char xmlBuf[0x20000];
};

// Parses a LOCKER.FILE XML node's attributes into a LockerFile entry and assigns its index id.
// FUNCTION: 0x00A1CAA0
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

int FUN_00A1CBA0(LockerDirectory* dir, LockerApi* api) {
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

}
