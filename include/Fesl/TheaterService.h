#pragma once

#include "Fesl/HubService.h"

class ServiceHubImpl;

namespace Fesl
{

class TagFieldReader;

// The lobby service factory at 0x004297C0 allocates 0xC bytes and
// installs 0x00AE3DF0 at +0 and 0x00AE3DDC at +4.
class TheaterService : public TxnService, public HubService
{
  public:
    // The create-game request read by 0x0042D700 (MAGC).
    struct GameRequest
    {
        char pad0[4];
        char version[0x80];      // +0x004
        unsigned lid, qlen;      // +0x084
        char reserveHost;        // +0x08C
        char name[0x83];         // +0x08D
        int type;                // +0x110
        unsigned intPort;        // +0x114
        char password;           // +0x118
        char pad119[3];          //
        TagFieldReader *attrs;   // +0x11C
        __int64 *ids;            // +0x120
        unsigned count, timeout; // +0x124
        char ugid[0x40];         // +0x12C
        char secret[0x80];       // +0x16C
        int sgPort;              // +0x1EC
        char sid[0x20];          // +0x1F0
        int xlspPort;            // +0x210
        char xlspName[0x40];     // +0x214
        char rt[0x80];           // +0x254
        int join;                // +0x2D4
        char pad2D8[8];          //
        char hxfr;               // +0x2E0
        char pad2E1[3];          //
        int httype;              // +0x2E4
        unsigned maxPlayers;     // +0x2E8
        unsigned maxObservers;   // +0x2EC
        char disable;            // +0x2F0
    };
    struct LobbyLimits
    {
        int maxPlayers;
        int maxObservers;
    };

    struct ObserverCounts
    {
        int unk00;
        int numObservers;
    };

    struct FieldPair
    {
        const char *name;
        const char *value;
    };

    explicit TheaterService(::ServiceHubImpl *hub);
    void FUN_004238B0(); // 0x004238B0, fills the lobby command table

    virtual ::TransactorImpl *vf00();               // 0x00428B40
    virtual LegacyCommand *vf04(TxnPacket *fields); // 0x00428B60
    // 0x0042B840 (folded implicit scalar deleting destructor)
    virtual void CONN(TxnPacket *buf, const char *prod, const char *vers, const char *plat, const char *locale,
                      const char *sdk); // 0x00428C30
    virtual void USER(TxnPacket *fields, const char *a, const char *b, const char *c, const char *d,
                      const char *e);     // 0x00428CE0
    virtual void RLST(TxnPacket *packet); // 0x00428BC0
    virtual void LLST(TxnPacket *, char, char, char, char, unsigned, TagFieldReader *, const char *, const char *,
                      const char *, const char *); // 0x00428D60
    virtual void GLST(TxnPacket *, unsigned, int, bool, bool, bool, bool, unsigned, TagFieldReader *, const char *,
                      const char *, int, unsigned, const char *,
                      const char *); // 0x0042D4B0
    virtual void FUN_00428BE0(TxnPacket *fields, int,
                              int);                    // 0x00428BE0
    virtual void GDATByUid(TxnPacket *, __int64, int); // 0x0042D670
    virtual void GDATByUser(TxnPacket *, const char *,
                            int); // 0x0042D600
    virtual void GDAT(TxnPacket *self, int param2,
                      int param3); // 0x00428E50
    virtual void CGAM(TxnPacket *, const GameRequest *,
                      unsigned); // 0x0042D700
    virtual void UGAMMaxPlayers(TxnPacket *, int, int, int, const LobbyLimits *,
                                const ObserverCounts *); // 0x00428EF0
    virtual void UGAM(TxnPacket *, unsigned, unsigned, const char *, TagFieldReader *, int,
                      const char *); // 0x00428F80
    virtual void UGDE(TxnPacket *, int, int,
                      TagFieldReader *); // 0x00429020
    virtual void UPLA(TxnPacket *, int, int, int, TagFieldReader *,
                      int);                                                     // 0x00429080
    virtual void UBRA(TxnPacket *message, int param2, int param3, char param4); // 0x00429100
    virtual void FUN_0042DE80(TxnPacket *fields, int unused, unsigned port, unsigned intPort, int type,
                              TagFieldReader *attrs, __int64 *groups, unsigned count, int playerType,
                              __int64 groupId); // 0x0042DE80
    virtual void EGAMByUid(TxnPacket *fields, __int64 userId, unsigned port, unsigned intPort, int type,
                           TagFieldReader *attrs, __int64 *groups, unsigned count, int playerType,
                           __int64 groupId); // 0x0042DDC0
    virtual void EGAMByUser(TxnPacket *fields, const char *user, unsigned port, unsigned intPort, int type,
                            TagFieldReader *attrs, __int64 *groups, unsigned count, int playerType,
                            __int64 groupId); // 0x0042DD20
    virtual void EGAM(TxnPacket *fields, int lid, int gid, unsigned port, unsigned internalPort, TagFieldReader *attrs,
                      __int64 *groups, unsigned count, int type,
                      __int64 groupId); // 0x00429160
    virtual void ECNL(TxnPacket *message, int param2,
                      int param3); // 0x004291C0
    virtual void EGRS(TxnPacket *msg, int lid, int gid, bool allowed, int pid,
                      int reason);                                         // 0x00429200
    virtual void PENT(TxnPacket *, int, int, int, const FieldPair *, int); // 0x004292A0
    virtual void PLVT(TxnPacket *self, int a, int b,
                      int c);                  // 0x00429350
    virtual void RGAMByType(TxnPacket *, int); // 0x0042DF00
    virtual void RGAM(TxnPacket *object, int lid,
                      int gid);           // 0x004293B0
    virtual void PING(TxnPacket *fields); // 0x00428C10
    virtual void ABUS(TxnPacket *p, unsigned lid, unsigned gid, unsigned pid, int type,
                      const char *reason); // 0x004293F0
    virtual void RESV(TxnPacket *obj, unsigned lid, unsigned gid, const __int64 *values, unsigned count, int action,
                      unsigned timo); // 0x004294D0
    virtual void PCNT(TxnPacket *packet,
                      int value); // 0x004295B0
    virtual void HLST(TxnPacket *, int, int,
                      int);                           // 0x0042DF60
    virtual void FUN_0042DFC0(TxnPacket *, int, int); // 0x0042DFC0
    virtual void HXFR(TxnPacket *, int, int, int,
                      char); // 0x0042E000
    virtual void HTRS(TxnPacket *, int, int, int, int,
                      int); // 0x0042E070
    virtual void QKCK(TxnPacket *p, int lid, int gid, int pid,
                      int reason); // 0x004295E0
    virtual void DQEG(TxnPacket *self, int a, int b,
                      int c); // 0x00429660
    virtual void UQUE(TxnPacket *obj, unsigned lid, unsigned gid, unsigned *ids,
                      unsigned count); // 0x004296C0
    virtual void WriteEGAM(TxnPacket *, unsigned, unsigned, TagFieldReader *, __int64 *, unsigned, int,
                           __int64); // 0x0042DB70

  private:
    void WriteJoin(TxnPacket *fields, int status); // 0x00428E90
};

} // namespace Fesl
