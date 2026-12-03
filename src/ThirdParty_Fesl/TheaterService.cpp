// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TheaterService.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/NetConn.h"
#include <stdio.h>
#include <string.h>

void FUN_00420C20(const __int64 *, unsigned, char *, unsigned, char);
extern Fesl::LegacyCommand *PTR_PTR_00bf13b0[];
extern const char DAT_00AE32BC[];
extern const char DAT_00AE32B8[];
extern const char DAT_00AE3FC4[];
extern const char *PTR_DAT_00bf13ac;
extern const char DAT_00AE39A0[];
extern const char DAT_00AE4044[];
extern const char DAT_00AE4048[];

// FUNCTION: 0x00428B40
int Fesl::TheaterService::vf00()
{
    return reinterpret_cast<int>(GetHub()->unkF4);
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
void Fesl::TheaterService::FUN_00428C30(TxnPacket *__restrict buf, const char *prod, const char *vers,
                                              const char *plat, const char *locale, const char *sdk)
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
void Fesl::TheaterService::FUN_00428CE0(TxnPacket *fields, const char *a, const char *b, const char *c,
                                              const char *d, const char *e)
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

// FUNCTION: 0x00428E50
void Fesl::TheaterService::FUN_00428E50(TxnPacket *self, int param2, int param3)
{
    self->Clear();
    self->SetMessageType(0x47444154);
    self->SetUnk28(3);
    self->SetNumber(DAT_00AE32BC, param2);
    self->SetNumber(DAT_00AE32B8, param3);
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
void Fesl::TheaterService::FUN_00428EF0(TxnPacket *target, int lid, int gid, int status,
                                              const LobbyLimits *limits, const ObserverCounts *counts)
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

// FUNCTION: 0x00429100
void Fesl::TheaterService::FUN_00429100(TxnPacket *message, int param2, int param3, char param4)
{
    message->Clear();
    message->SetMessageType(0x55425241);
    message->SetUnk28(3);
    message->SetNumber(DAT_00AE32BC, param2);
    message->SetNumber(DAT_00AE32B8, param3);
    message->SetNumber(DAT_00AE3FC4, param4 != 0);
}

// FUNCTION: 0x00429160
void Fesl::TheaterService::FUN_00429160(TxnPacket *fields, int lid, int gid, unsigned port,
                                              unsigned internalPort, void *callback, __int64 *groups, unsigned count,
                                              int type, __int64 groupId)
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
void Fesl::TheaterService::FUN_00429200(TxnPacket *msg, int lid, int gid, bool allowed, int pid,
                                              int reason)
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
void Fesl::TheaterService::FUN_004292A0(TxnPacket *fields, int lid, int gid, int pid,
                                              const FieldPair *pairs, int count)
{
    fields->Clear();
    fields->SetMessageType(0x50454e54);
    fields->SetUnk28(3);
    fields->SetNumber("LID", lid);
    fields->SetNumber("GID", gid);
    fields->SetNumber("PID", pid);
    for (int i = 0; i < count; ++i)
    {
        int storage[16];
        char *name = reinterpret_cast<char *>(storage);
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
    object->SetNumber(DAT_00AE32BC, lid);
    object->SetNumber(DAT_00AE32B8, gid);
}

// FUNCTION: 0x004293F0
void Fesl::TheaterService::FUN_004293F0(TxnPacket *fields, unsigned lid, unsigned gid, unsigned pid,
                                              int type, const char *reason)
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
void Fesl::TheaterService::FUN_004294D0(TxnPacket *obj, unsigned lid, unsigned gid,
                                              const __int64 *values, unsigned count, int action, unsigned timo)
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
    packet->SetNumber(DAT_00AE32BC, value);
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
void Fesl::TheaterService::FUN_004296C0(TxnPacket *obj, unsigned lid, unsigned gid, unsigned *ids,
                                              unsigned count)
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
    int buf[8];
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

// FUNCTION: 0x0042DF00
void Fesl::TheaterService::FUN_0042DF00(TxnPacket *object, int type)
{
    object->Clear();
    object->SetMessageType(0x5247414d);
    object->SetUnk28(3);
    switch (type)
    {
    case 0:
        object->SetString(DAT_00AE39A0, DAT_00AE4044);
        break;
    case 1:
        object->SetString(DAT_00AE39A0, DAT_00AE4048);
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
void Fesl::TheaterService::FUN_0042E070(TxnPacket *object, int lid, int gid, int intPort, int port,
                                              int)
{
    int buf[16];
    object->Clear();
    object->SetMessageType(0x48545253);
    object->SetUnk28(3);
    object->SetNumber("LID", lid);
    object->SetNumber("GID", gid);
    object->SetNumber("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus(0x61646472, 0, 0, 0);
    if (addr != 0)
    {
        sprintf(reinterpret_cast<char *>(buf), "%hu.%hu.%hu.%hu", addr >> 24, static_cast<unsigned char>(addr >> 16),
                static_cast<unsigned char>(addr >> 8), static_cast<unsigned char>(addr));
        object->SetNumber("INT-PORT", intPort);
        object->SetString("INT-IP", reinterpret_cast<char *>(buf));
    }
}

const char DAT_00AE32BC[] = "LID";
const char DAT_00AE32B8[] = "GID";
const char DAT_00AE3FC4[] = "START";
const char *PTR_DAT_00bf13ac = "2";
const char DAT_00AE39A0[] = "TYPE";
const char DAT_00AE4044[] = "G";
const char DAT_00AE4048[] = "P";
