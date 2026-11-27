// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /arch:SSE2 /GF /MT /GR-
#include "Fesl/FeslUnknown_00428B40.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_0042F830.h"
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
int Fesl::FeslUnknown_00428B40::vf00() {
  FeslUnknown_0042F830 *hub = GetHub();
  int state;
  memcpy(&state, hub->padE4 + 0x10, sizeof(state));
  return state;
}

// FUNCTION: 0x00428B60
Fesl::LegacyCommand *
Fesl::FeslUnknown_00428B40::vf04(FeslUnknown_0041F960 *fields) {
  int code = fields->GetMessageType();
  if (code == -1)
    return 0;

  LegacyCommand **cursor = PTR_PTR_00bf13b0;
  LegacyCommand *entry = *cursor;
  while (entry) {
    if (entry->code == static_cast<unsigned>(code))
      return *cursor;
    ++cursor;
    entry = *cursor;
  }
  return 0;
}

// FUNCTION: 0x00428BC0
void Fesl::FeslUnknown_00428B40::FUN_00428BC0(FeslUnknown_0041F960 *packet) {
  packet->FUN_0041FE20();
  packet->SetMessageType(0x524c5354);
  packet->SetUnk28(3);
}

// FUNCTION: 0x00428BE0
void Fesl::FeslUnknown_00428B40::FUN_00428BE0(FeslUnknown_0041F960 *fields, int,
                                              int) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x47444154);
  fields->SetUnk28(3);
  fields->SetStatus(-0x70);
}

// FUNCTION: 0x00428C10
void Fesl::FeslUnknown_00428B40::FUN_00428C10(FeslUnknown_0041F960 *fields) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x50494e47);
  fields->SetUnk28(3);
}

// FUNCTION: 0x00428C30
void Fesl::FeslUnknown_00428B40::FUN_00428C30(
    FeslUnknown_0041F960 *__restrict buf, const char *prod, const char *vers,
    const char *plat, const char *locale, const char *sdk) {
  buf->FUN_0041FE20();
  buf->SetMessageType(0x434f4e4e);
  buf->SetUnk28(3);
  buf->FUN_00424690("PROT", PTR_DAT_00bf13ac);
  buf->FUN_00424690("PROD", prod);
  buf->FUN_00424690("VERS", vers);
  if (plat && strlen(plat) != 0)
    buf->FUN_00424690("PLAT", plat);
  buf->FUN_00424690("LOCALE", locale);
  buf->FUN_00424690("SDKVERSION", sdk);
}

// FUNCTION: 0x00428CE0
void Fesl::FeslUnknown_00428B40::FUN_00428CE0(FeslUnknown_0041F960 *fields,
                                              const char *a, const char *b,
                                              const char *c, const char *d,
                                              const char *e) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x55534552);
  fields->SetUnk28(3);
  fields->FUN_00424690("CID", a);
  fields->FUN_00424690("MAC", b);
  fields->FUN_00424690("SKU", c);
  fields->FUN_00424690("LKEY", d);
  fields->FUN_00424690("NAME", e);
}

// FUNCTION: 0x00428E50
void Fesl::FeslUnknown_00428B40::FUN_00428E50(FeslUnknown_0041F960 *self,
                                              int param2, int param3) {
  self->FUN_0041FE20();
  self->SetMessageType(0x47444154);
  self->SetUnk28(3);
  self->FUN_00424580(DAT_00AE32BC, param2);
  self->FUN_00424580(DAT_00AE32B8, param3);
}

// FUNCTION: 0x00428E90
void Fesl::FeslUnknown_00428B40::FUN_00428E90(FeslUnknown_0041F960 *object,
                                              int status) {
  switch (status) {
  case 0:
    object->FUN_00424690("JOIN", "O");
    break;
  case 1:
    object->FUN_00424690("JOIN", "W");
    break;
  case 2:
    object->FUN_00424690("JOIN", "C");
    break;
  }
}

// FUNCTION: 0x00428EF0
void Fesl::FeslUnknown_00428B40::FUN_00428EF0(FeslUnknown_0041F960 *target,
                                              int lid, int gid, int status,
                                              const LobbyLimits *limits,
                                              const ObserverCounts *counts) {
  target->FUN_0041FE20();
  target->SetMessageType(0x5547414d);
  target->SetUnk28(3);
  target->FUN_00424580("LID", lid);
  target->FUN_00424580("GID", gid);
  FUN_00428E90(target, status);
  target->FUN_00424580("MAX-PLAYERS", limits->maxPlayers);
  target->FUN_00424580("B-maxObservers", limits->maxObservers);
  target->FUN_00424580("B-numObservers", counts->numObservers);
}

// FUNCTION: 0x00429100
void Fesl::FeslUnknown_00428B40::FUN_00429100(FeslUnknown_0041F960 *message,
                                              int param2, int param3,
                                              char param4) {
  message->FUN_0041FE20();
  message->SetMessageType(0x55425241);
  message->SetUnk28(3);
  message->FUN_00424580(DAT_00AE32BC, param2);
  message->FUN_00424580(DAT_00AE32B8, param3);
  message->FUN_00424580(DAT_00AE3FC4, param4 != 0);
}

// FUNCTION: 0x00429160
void Fesl::FeslUnknown_00428B40::FUN_00429160(FeslUnknown_0041F960 *fields,
                                              int lid, int gid, unsigned port,
                                              unsigned internalPort,
                                              void *callback, __int64 *groups,
                                              unsigned count, int type,
                                              __int64 groupId) {
  FUN_0042DB70(fields, port, internalPort, callback, groups, count, type,
               groupId);
  fields->FUN_00424580("LID", lid);
  fields->FUN_00424580("GID", gid);
}

// FUNCTION: 0x004291C0
void Fesl::FeslUnknown_00428B40::FUN_004291C0(FeslUnknown_0041F960 *message,
                                              int param2, int param3) {
  message->FUN_0041FE20();
  message->SetMessageType(0x45434E4C);
  message->SetUnk28(3);
  message->FUN_00424580("LID", param2);
  message->FUN_00424580("GID", param3);
}

// FUNCTION: 0x00429200
void Fesl::FeslUnknown_00428B40::FUN_00429200(FeslUnknown_0041F960 *msg,
                                              int lid, int gid, bool allowed,
                                              int pid, int reason) {
  int storage[7];
  char *buf = (char *)storage;
  msg->FUN_0041FE20();
  msg->SetMessageType(0x45475253);
  msg->SetUnk28(3);
  msg->FUN_00424580("LID", lid);
  msg->FUN_00424580("GID", gid);
  msg->FUN_00424580("ALLOWED", allowed ? 1 : 0);
  msg->FUN_00424580("PID", pid);
  sprintf(buf, "%d", reason);
  if (!allowed)
    msg->FUN_00424690("REASON", buf);
}

// FUNCTION: 0x004292A0
void Fesl::FeslUnknown_00428B40::FUN_004292A0(FeslUnknown_0041F960 *fields,
                                              int lid, int gid, int pid,
                                              const FieldPair *pairs,
                                              int count) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x50454e54);
  fields->SetUnk28(3);
  fields->FUN_00424580("LID", lid);
  fields->FUN_00424580("GID", gid);
  fields->FUN_00424580("PID", pid);
  for (int i = 0; i < count; ++i) {
    int storage[16];
    char *name = reinterpret_cast<char *>(storage);
    name[0] = 0;
    memset(name + 1, 0, 63);
    sprintf(name, "P-%s", pairs[i].name);
    fields->FUN_00424690(name, pairs[i].value);
  }
}

// FUNCTION: 0x00429350
void Fesl::FeslUnknown_00428B40::FUN_00429350(FeslUnknown_0041F960 *self, int a,
                                              int b, int c) {
  self->FUN_0041FE20();
  self->SetMessageType(0x504c5654);
  self->SetUnk28(3);
  self->FUN_00424580("LID", a);
  self->FUN_00424580("GID", b);
  self->FUN_00424580("PID", c);
}

// FUNCTION: 0x004293B0
void Fesl::FeslUnknown_00428B40::FUN_004293B0(FeslUnknown_0041F960 *object,
                                              int lid, int gid) {
  object->FUN_0041FE20();
  object->SetMessageType(0x5247414d);
  object->SetUnk28(3);
  object->FUN_00424580(DAT_00AE32BC, lid);
  object->FUN_00424580(DAT_00AE32B8, gid);
}

// FUNCTION: 0x004293F0
void Fesl::FeslUnknown_00428B40::FUN_004293F0(FeslUnknown_0041F960 *fields,
                                              unsigned lid, unsigned gid,
                                              unsigned pid, int type,
                                              const char *reason) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x41425553);
  fields->SetUnk28(3);
  fields->FUN_00424580("LID", lid);
  fields->FUN_00424580("GID", gid);
  if (pid)
    fields->FUN_00424580("PID", pid);
  const char *s;
  switch (type) {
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
    fields->FUN_00424690("TYPE", s);
  if (reason && strlen(reason))
    fields->FUN_00424690("REASON", reason);
}

// FUNCTION: 0x004294D0
void Fesl::FeslUnknown_00428B40::FUN_004294D0(FeslUnknown_0041F960 *obj,
                                              unsigned lid, unsigned gid,
                                              const __int64 *values,
                                              unsigned count, int action,
                                              unsigned timo) {
  int buffer[64];
  obj->FUN_0041FE20();
  obj->SetMessageType(0x52455356);
  obj->SetUnk28(3);
  ((char *)buffer)[0] = 0;
  FUN_00420C20(values, count, (char *)buffer, 256, 59);
  obj->FUN_00424580("LID", lid);
  obj->FUN_00424580("GID", gid);
  obj->FUN_00424690("UIDS", (char *)buffer);
  obj->FUN_00424580("TIMO", timo);
  switch (action) {
  case 0:
    obj->FUN_00424690("ACTION", "HLD");
    break;
  case 1:
    obj->FUN_00424690("ACTION", "REL");
    break;
  case 2:
    obj->FUN_00424690("ACTION", "RAL");
    break;
  }
}

// FUNCTION: 0x004295B0
void Fesl::FeslUnknown_00428B40::FUN_004295B0(FeslUnknown_0041F960 *packet,
                                              int value) {
  packet->FUN_0041FE20();
  packet->SetMessageType(0x50434e54);
  packet->SetUnk28(3);
  packet->FUN_00424580(DAT_00AE32BC, value);
}

// FUNCTION: 0x004295E0
void Fesl::FeslUnknown_00428B40::FUN_004295E0(FeslUnknown_0041F960 *p, int lid,
                                              int gid, int pid, int reason) {
  int buffer[4];
  p->FUN_0041FE20();
  p->SetMessageType(0x514b434b);
  p->SetUnk28(3);
  p->FUN_00424580("LID", lid);
  p->FUN_00424580("GID", gid);
  p->FUN_00424580("PID", pid);
  sprintf((char *)buffer, "%d", reason);
  p->FUN_00424690("REASON", (char *)buffer);
}

// FUNCTION: 0x00429660
void Fesl::FeslUnknown_00428B40::FUN_00429660(FeslUnknown_0041F960 *self, int a,
                                              int b, int c) {
  self->FUN_0041FE20();
  self->SetMessageType(0x44514547);
  self->SetUnk28(3);
  self->FUN_00424580("LID", a);
  self->FUN_00424580("GID", b);
  self->FUN_00424580("PID", c);
}

// FUNCTION: 0x004296C0
void Fesl::FeslUnknown_00428B40::FUN_004296C0(FeslUnknown_0041F960 *obj,
                                              unsigned lid, unsigned gid,
                                              unsigned *ids, unsigned count) {
  int tempStorage[4];
  int queueStorage[128];
  char *temp = (char *)tempStorage;
  char *queue = (char *)queueStorage;
  obj->FUN_0041FE20();
  obj->SetMessageType(0x55515545);
  obj->SetUnk28(3);
  obj->FUN_00424580("LID", lid);
  obj->FUN_00424580("GID", gid);
  queue[0] = 0;
  for (unsigned i = 0; i < count; ++i) {
    if (i == 0)
      sprintf(temp, "%d", ids[i]);
    else
      sprintf(temp, ",%d", ids[i]);
    strcat(queue, temp);
  }
  if (count > 0)
    obj->FUN_00424690("QUEUE", queue);
}

// FUNCTION: 0x0042D600
void Fesl::FeslUnknown_00428B40::FUN_0042D600(FeslUnknown_0041F960 *object,
                                              const char *user, int type) {
  object->FUN_0041FE20();
  object->SetMessageType(0x47444154);
  object->SetUnk28(3);
  object->FUN_00424690("USER", user);
  switch (type) {
  case 0:
    object->FUN_00424690("TYPE", "G");
    break;
  case 1:
    object->FUN_00424690("TYPE", "P");
    break;
  }
}

// FUNCTION: 0x0042D670
void Fesl::FeslUnknown_00428B40::FUN_0042D670(FeslUnknown_0041F960 *msg,
                                              __int64 uid, int type) {
  int buf[8];
  msg->FUN_0041FE20();
  msg->SetMessageType(0x47444154);
  msg->SetUnk28(3);
  sprintf((char *)buf, "%I64d", uid);
  msg->FUN_00424690("UID", (char *)buf);
  switch (type) {
  case 0:
    msg->FUN_00424690("TYPE", "G");
    break;
  case 1:
    msg->FUN_00424690("TYPE", "P");
    break;
  }
}

// FUNCTION: 0x0042DF00
void Fesl::FeslUnknown_00428B40::FUN_0042DF00(FeslUnknown_0041F960 *object,
                                              int type) {
  object->FUN_0041FE20();
  object->SetMessageType(0x5247414d);
  object->SetUnk28(3);
  switch (type) {
  case 0:
    object->FUN_00424690(DAT_00AE39A0, DAT_00AE4044);
    break;
  case 1:
    object->FUN_00424690(DAT_00AE39A0, DAT_00AE4048);
    break;
  }
}

// FUNCTION: 0x0042DF60
void Fesl::FeslUnknown_00428B40::FUN_0042DF60(FeslUnknown_0041F960 *fields,
                                              int lobbyId, int gameId,
                                              int hostPlayerId) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x484c5354);
  fields->SetUnk28(3);
  fields->FUN_00424580("LID", lobbyId);
  fields->FUN_00424580("GID", gameId);
  fields->FUN_00424580("HPID", hostPlayerId);
}

// FUNCTION: 0x0042DFC0
void Fesl::FeslUnknown_00428B40::FUN_0042DFC0(FeslUnknown_0041F960 *fields,
                                              int lobbyId, int gameId) {
  fields->FUN_0041FE20();
  fields->SetMessageType(0x4841434b);
  fields->SetUnk28(3);
  fields->FUN_00424580("LID", lobbyId);
  fields->FUN_00424580("GID", gameId);
}

// FUNCTION: 0x0042E000
void Fesl::FeslUnknown_00428B40::FUN_0042E000(FeslUnknown_0041F960 *object,
                                              int lid, int gid, int pid,
                                              char keep) {
  object->FUN_0041FE20();
  object->SetMessageType(0x48584652);
  object->SetUnk28(3);
  object->FUN_00424580("LID", lid);
  object->FUN_00424580("GID", gid);
  object->FUN_00424580("PID", pid);
  object->FUN_00424580("HKEEP", keep != 0);
}

// FUNCTION: 0x0042E070
void Fesl::FeslUnknown_00428B40::FUN_0042E070(FeslUnknown_0041F960 *object,
                                              int lid, int gid, int intPort,
                                              int port, int) {
  int buf[16];
  object->FUN_0041FE20();
  object->SetMessageType(0x48545253);
  object->SetUnk28(3);
  object->FUN_00424580("LID", lid);
  object->FUN_00424580("GID", gid);
  object->FUN_00424580("PORT", port);
  unsigned addr = DirtySDK::NetConnStatus(0x61646472, 0, 0, 0);
  if (addr != 0) {
    sprintf(reinterpret_cast<char *>(buf), "%hu.%hu.%hu.%hu", addr >> 24,
            static_cast<unsigned char>(addr >> 16),
            static_cast<unsigned char>(addr >> 8),
            static_cast<unsigned char>(addr));
    object->FUN_00424580("INT-PORT", intPort);
    object->FUN_00424690("INT-IP", reinterpret_cast<char *>(buf));
  }
}
