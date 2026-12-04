// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TheaterService.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/NetConn.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TitleParametersImpl.h"
#include <stdio.h>
#include <string.h>

void FUN_00420C20(const __int64 *, unsigned, char *, unsigned, char);
extern Fesl::LegacyCommand DAT_00bf1b70[51];
Fesl::LegacyCommand *PTR_PTR_00bf13b0[] = {
    &DAT_00bf1b70[0],  &DAT_00bf1b70[1],  &DAT_00bf1b70[2],  &DAT_00bf1b70[3],
    &DAT_00bf1b70[4],  &DAT_00bf1b70[5],  &DAT_00bf1b70[6],  &DAT_00bf1b70[7],
    &DAT_00bf1b70[8],  &DAT_00bf1b70[9],  &DAT_00bf1b70[10], &DAT_00bf1b70[11],
    &DAT_00bf1b70[12], &DAT_00bf1b70[13], &DAT_00bf1b70[14], &DAT_00bf1b70[15],
    &DAT_00bf1b70[16], &DAT_00bf1b70[17], &DAT_00bf1b70[18], &DAT_00bf1b70[19],
    &DAT_00bf1b70[20], &DAT_00bf1b70[21], &DAT_00bf1b70[22], &DAT_00bf1b70[23],
    &DAT_00bf1b70[24], &DAT_00bf1b70[25], &DAT_00bf1b70[26], &DAT_00bf1b70[27],
    &DAT_00bf1b70[28], &DAT_00bf1b70[29], &DAT_00bf1b70[30], &DAT_00bf1b70[31],
    &DAT_00bf1b70[32], &DAT_00bf1b70[33], &DAT_00bf1b70[34], &DAT_00bf1b70[35],
    &DAT_00bf1b70[36], &DAT_00bf1b70[37], &DAT_00bf1b70[38], &DAT_00bf1b70[39],
    &DAT_00bf1b70[40], &DAT_00bf1b70[41], &DAT_00bf1b70[42], &DAT_00bf1b70[43],
    &DAT_00bf1b70[44], &DAT_00bf1b70[45], &DAT_00bf1b70[46], &DAT_00bf1b70[47],
    &DAT_00bf1b70[48], &DAT_00bf1b70[49], &DAT_00bf1b70[50], 0,
};
extern const char *PTR_DAT_00bf13ac;

// FUNCTION: 0x00428B40
TransactorImpl *Fesl::TheaterService::vf00()
{
    return GetHub()->theaterTransactor;
}

// FUNCTION: 0x00428B60
Fesl::LegacyCommand *Fesl::TheaterService::vf04(TxnPacket *fields)
{
    int code = fields->GetMessageType();
    if (code == -1)
        return 0;

    LegacyCommand **cursor = PTR_PTR_00bf13b0;
    LegacyCommand *entry = *cursor;
    while (entry)
    {
        if (entry->code == static_cast<unsigned>(code))
            return *cursor;
        ++cursor;
        entry = *cursor;
    }
    return 0;
}

// FUNCTION: 0x00428BC0
void Fesl::TheaterService::FUN_00428BC0(TxnPacket *packet)
{
    packet->Clear();
    packet->SetMessageType(0x524c5354);
    packet->SetUnk28(3);
}

// FUNCTION: 0x00428BE0
void Fesl::TheaterService::FUN_00428BE0(TxnPacket *fields, int, int)
{
    fields->Clear();
    fields->SetMessageType(0x47444154);
    fields->SetUnk28(3);
    fields->SetStatus(-0x70);
}

// FUNCTION: 0x00428C10
void Fesl::TheaterService::FUN_00428C10(TxnPacket *fields)
{
    fields->Clear();
    fields->SetMessageType(0x50494e47);
    fields->SetUnk28(3);
}

// FUNCTION: 0x00428C30
void Fesl::TheaterService::FUN_00428C30(TxnPacket *__restrict buf, const char *prod, const char *vers, const char *plat,
                                        const char *locale, const char *sdk)
{
    buf->Clear();
    buf->SetMessageType(0x434f4e4e);
    buf->SetUnk28(3);
    buf->SetString("PROT", PTR_DAT_00bf13ac);
    buf->SetString("PROD", prod);
    buf->SetString("VERS", vers);
    if (plat && strlen(plat) != 0)
        buf->SetString("PLAT", plat);
    buf->SetString("LOCALE", locale);
    buf->SetString("SDKVERSION", sdk);
}

// FUNCTION: 0x00428CE0
void Fesl::TheaterService::FUN_00428CE0(TxnPacket *fields, const char *a, const char *b, const char *c, const char *d,
                                        const char *e)
{
    fields->Clear();
    fields->SetMessageType(0x55534552);
    fields->SetUnk28(3);
    fields->SetString("CID", a);
    fields->SetString("MAC", b);
    fields->SetString("SKU", c);
    fields->SetString("LKEY", d);
    fields->SetString("NAME", e);
}

// Builds a lobby list request and writes its filters and favorites.
// FUNCTION: 0x00428D60
void Fesl::TheaterService::FUN_00428D60(TxnPacket *out, char fav, char full, char priv, char closed, unsigned size,
                                        TagFieldReader *attrs, const char *player, const char *game,
                                        const char *playerUid, const char *gameUid)
{
    out->Clear();
    out->SetMessageType(0x4c4c5354);
    out->SetUnk28(3);
    out->SetNumber("FILTER-FAV-ONLY", fav != 0);
    out->SetNumber("FILTER-NOT-FULL", full != 0);
    out->SetNumber("FILTER-NOT-PRIVATE", priv != 0);
    out->SetNumber("FILTER-NOT-CLOSED", closed != 0);
    out->SetNumber("FILTER-MIN-SIZE", size);
    if (attrs)
        attrs->vf58(out, "FILTER-ATTR-U-", "");
    out->SetString("FAV-PLAYER", player);
    out->SetString("FAV-GAME", game);
    out->SetString("FAV-PLAYER-UID", playerUid);
    out->SetString("FAV-GAME-UID", gameUid);
}

// FUNCTION: 0x00428E50
void Fesl::TheaterService::FUN_00428E50(TxnPacket *self, int param2, int param3)
{
    self->Clear();
    self->SetMessageType(0x47444154);
    self->SetUnk28(3);
    self->SetNumber("LID", param2);
    self->SetNumber("GID", param3);
}

// FUNCTION: 0x00428E90
void Fesl::TheaterService::FUN_00428E90(TxnPacket *object, int status)
{
    switch (status)
    {
    case 0:
        object->SetString("JOIN", "O");
        break;
    case 1:
        object->SetString("JOIN", "W");
        break;
    case 2:
        object->SetString("JOIN", "C");
        break;
    }
}

// FUNCTION: 0x00428EF0
void Fesl::TheaterService::FUN_00428EF0(TxnPacket *target, int lid, int gid, int status, const LobbyLimits *limits,
                                        const ObserverCounts *counts)
{
    target->Clear();
    target->SetMessageType(0x5547414d);
    target->SetUnk28(3);
    target->SetNumber("LID", lid);
    target->SetNumber("GID", gid);
    FUN_00428E90(target, status);
    target->SetNumber("MAX-PLAYERS", limits->maxPlayers);
    target->SetNumber("B-maxObservers", limits->maxObservers);
    target->SetNumber("B-numObservers", counts->numObservers);
}

// Builds a MAGU request with LID, GID, NAME, optional B-U- attributes, JOIN status, and optional RT.
// FUNCTION: 0x00428F80
void Fesl::TheaterService::FUN_00428F80(TxnPacket *fields, unsigned lid, unsigned gid, const char *name,
                                        TagFieldReader *attrs, int status, const char *rt)
{
    fields->Clear();
    fields->SetMessageType(0x5547414d);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetString("NAME", name);
    if (attrs)
        attrs->vf58(fields, "B-U-", "");
    FUN_00428E90(fields, status);
    if (rt)
        fields->SetString("RT", rt);
}

// FUNCTION: 0x00429020
void Fesl::TheaterService::FUN_00429020(TxnPacket *fields, int lid, int gid, TagFieldReader *attrs)
{
    fields->Clear();
    fields->SetMessageType(0x55474445);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    attrs->vf58(fields, "D-", "");
}

// FUNCTION: 0x00429080
void Fesl::TheaterService::FUN_00429080(TxnPacket *fields, int lid, int gid, int pid, TagFieldReader *attrs,
                                        int hostMode)
{
    fields->Clear();
    fields->SetMessageType(0x55504c41);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetNumber("PID", pid);
    fields->SetNumber("HMO", hostMode);
    attrs->vf58(fields, "P-", "");
}

// FUNCTION: 0x00429100
void Fesl::TheaterService::FUN_00429100(TxnPacket *message, int param2, int param3, char param4)
{
    message->Clear();
    message->SetMessageType(0x55425241);
    message->SetUnk28(3);
    message->SetNumber("LID", param2);
    message->SetNumber("GID", param3);
    message->SetNumber("START", param4 != 0);
}

// FUNCTION: 0x00429160
void Fesl::TheaterService::FUN_00429160(TxnPacket *fields, int lid, int gid, unsigned port, unsigned internalPort,
                                        void *callback, __int64 *groups, unsigned count, int type, __int64 groupId)
{
    FUN_0042DB70(fields, port, internalPort, callback, groups, count, type, groupId);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
}

// FUNCTION: 0x004291C0
void Fesl::TheaterService::FUN_004291C0(TxnPacket *message, int param2, int param3)
{
    message->Clear();
    message->SetMessageType(0x45434E4C);
    message->SetUnk28(3);
    message->SetNumber("LID", param2);
    message->SetNumber("GID", param3);
}

// FUNCTION: 0x00429200
void Fesl::TheaterService::FUN_00429200(TxnPacket *msg, int lid, int gid, bool allowed, int pid, int reason)
{
    int storage[7];
    char *buf = (char *)storage;
    msg->Clear();
    msg->SetMessageType(0x45475253);
    msg->SetUnk28(3);
    msg->SetNumber("LID", lid);
    msg->SetNumber("GID", gid);
    msg->SetNumber("ALLOWED", allowed ? 1 : 0);
    msg->SetNumber("PID", pid);
    sprintf(buf, "%d", reason);
    if (!allowed)
        msg->SetString("REASON", buf);
}

// FUNCTION: 0x004292A0
void Fesl::TheaterService::FUN_004292A0(TxnPacket *fields, int lid, int gid, int pid, const FieldPair *pairs, int count)
{
    fields->Clear();
    fields->SetMessageType(0x50454e54);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetNumber("PID", pid);
    for (int i = 0; i < count; ++i)
    {
        char name[64];
        name[0] = 0;
        memset(name + 1, 0, 63);
        sprintf(name, "P-%s", pairs[i].name);
        fields->SetString(name, pairs[i].value);
    }
}

// FUNCTION: 0x00429350
void Fesl::TheaterService::FUN_00429350(TxnPacket *self, int a, int b, int c)
{
    self->Clear();
    self->SetMessageType(0x504c5654);
    self->SetUnk28(3);
    self->SetNumber("LID", a);
    self->SetNumber("GID", b);
    self->SetNumber("PID", c);
}

// FUNCTION: 0x004293B0
void Fesl::TheaterService::FUN_004293B0(TxnPacket *object, int lid, int gid)
{
    object->Clear();
    object->SetMessageType(0x5247414d);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
}

// FUNCTION: 0x004293F0
void Fesl::TheaterService::FUN_004293F0(TxnPacket *fields, unsigned lid, unsigned gid, unsigned pid, int type,
                                        const char *reason)
{
    fields->Clear();
    fields->SetMessageType(0x41425553);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    if (pid)
        fields->SetNumber("PID", pid);
    const char *s;
    switch (type)
    {
    case 1:
        s = "Language";
        break;
    case 2:
        s = "Harassment";
        break;
    case 3:
        s = "Cheating";
        break;
    case 4:
        s = "Illegal";
        break;
    case 5:
        s = "General";
        break;
    case 6:
        s = "Other";
        break;
    default:
        s = 0;
        break;
    }
    if (s)
        fields->SetString("TYPE", s);
    if (reason && strlen(reason))
        fields->SetString("REASON", reason);
}

// FUNCTION: 0x004294D0
void Fesl::TheaterService::FUN_004294D0(TxnPacket *obj, unsigned lid, unsigned gid, const __int64 *values,
                                        unsigned count, int action, unsigned timo)
{
    int buffer[64];
    obj->Clear();
    obj->SetMessageType(0x52455356);
    obj->SetUnk28(3);
    ((char *)buffer)[0] = 0;
    FUN_00420C20(values, count, (char *)buffer, 256, 59);
    obj->SetNumber("LID", lid);
    obj->SetNumber("GID", gid);
    obj->SetString("UIDS", (char *)buffer);
    obj->SetNumber("TIMO", timo);
    switch (action)
    {
    case 0:
        obj->SetString("ACTION", "HLD");
        break;
    case 1:
        obj->SetString("ACTION", "REL");
        break;
    case 2:
        obj->SetString("ACTION", "RAL");
        break;
    }
}

// FUNCTION: 0x004295B0
void Fesl::TheaterService::FUN_004295B0(TxnPacket *packet, int value)
{
    packet->Clear();
    packet->SetMessageType(0x50434e54);
    packet->SetUnk28(3);
    packet->SetNumber("LID", value);
}

// FUNCTION: 0x004295E0
void Fesl::TheaterService::FUN_004295E0(TxnPacket *p, int lid, int gid, int pid, int reason)
{
    int buffer[4];
    p->Clear();
    p->SetMessageType(0x514b434b);
    p->SetUnk28(3);
    p->SetNumber("LID", lid);
    p->SetNumber("GID", gid);
    p->SetNumber("PID", pid);
    sprintf((char *)buffer, "%d", reason);
    p->SetString("REASON", (char *)buffer);
}

// FUNCTION: 0x00429660
void Fesl::TheaterService::FUN_00429660(TxnPacket *self, int a, int b, int c)
{
    self->Clear();
    self->SetMessageType(0x44514547);
    self->SetUnk28(3);
    self->SetNumber("LID", a);
    self->SetNumber("GID", b);
    self->SetNumber("PID", c);
}

// FUNCTION: 0x004296C0
void Fesl::TheaterService::FUN_004296C0(TxnPacket *obj, unsigned lid, unsigned gid, unsigned *ids, unsigned count)
{
    int tempStorage[4];
    int queueStorage[128];
    char *temp = (char *)tempStorage;
    char *queue = (char *)queueStorage;
    obj->Clear();
    obj->SetMessageType(0x55515545);
    obj->SetUnk28(3);
    obj->SetNumber("LID", lid);
    obj->SetNumber("GID", gid);
    queue[0] = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        if (i == 0)
            sprintf(temp, "%d", ids[i]);
        else
            sprintf(temp, ",%d", ids[i]);
        strcat(queue, temp);
    }
    if (count > 0)
        obj->SetString("QUEUE", queue);
}

// Creates the lobby service for the shared hub.
// FUNCTION: 0x004297C0
Fesl::TheaterService *FUN_004297C0(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TheaterService), 0)
                                : malloc(sizeof(Fesl::TheaterService));
    return memory ? new (memory) Fesl::TheaterService(hub) : 0;
}

// Initializes a Fesl request with game and player filters.
// From src/ThirdParty_Fesl/0x0042D4B0_FUN_0042D4B0.cpp
// FUNCTION: 0x0042D4B0
void Fesl::TheaterService::FUN_0042D4B0(TxnPacket *p, unsigned lid, int type, bool fav, bool full, bool priv,
                                        bool closed, unsigned minsize, void *attrs, const char *player,
                                        const char *game, int gid, unsigned count, const char *playeruid,
                                        const char *gameuid)
{
    p->Clear();
    p->SetMessageType(0x474c5354);
    p->SetUnk28(3);
    p->SetNumber("LID", lid);
    switch (type)
    {
    case 0:
        p->SetString("TYPE", "G");
        break;
    case 1:
        p->SetString("TYPE", "P");
        break;
    }
    p->SetNumber("FILTER-FAV-ONLY", fav != 0);
    p->SetNumber("FILTER-NOT-FULL", full != 0);
    p->SetNumber("FILTER-NOT-PRIVATE", priv != 0);
    p->SetNumber("FILTER-NOT-CLOSED", closed != 0);
    p->SetNumber("FILTER-MIN-SIZE", minsize);
    if (attrs)
        static_cast<TagFieldReader *>(attrs)->vf58(p, "FILTER-ATTR-U-", "");
    p->SetString("FAV-PLAYER", player);
    p->SetString("FAV-GAME", game);
    if (gid > 0)
        p->SetNumber("GID", gid);
    p->SetNumber("COUNT", count);
    p->SetString("FAV-PLAYER-UID", playeruid);
    p->SetString("FAV-GAME-UID", gameuid);
}

// FUNCTION: 0x0042D600
void Fesl::TheaterService::FUN_0042D600(TxnPacket *object, const char *user, int type)
{
    object->Clear();
    object->SetMessageType(0x47444154);
    object->SetUnk28(3);
    object->SetString("USER", user);
    switch (type)
    {
    case 0:
        object->SetString("TYPE", "G");
        break;
    case 1:
        object->SetString("TYPE", "P");
        break;
    }
}

// FUNCTION: 0x0042D670
void Fesl::TheaterService::FUN_0042D670(TxnPacket *msg, __int64 uid, int type)
{
    char buf[32];
    msg->Clear();
    msg->SetMessageType(0x47444154);
    msg->SetUnk28(3);
    sprintf((char *)buf, "%I64d", uid);
    msg->SetString("UID", (char *)buf);
    switch (type)
    {
    case 0:
        msg->SetString("TYPE", "G");
        break;
    case 1:
        msg->SetString("TYPE", "P");
        break;
    }
}

// Builds game session fields in a FESL object.
// From src/ThirdParty_Fesl/0x0042D700_FUN_0042D700.cpp
// FUNCTION: 0x0042D700
void Fesl::TheaterService::FUN_0042D700(TxnPacket *out, const GameRequest *p, unsigned port)
{
    out->Clear();
    out->SetMessageType(0x4347414d);
    out->SetUnk28(3);
    out->SetNumber("LID", p->lid);
    out->SetNumber("RESERVE-HOST", p->reserveHost != 0);
    out->SetString("NAME", p->name);
    out->SetNumber("PORT", port);
    switch (
        static_cast<GameManagerParametersImpl *>(DAT_00C1DA08->GetGameManagerParameters())->GetDedicatedServerType())
    {
    case 2:
        out->SetNumber("SG-PORT", p->sgPort);
        out->SetString("SID", p->sid);
        break;
    case 3:
        out->SetNumber("XLSP-PORT", p->xlspPort);
        out->SetString("XLSP-NAME", p->xlspName);
        break;
    }
    out->SetString("HTTYPE", p->httype == 0 ? "A" : "D");
    switch (p->type)
    {
    case 0:
        out->SetString("TYPE", "G");
        break;
    case 1:
        out->SetString("TYPE", "P");
        break;
    }
    out->SetNumber("QLEN", p->qlen);
    out->SetNumber("DISABLE-AUTO-DEQUEUE", p->disable != 0);
    out->SetNumber("HXFR", p->hxfr != 0);
    unsigned ip = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    int storage[16];
    char *buf = (char *)storage;
    if (ip)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", ip >> 24, (unsigned char)(ip >> 16), (unsigned char)(ip >> 8),
                (unsigned char)ip);
        out->SetNumber("INT-PORT", p->intPort);
        out->SetString("INT-IP", buf);
    }
    out->SetNumber("MAX-PLAYERS", p->maxPlayers);
    out->SetNumber("B-maxObservers", p->maxObservers);
    out->SetNumber("B-numObservers", 0);
    if (p->password)
        out->SetNumber("PASSWORD", 1);
    if (p->ugid)
    {
        out->SetString("UGID", p->ugid);
        out->SetString("SECRET", p->secret);
    }
    p->attrs->vf58(out, "B-U-", "");
    out->SetString("B-version", p->version);
    unsigned count = p->count;
    __int64 *ids = p->ids;
    if (ids && count)
    {
        char *temp = buf;
        unsigned size = count * 35;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        char *result = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
        result[0] = 0;
        for (unsigned i = 0; i < count; i++)
        {
            sprintf(temp, "%I64d", ids[i]);
            strcat(result, temp);
            strcat(result, "-");
            sprintf(temp, "%d", i + 1);
            strcat(result, temp);
            if (i < count - 1)
                strcat(result, ";");
        }
        out->SetString("RESERVE-IDS", result);
        out->SetNumber("RESERVE-TIMEOUT", p->timeout);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(result, 0);
    }
    switch (p->join)
    {
    case 0:
        out->SetString("JOIN", "O");
        break;
    case 1:
        out->SetString("JOIN", "W");
        break;
    case 2:
        out->SetString("JOIN", "C");
        break;
    }
    if (p->rt)
        out->SetString("RT", p->rt);
}

// From src/ThirdParty_Fesl/0x0042DB70_FUN_0042DB70.cpp
// Builds a Fesl request with connection and group information.
// FUNCTION: 0x0042DB70
void Fesl::TheaterService::FUN_0042DB70(TxnPacket *obj, unsigned port, unsigned intPort, void *callback,
                                        __int64 *groups, unsigned count, int type, __int64 groupId)
{
    int bufData[16];
    char *buf = (char *)bufData;
    int keyData[64];
    char *key = (char *)keyData;
    obj->Clear();
    obj->SetMessageType(0x4547414d);
    obj->SetUnk28(3);
    if (callback)
        static_cast<TagFieldReader *>(callback)->vf58(obj, "R-U-", "");
    obj->SetNumber("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    if (addr)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, (unsigned char)(addr >> 16), (unsigned char)(addr >> 8),
                (unsigned char)addr);
        obj->SetNumber("R-INT-PORT", intPort);
        obj->SetString("R-INT-IP", buf);
    }
    if (groups && count > 0)
    {
        obj->SetNumber("GROUP.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "GROUP.%i", i);
            sprintf(buf, "%I64d", groups[i]);
            obj->SetString(key, buf);
        }
    }
    if (groupId)
    {
        sprintf(buf, "%I64d", groupId);
        obj->SetString("R-GROUPID", buf);
    }
    if (type == 0)
        obj->SetString("PTYPE", "P");
    else if (type == 1)
        obj->SetString("PTYPE", "O");
}

// From src/ThirdParty_Fesl/0x0042DD20_FUN_0042DD20.cpp
// FUNCTION: 0x0042DD20
void Fesl::TheaterService::FUN_0042DD20(TxnPacket *fields, const char *user, unsigned port, unsigned intPort, int type,
                                        void *attrs, __int64 *groups, unsigned count, int playerType, __int64 groupId)
{
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    fields->SetString("USER", user);
    fields->SetString("R-USER", user);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

// From src/ThirdParty_Fesl/0x0042DDC0_FUN_0042DDC0.cpp
// Adds UID, R-UID and TYPE fields after forwarding the other arguments.
// FUNCTION: 0x0042DDC0
void Fesl::TheaterService::FUN_0042DDC0(TxnPacket *fields, __int64 userId, unsigned port, unsigned intPort, int type,
                                        void *attrs, __int64 *groups, unsigned count, int playerType, __int64 groupId)
{
    int buf[8];
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    sprintf((char *)buf, "%I64d", userId);
    fields->SetString("UID", (char *)buf);
    sprintf((char *)buf, "%I64d", userId);
    fields->SetString("R-UID", (char *)buf);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

// From src/ThirdParty_Fesl/0x0042DE80_FUN_0042DE80.cpp
// FUNCTION: 0x0042DE80
void Fesl::TheaterService::FUN_0042DE80(TxnPacket *fields, int, unsigned port, unsigned intPort, int type, void *attrs,
                                        __int64 *groups, unsigned count, int playerType, __int64 groupId)
{
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    fields->SetStatus(-112);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

// FUNCTION: 0x0042DF00
void Fesl::TheaterService::FUN_0042DF00(TxnPacket *object, int type)
{
    object->Clear();
    object->SetMessageType(0x5247414d);
    object->SetUnk28(3);
    switch (type)
    {
    case 0:
        object->SetString("TYPE", "G");
        break;
    case 1:
        object->SetString("TYPE", "P");
        break;
    }
}

// FUNCTION: 0x0042DF60
void Fesl::TheaterService::FUN_0042DF60(TxnPacket *fields, int lobbyId, int gameId, int hostPlayerId)
{
    fields->Clear();
    fields->SetMessageType(0x484c5354);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lobbyId);
    fields->SetNumber("GID", gameId);
    fields->SetNumber("HPID", hostPlayerId);
}

// FUNCTION: 0x0042DFC0
void Fesl::TheaterService::FUN_0042DFC0(TxnPacket *fields, int lobbyId, int gameId)
{
    fields->Clear();
    fields->SetMessageType(0x4841434b);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lobbyId);
    fields->SetNumber("GID", gameId);
}

// FUNCTION: 0x0042E000
void Fesl::TheaterService::FUN_0042E000(TxnPacket *object, int lid, int gid, int pid, char keep)
{
    object->Clear();
    object->SetMessageType(0x48584652);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
    object->SetNumber("PID", pid);
    object->SetNumber("HKEEP", keep != 0);
}

// FUNCTION: 0x0042E070
void Fesl::TheaterService::FUN_0042E070(TxnPacket *object, int lid, int gid, int intPort, int port, int)
{
    char buf[64];
    object->Clear();
    object->SetMessageType(0x48545253);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
    object->SetNumber("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus(0x61646472, 0, 0, 0);
    if (addr != 0)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, static_cast<unsigned char>(addr >> 16),
                static_cast<unsigned char>(addr >> 8), static_cast<unsigned char>(addr));
        object->SetNumber("INT-PORT", intPort);
        object->SetString("INT-IP", buf);
    }
}

const char *PTR_DAT_00bf13ac = "2";
