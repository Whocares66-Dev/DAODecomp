// TOOLCHAIN: rtm
// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT
#include "DirtySDK/LockerApi.h"
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProfanityFilter.h"
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Net.h"
#include <string.h>
#include <stddef.h>
#include "DirtySDK/Xml.h"
#include "DirtySDK/Util.h"

namespace DirtySDK
{
struct LockerApiRef
{
    ProtoHttpRef *http;                                                // 0x00000
    PfltContext *filter;                                               // 0x00004
    int memGroup;                                                      // 0x00008
    char url[0x100];                                                   // 0x0000c
    char lkey[0x80];                                                   // 0x0010c
    char pers[0x20];                                                   // 0x0018c
    char curPers[0x20];                                                // 0x001ac
    LockerDirectory directory;                                         // 0x001cc
    LockerDirectory metaDirectory;                                     // 0x3174c
    LockerFile curFile;                                                // 0x62ccc
    int curFileId;                                                     // 0x62e60
    int curAttr;                                                       // 0x62e64
    int overwrite;                                                     // 0x62e68
    int filterMode;                                                    // 0x62e6c
    int filterReqId;                                                   // 0x62e70
    LockerApiCallback eventCb;                                         // 0x62e74
    void *eventUser;                                                   // 0x62e78
    int chunkSize;                                                     // 0x62e7c
    int sentSize;                                                      // 0x62e80
    int totalSize;                                                     // 0x62e84
    int recvPos;                                                       // 0x62e88
    int bodySize;                                                      // 0x62e8c
    unsigned sort;                                                     // 0x62e90
    int direction;                                                     // 0x62e94
    int lastEvent;                                                     // 0x62e98
    int error;                                                         // 0x62e9c
    char gameFilter[0x40];                                             // 0x62ea0
    int state;                                                         // 0x62ee0
    char xmlBuf[0x20000];                                              // 0x62ee4
    char metaBuf[0x800];                                               // 0x82ee4
};

static void LockerApiDefaultCallback(LockerApiRef *, int, LockerFile *, void *)
{
}

static __forceinline LockerFile *FindLockerFile(LockerApiRef *api, int id)
{
    for (int i = 0; i < api->directory.numFiles; ++i)
    {
        if (api->directory.files[i].id == id)
            return &api->directory.files[i];
    }
    return 0;
}

// Compares two records using the selected sort field and direction.
// FUNCTION: 0x00A1C780
int FUN_00A1C780(void *context, const void *first, const void *second)
{
    const LockerApiRef *ctx = (const LockerApiRef *)context;
    const LockerFile *a = (const LockerFile *)first;
    const LockerFile *b = (const LockerFile *)second;
    int result;
    switch (ctx->sort)
    {
    case 0:
        result = DirtySDK::ds_stricmp(b->info.fileName, a->info.fileName);
        break;
    case 1:
        result = DirtySDK::ds_stricmp(b->info.gameName, a->info.gameName);
        break;
    case 2:
        result = DirtySDK::ds_stricmp(b->info.fileType, a->info.fileType);
        break;
    case 3:
        result = b->info.localSize - a->info.localSize;
        break;
    case 4:
        result = b->date - a->date;
        break;
    case 5:
        result = b->info.attributes - a->info.attributes;
        break;
    case 7:
        result = DirtySDK::ds_stricmp(b->info.identifier, a->info.identifier);
        break;
    case 6:
        result = a->info.permissions - b->info.permissions;
        break;
    default:
        result = 0;
        break;
    }
    return ctx->direction * result;
}

// Finds a file entry in LockerApiRef's directory by id, optionally writing its
// index.
// FUNCTION: 0x00A1C8F0
static LockerFile *FUN_00A1C8F0(LockerApiRef *api, int id, int *pIndex)
{
    for (int i = 0; i < api->directory.numFiles; ++i)
    {
        if (api->directory.files[i].id == id)
        {
            if (pIndex != 0)
            {
                *pIndex = i;
            }
            return &api->directory.files[i];
        }
    }
    return 0;
}

// Parses the LOCKER XML root tag and extracts the error attribute into
// api->error, optionally returning the LOCKER node pointer via ppXml.
// FUNCTION: 0x00A1C930
static int FUN_00A1C930(LockerApiRef *api, const char **ppXml)
{
    const char *xml = XmlFind(api->xmlBuf, "LOCKER");
    if (xml == 0)
    {
        api->error = 1;
        return 1;
    }
    if (ppXml != 0)
    {
        *ppXml = xml;
    }
    api->error = XmlAttribGetInteger(xml, "error", 1);
    return api->error;
}

// Receives HTTP response body into xmlBuf and checks the LOCKER XML error
// status when complete.
// FUNCTION: 0x00A1C980
static int FUN_00A1C980(LockerApiRef *api)
{
    const int capacity = sizeof(api->xmlBuf);
    if (api->bodySize == 0)
    {
        int res = ProtoHttpStatus(api->http, 'body', 0, 0);
        if (res > capacity)
        {
            api->error = 100;
            return -1;
        }
        if (res > 0)
        {
            api->bodySize = res;
        }
    }
    if (api->recvPos < api->bodySize)
    {
        int res = ProtoHttpRecv(api->http, api->xmlBuf + api->recvPos, 1, api->bodySize - api->recvPos);
        if (res > 0)
        {
            api->recvPos += res;
        }
    }
    int done = ProtoHttpStatus(api->http, 'done', 0, 0);
    if (done == 0)
    {
        return 0;
    }
    int code = (ProtoHttpStatus(api->http, 'code', 0, 0) / 100) * 100;
    if (done >= 0 && code == 200)
    {
        if (api->bodySize > 0 && api->recvPos == api->bodySize)
        {
            if (api->bodySize < capacity)
            {
                api->xmlBuf[api->bodySize] = 0;
            }
            else
            {
                api->xmlBuf[capacity - 1] = 0;
            }
            return FUN_00A1C930(api, 0) != 0 ? -1 : 4;
        }
        return 0;
    }
    api->error = 1;
    return -1;
}

// Parses a LOCKER.FILE XML node's attributes into a LockerFile entry and
// assigns its index id.
// FUNCTION: 0x00A1CAA0
static void FUN_00A1CAA0(LockerFile *file, const char *xml, int idx)
{
    file->id = idx;
    file->date = XmlAttribGetInteger(xml, "date", 0);
    XmlAttribGetString(xml, "name", file->info.fileName, sizeof(file->info.fileName), "");
    XmlAttribGetString(xml, "desc", file->info.description, sizeof(file->info.description), "");
    XmlAttribGetString(xml, "game", file->info.gameName, sizeof(file->info.gameName), "");
    XmlAttribGetString(xml, "type", file->info.fileType, sizeof(file->info.fileType), "");
    XmlAttribGetString(xml, "idnt", file->info.identifier, sizeof(file->info.identifier), "");
    file->info.version = XmlAttribGetInteger(xml, "vers", 0);
    file->info.attributes = XmlAttribGetInteger(xml, "attr", 0);
    file->info.fileSize = XmlAttribGetInteger(xml, "size", 0);
    file->info.localSize = XmlAttribGetInteger(xml, "locs", 0);
    file->info.permissions = XmlAttribGetInteger(xml, "perm", 0);
}

// Parses the LOCKER directory XML response and all LOCKER.FILE entries into
// dir.
static inline int ReadLockerError(LockerApiRef *api, const char **ppXml)
{
    const char *xml = XmlFind(api->xmlBuf, "LOCKER");
    if (xml == 0)
    {
        api->error = 1;
        return 1;
    }
    if (ppXml != 0)
    {
        *ppXml = xml;
    }
    api->error = XmlAttribGetInteger(xml, "error", 1);
    return api->error;
}

// Parses the LOCKER directory XML response and all LOCKER.FILE entries into
// dir.
// FUNCTION: 0x00A1CBA0
static int FUN_00A1CBA0(LockerDirectory *dir, LockerApiRef *api)
{
    char gameBuf[32];
    char persBuf[32];
    const char *xml;
    if (ReadLockerError(api, &xml) != 0)
    {
        return -1;
    }
    int numFiles = XmlAttribGetInteger(xml, "numFiles", 0);
    int maxFiles = XmlAttribGetInteger(xml, "maxFiles", 0);
    int numBytes = XmlAttribGetInteger(xml, "numBytes", 0);
    int maxBytes = XmlAttribGetInteger(xml, "maxBytes", 0);
    XmlAttribGetString(xml, "game", gameBuf, sizeof(gameBuf), "");
    XmlAttribGetString(xml, "pers", persBuf, sizeof(persBuf), "");
    if (numFiles > 500)
    {
        numFiles = 500;
    }
    if (maxFiles == 0)
    {
        maxFiles = 500;
    }
    dir->numFiles = numFiles;
    dir->maxFiles = maxFiles;
    dir->numBytes = numBytes;
    dir->maxBytes = maxBytes;
    ds_strnzcpy(dir->game, gameBuf, sizeof(dir->game));
    ds_strnzcpy(dir->pers, persBuf, sizeof(dir->pers));
    const char *fileXml = XmlFind(xml, "LOCKER.FILE");
    if (fileXml != 0)
    {
        int i;
        for (i = 0; i < numFiles; ++i)
        {
            FUN_00A1CAA0(&dir->files[i], fileXml, i);
            fileXml = XmlNext(fileXml);
            if (fileXml == 0)
            {
                break;
            }
        }
        if (i != numFiles - 1)
        {
            api->error = 100;
            return -1;
        }
    }
    return 0;
}

// Receives HTTP response and parses the Locker directory XML; clears directory
// on parse failure.
// FUNCTION: 0x00A1CD40
static int FUN_00A1CD40(LockerApiRef *api)
{
    int res = FUN_00A1C980(api);
    if (res <= 0)
    {
        return res;
    }
    if (FUN_00A1CBA0(&api->directory, api) < 0)
    {
        memset(&api->directory, 0, sizeof(api->directory));
        return -1;
    }
    return 1;
}

// Formats and sends the HTTP POST "nfo" request to update file metadata in the
// locker.
// FUNCTION: 0x00A1CD80
static int FUN_00A1CD80(LockerApiRef *api)
{
    char url[1024];
    int attr = api->curAttr;
    if (attr == -1)
    {
        attr = api->curFile.info.attributes;
    }
    ds_snzprintf(url, sizeof(url), "%s?site=easo&cmd=%s&lkey=%s", api->url, "nfo", api->lkey);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&name=", api->curFile.info.fileName);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&type=", api->curFile.info.fileType);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&game=", api->curFile.info.gameName);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&attr=", attr);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&idnt=", api->curFile.info.identifier);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&vers=", api->curFile.info.version);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&perm=", api->curFile.info.permissions);
    if (api->curFile.info.description[0] != '\0')
    {
        ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&desc=", api->curFile.info.description);
    }
    if (ProtoHttpPost(api->http, url, 0, 0, 0) < 0)
    {
        return -1;
    }
    api->state = 2;
    return 0;
}

// FUNCTION: 0x00A1CEE0
static int FUN_00A1CEE0(LockerApiRef *api)
{
    char url[3072];
    ds_snzprintf(url, sizeof(url), "%s?site=easo&cmd=%s&lkey=%s", api->url, "put", api->lkey);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&name=", api->curFile.info.fileName);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&desc=", api->curFile.info.description);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&type=", api->curFile.info.fileType);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&idnt=", api->curFile.info.identifier);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&perm=", api->curFile.info.permissions);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&attr=", api->curAttr);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&locs=", api->curFile.info.localSize);
    ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&pers=", api->curPers);
    ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&vers=", api->curFile.info.version);
    ds_strnzcat(url, api->metaBuf, sizeof(url));
    if (api->overwrite != 0)
    {
        ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&over=", 1);
    }
    if (api->gameFilter[0] != '\0')
    {
        ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&game=", api->gameFilter);
    }
    api->totalSize = api->curFile.info.fileSize;
    if (ProtoHttpPost(api->http, url, 0, api->curFile.info.fileSize, 0) < 0)
    {
        return -1;
    }
    api->state = 5;
    return 0;
}

// Polls the profanity filter request, masks the description if flagged, and
// dispatches nfo or put POST.
// FUNCTION: 0x00A1D0B0
static int FUN_00A1D0B0(LockerApiRef *api)
{
    int res = FUN_00A1E0B0(api->filter, api->filterReqId);
    if (res != -3)
    {
        if (res != -1)
        {
            if (res == 1)
            {
                FUN_00A1E1D0(api->filter, api->filterMode, api->curFile.info.description);
            }
            if (api->state == 3)
            {
                return FUN_00A1CD80(api);
            }
            if (api->state == 6)
            {
                return FUN_00A1CEE0(api);
            }
        }
        else
        {
            return 0;
        }
    }
    return -1;
}

// Polls an nfo update response and refreshes the matching directory entry from
// the returned LOCKER.FILE node.
static inline LockerFile *FindDirectoryFile(LockerApiRef *api, int id, int *pIndex)
{
    for (int i = 0; i < api->directory.numFiles; ++i)
    {
        if (api->directory.files[i].id == id)
        {
            if (pIndex != 0)
            {
                *pIndex = i;
            }
            return &api->directory.files[i];
        }
    }
    return 0;
}

// Polls an nfo update response and refreshes the matching directory entry from
// the returned LOCKER.FILE node.
// FUNCTION: 0x00A1D120
static int FUN_00A1D120(LockerApiRef *api)
{
    int res = FUN_00A1C980(api);
    if (res == 0)
    {
        return 0;
    }
    if (res == 4)
    {
        const char *xml = XmlFind(api->xmlBuf, "LOCKER.FILE");
        if (xml != 0)
        {
            LockerFile *file = FindDirectoryFile(api, api->curFileId, 0);
            int prevLocs = file->info.localSize;
            FUN_00A1CAA0(file, xml, api->curFileId);
            if (file->info.localSize != prevLocs)
            {
                res = 1;
            }
        }
    }
    return res;
}

// Polls an active LockerApiRef file transfer, dispatching progress events and
// handling HTTP completion/error codes.
// FUNCTION: 0x00A1D1C0
static int FUN_00A1D1C0(LockerApiRef *api)
{
    int code = ProtoHttpStatus(api->http, 'code', 0, 0);
    if (code != -1)
    {
        if (code != 200)
        {
            switch (code)
            {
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
        if (ProtoHttpStatus(api->http, 'time', 0, 0) != 0)
        {
            return 1;
        }
        if (api->recvPos < api->bodySize)
        {
            api->eventCb(api, 3, &api->curFile, api->eventUser);
            return 0;
        }
        int done = ProtoHttpStatus(api->http, 'done', 0, 0);
        if (done != 0)
        {
            if (done >= 0 && api->recvPos == api->bodySize)
            {
                return 4;
            }
            api->error = 1;
            return -1;
        }
    }
    return 0;
}

// Polls an upload transfer and updates or appends the uploaded LOCKER.FILE
// entry in the directory.
// FUNCTION: 0x00A1D2B0
static int FUN_00A1D2B0(LockerApiRef *api)
{
    int res = FUN_00A1C980(api);
    if (res == -1)
    {
        return res;
    }
    int rem = api->totalSize - api->sentSize;
    if (rem > api->chunkSize)
    {
        rem = api->chunkSize;
    }
    if (rem > 0)
    {
        api->eventCb(api, 2, &api->curFile, api->eventUser);
    }
    if (api->sentSize < api->totalSize)
    {
        return res;
    }
    if (res == 4 && strcmp(api->curPers, api->directory.pers) == 0)
    {
        const char *xml = 0;
        FUN_00A1C930(api, &xml);
        const char *fileXml = XmlFind(xml, "LOCKER.FILE");
        if (fileXml != 0)
        {
            LockerFile file;
            FUN_00A1CAA0(&file, fileXml, api->directory.numFiles);
            int i;
            for (i = 0; i < api->directory.numFiles; ++i)
            {
                LockerFile *p = &api->directory.files[i];
                if (strcmp(file.info.fileName, p->info.fileName) == 0 &&
                    strcmp(file.info.fileType, p->info.fileType) == 0 &&
                    strcmp(file.info.gameName, p->info.gameName) == 0 &&
                    ds_stricmp(file.info.identifier, p->info.identifier) == 0 &&
                    file.info.permissions == p->info.permissions)
                {
                    file.id = i;
                    break;
                }
            }
            if (i < api->directory.maxFiles)
            {
                api->directory.files[i] = file;
                if (i == api->directory.numFiles)
                {
                    api->directory.numFiles++;
                }
                return 1;
            }
        }
    }
    return res;
}

// Completes a delete request, removing the deleted file entry from the
// directory and reindexing.
// FUNCTION: 0x00A1D510
static int FUN_00A1D510(LockerApiRef *api)
{
    int index = 0;
    int res = FUN_00A1C980(api);
    if (res > 0)
    {
        LockerFile *file = FUN_00A1C8F0(api, api->curFileId, &index);
        if (index != api->directory.numFiles - 1)
        {
            memmove(file, file + 1, (api->directory.numFiles - index - 1) * sizeof(LockerFile));
            for (int i = 0; i < api->directory.numFiles - 1; ++i)
            {
                api->directory.files[i].id = i;
            }
        }
        api->directory.numFiles--;
        res = 1;
    }
    return res;
}

// Receives HTTP response and parses the Locker meta directory XML; clears meta
// directory on parse failure.
// FUNCTION: 0x00A1D5B0
static int FUN_00A1D5B0(LockerApiRef *api)
{
    int res = FUN_00A1C980(api);
    if (res <= 0)
    {
        return res;
    }
    if (FUN_00A1CBA0(&api->metaDirectory, api) < 0)
    {
        memset(&api->metaDirectory, 0, sizeof(api->metaDirectory));
        return -1;
    }
    return 4;
}

// Polls the active LockerApiRef HTTP/filter operation, updates directory byte
// totals on completion, and notifies the callback.
// FUNCTION: 0x00A1D5F0
void __cdecl LockerApiUpdate(void *context, unsigned int)
{
    LockerApiRef *api = static_cast<LockerApiRef *>(context);
    int event = 0;
    if (api->state != 0)
    {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 'time', 0, 0) == 0)
        {
            switch (api->state)
            {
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
        }
        else
        {
            event = -1;
            api->error = 101;
        }
        if (event != 0)
        {
            LockerFile *file = (api->state != 1) ? &api->curFile : 0;
            if (event == 1)
            {
                int total = 0;
                for (int i = 0; i < api->directory.numFiles; ++i)
                {
                    total += api->directory.files[i].info.localSize;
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

// Allocates and initializes the DirtySDK state and registers its idle callback.
// FUNCTION: 0x00A1D750
LockerApiRef *FUN_00A1D750(const char *name, LockerApiCallback callback, void *context)
{
    int group = DirtySDK::DirtyMemGroupQuery();
    if (!name)
        return 0;
    LockerApiRef *p = (LockerApiRef *)FESL::Alloc(sizeof(LockerApiRef), 'lckr', group);
    if (!p)
        return 0;
    {
        memset(p, 0, sizeof(LockerApiRef));
        p->memGroup = group;
        p->chunkSize = 0x1000;
        p->curFileId = -1;
        p->http = DirtySDK::ProtoHttpCreate(0x1000);
        if (!p->http)
        {
            FESL::Free(p, 'lckr', p->memGroup);
            return 0;
        }
        {
            p->filter = FUN_00A1DFE0();
            if (!p->filter)
            {
                FESL::Free(p, 'lckr', p->memGroup);
                return 0;
            }
            {
                p->filterMode = 2;
                DirtySDK::ProtoHttpControl(p->http, 'time', 60000, 0, 0);
                if (!callback)
                    callback = LockerApiDefaultCallback;
                p->eventCb = callback;
                p->eventUser = context;
                DirtySDK::ds_strnzcpy(p->url, name, sizeof(p->url));
                DirtySDK::NetConnIdleAdd(LockerApiUpdate, p);
                return p;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00A1D850
void FUN_00A1D850(LockerApiRef *ref)
{
    DirtySDK::NetConnIdleDel(LockerApiUpdate, ref);
    DirtySDK::ProtoHttpDestroy(ref->http);
    FUN_00A1E240(ref->filter);
    FESL::Free(ref, 'lckr', ref->memGroup);
}

// FUNCTION: 0x00A1D890
void FUN_00A1D890(LockerApiRef *record, const char *first, const char *second)
{
    DirtySDK::ds_strnzcpy(record->lkey, first, sizeof(record->lkey));
    DirtySDK::ds_strnzcpy(record->pers, second, sizeof(record->pers));
}

// Starts a directory request using the given persona and optional game.
// FUNCTION: 0x00A1D8D0
void FUN_00A1D8D0(LockerApiRef *p, const char *persona, const char *game)
{
    char url[256];
    if (p->state == 0)
    {
        memset(&p->directory, 0, sizeof(p->directory));
        p->error = 0;
        DirtySDK::ds_snzprintf(url, sizeof(url), "%s?site=easo&cmd=%s&lkey=%s", p->url, "dir", p->lkey);
        DirtySDK::ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&pers=", persona);
        if (game)
        {
            DirtySDK::ds_strnzcpy(p->gameFilter, game, sizeof(p->gameFilter));
            DirtySDK::ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&game=", game);
        }
        if (DirtySDK::ProtoHttpGet(p->http, url, 0) >= 0)
            p->state = 1;
    }
}

// FUNCTION: 0x00A1D9B0
LockerDirectory *LockerApiGetDirectory(LockerApiRef *locker)
{
    if (locker->directory.maxFiles > 0)
    {
        return &locker->directory;
    }
    return 0;
}

// FUNCTION: 0x00A1D9D0
void LockerApiSortDirectory(LockerApiRef *ref, int a, int b)
{
    if (ref->directory.numFiles >= 2)
    {
        ref->sort = a;
        ref->direction = b;
        LockerDirectory *directory = &ref->directory;
        MergeSort(ref, (char *)directory->files, directory->numFiles, sizeof(LockerFile), FUN_00A1C780);
        for (int i = 0; i < ref->directory.numFiles; ++i)
            ref->directory.files[i].id = i;
    }
}

// FUNCTION: 0x00A1DA40
void LockerApiStartDownload(LockerApiRef *api, int id)
{
    char url[512];
    if (api->state == 0)
    {
        LockerFile *file = FindLockerFile(api, id);
        if (file)
        {
            api->curFile = *file;
            api->curFileId = id;
            api->error = 0;
            ds_snzprintf(url, sizeof(url), "%s?site=easo&cmd=%s&lkey=%s", api->url, "get", api->lkey);
            ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&pers=", api->directory.pers);
            ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&name=", file->info.fileName);
            ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&type=", file->info.fileType);
            ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&game=", file->info.gameName);
            ProtoHttpUrlEncodeStrParm(url, sizeof(url), "&idnt=", file->info.identifier);
            ProtoHttpUrlEncodeIntParm(url, sizeof(url), "&vers=", api->curFile.info.version);
            api->bodySize = file->info.fileSize;
            if (ProtoHttpGet(api->http, url, 0) >= 0)
                api->state = 4;
        }
    }
}

// FUNCTION: 0x00A1DBD0
int LockerApiRead(LockerApiRef *locker, void *buffer)
{
    if (locker->state != 4)
        return -1;
    int available = locker->bodySize - locker->recvPos;
    int limit = locker->chunkSize;
    if (available < limit)
        limit = available;
    int result = DirtySDK::ProtoHttpRecv(locker->http, buffer, limit, limit);
    if (result > 0)
        locker->recvPos += result;
    return result;
}

// FUNCTION: 0x00A1DC20
void __cdecl LockerApiStartUpload(LockerApiRef *api, const DirectoryEntry *file, const char *pers, int overwrite,
                                  const char *metaData)
{
    if (api->state == 0)
    {
        api->curFile.info = *file;
        memset(api->metaBuf, 0, sizeof(api->metaBuf));
        if (metaData != 0)
        {
            ds_strnzcpy(api->metaBuf, metaData, sizeof(api->metaBuf));
        }
        api->error = 0;
        api->curAttr = file->attributes | 0x10000;
        if (pers != 0)
        {
            ds_strnzcpy(api->curPers, pers, sizeof(api->curPers));
        }
        else
        {
            ds_strnzcpy(api->curPers, api->pers, sizeof(api->curPers));
        }
        api->overwrite = overwrite;
        if (api->curFile.info.description[0] == '\0')
        {
            FUN_00A1CEE0(api);
        }
        else
        {
            if (FUN_00A1E020(api->filter, api->curFile.info.description, &api->filterReqId) == -1)
            {
                api->state = 6;
            }
        }
    }
}

// FUNCTION: 0x00A1DD10
int LockerApiWrite(LockerApiRef *api, const void *data)
{
    if (api->state != 5)
        return -1;
    int length = api->chunkSize;
    int available = api->totalSize - api->sentSize;
    if (available < length)
        length = available;
    int result = ProtoHttpSend(api->http, (const char *)data, length);
    if (result > 0)
        api->sentSize += result;
    return result;
}

// Finds a record by ID and posts a deletion request.
// FUNCTION: 0x00A1DD60
void FUN_00A1DD60(LockerApiRef *p, int id)
{
    char buf[512];
    if (p->state == 0)
    {
        LockerFile *entry = FindLockerFile(p, id);
        if (entry)
        {
            memcpy(&p->curFile, entry, sizeof(*entry));
            p->curFileId = id;
            p->error = 0;
            DirtySDK::ds_snzprintf(buf, sizeof(buf), "%s?site=easo&cmd=%s&lkey=%s", p->url, "del", p->lkey);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, sizeof(buf), "&name=", entry->info.fileName);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, sizeof(buf), "&type=", entry->info.fileType);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, sizeof(buf), "&game=", entry->info.gameName);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, sizeof(buf), "&pers=", p->directory.pers);
            DirtySDK::ProtoHttpUrlEncodeStrParm(buf, sizeof(buf), "&idnt=", entry->info.identifier);
            DirtySDK::ProtoHttpUrlEncodeIntParm(buf, sizeof(buf), "&vers=", p->curFile.info.version);
            if (DirtySDK::ProtoHttpPost(p->http, buf, 0, 0, 0) >= 0)
                p->state = 7;
        }
    }
}

// FUNCTION: 0x00A1DEE0
void LockerApiAbort(LockerApiRef *p)
{
    if (p->state == 6 || p->state == 3)
        FUN_00A1E150(p->filter, p->filterReqId);
    ProtoHttpAbort(p->http);
    p->state = 0;
    memset(&p->curFile, 0, sizeof(p->curFile));
    p->sentSize = 0;
    p->totalSize = 0;
    p->recvPos = 0;
    p->bodySize = 0;
    p->curFileId = -1;
}

// FUNCTION: 0x00A1DF60 DirtySDK::LockerApiGetError
unsigned LockerApiGetError(LockerApiRef *locker)
{
    return locker->error;
}

// FUNCTION: 0x00A1DF70
int FUN_00A1DF70(LockerApiRef *param_1)
{
    if (param_1->state != 0)
        return 0;
    return -1;
}
} // namespace DirtySDK
