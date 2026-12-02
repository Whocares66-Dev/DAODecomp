#pragma once

#include "Fesl/FeslUnknown_00421660.h"

class ServiceHubImpl;

namespace Fesl
{

class FeslUnknown_0041D1C0;

// The lobby service factory at 0x004297C0 allocates 0xC bytes and
// installs 0x00AE3DF0 at +0 and 0x00AE3DDC at +4.
class FeslUnknown_00428B40 : public FeslUnknown_00431180, public FeslUnknown_00421660
{
  public:
    struct GameRequest;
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

    explicit FeslUnknown_00428B40(::ServiceHubImpl *hub);
    void FUN_004238B0(); // 0x004238B0, fills the lobby command table

    virtual int vf00();                                        // 0x00428B40
    virtual LegacyCommand *vf04(FeslUnknown_0041F960 *fields); // 0x00428B60
    virtual __forceinline ~FeslUnknown_00428B40()
    {
    } // 0x0042B840
    virtual void FUN_00428C30(FeslUnknown_0041F960 *buf, const char *prod, const char *vers, const char *plat,
                              const char *locale, const char *sdk); // 0x00428C30
    virtual void FUN_00428CE0(FeslUnknown_0041F960 *fields, const char *a, const char *b, const char *c, const char *d,
                              const char *e);                // 0x00428CE0
    virtual void FUN_00428BC0(FeslUnknown_0041F960 *packet); // 0x00428BC0
    virtual void FUN_00428D60(FeslUnknown_0041F960 *, char, char, char, char, unsigned, FeslUnknown_0041D1C0 *,
                              const char *, const char *, const char *, const char *); // 0x00428D60
    virtual void FUN_0042D4B0(FeslUnknown_0041F960 *, unsigned, int, bool, bool, bool, bool, unsigned, void *,
                              const char *, const char *, int, unsigned, const char *,
                              const char *); // 0x0042D4B0
    virtual void FUN_00428BE0(FeslUnknown_0041F960 *fields, int,
                              int);                                  // 0x00428BE0
    virtual void FUN_0042D670(FeslUnknown_0041F960 *, __int64, int); // 0x0042D670
    virtual void FUN_0042D600(FeslUnknown_0041F960 *, const char *,
                              int); // 0x0042D600
    virtual void FUN_00428E50(FeslUnknown_0041F960 *self, int param2,
                              int param3); // 0x00428E50
    virtual void FUN_0042D700(FeslUnknown_0041F960 *, const GameRequest *,
                              unsigned); // 0x0042D700
    virtual void FUN_00428EF0(FeslUnknown_0041F960 *, int, int, int, const LobbyLimits *,
                              const ObserverCounts *); // 0x00428EF0
    virtual void FUN_00428F80(FeslUnknown_0041F960 *, unsigned, unsigned, const char *, FeslUnknown_0041D1C0 *, int,
                              const char *); // 0x00428F80
    virtual void FUN_00429020(FeslUnknown_0041F960 *, int, int,
                              FeslUnknown_0041D1C0 *); // 0x00429020
    virtual void FUN_00429080(FeslUnknown_0041F960 *, int, int, int, FeslUnknown_0041D1C0 *,
                              int);                                                                      // 0x00429080
    virtual void FUN_00429100(FeslUnknown_0041F960 *message, int param2, int param3, char param4);       // 0x00429100
    virtual void FUN_0042DE80(FeslUnknown_0041F960 *, int, int, int, int, int, int, int, int, int, int); // 0x0042DE80
    virtual void FUN_0042DDC0(FeslUnknown_0041F960 *, int, int, int, int, int, int, int, int, int, int,
                              int); // 0x0042DDC0
    virtual void FUN_0042DD20(FeslUnknown_0041F960 *, const char *, int, int, int, int, const char *, int, int, int,
                              int); // 0x0042DD20
    virtual void FUN_00429160(FeslUnknown_0041F960 *fields, int lid, int gid, unsigned port, unsigned internalPort,
                              void *callback, __int64 *groups, unsigned count, int type, __int64 groupId); // 0x00429160
    virtual void FUN_004291C0(FeslUnknown_0041F960 *message, int param2,
                              int param3); // 0x004291C0
    virtual void FUN_00429200(FeslUnknown_0041F960 *msg, int lid, int gid, bool allowed, int pid,
                              int reason);                                                    // 0x00429200
    virtual void FUN_004292A0(FeslUnknown_0041F960 *, int, int, int, const FieldPair *, int); // 0x004292A0
    virtual void FUN_00429350(FeslUnknown_0041F960 *self, int a, int b,
                              int c);                       // 0x00429350
    virtual void FUN_0042DF00(FeslUnknown_0041F960 *, int); // 0x0042DF00
    virtual void FUN_004293B0(FeslUnknown_0041F960 *object, int lid,
                              int gid);                      // 0x004293B0
    virtual void FUN_00428C10(FeslUnknown_0041F960 *fields); // 0x00428C10
    virtual void FUN_004293F0(FeslUnknown_0041F960 *p, unsigned lid, unsigned gid, unsigned pid, int type,
                              const char *reason); // 0x004293F0
    virtual void FUN_004294D0(FeslUnknown_0041F960 *obj, unsigned lid, unsigned gid, const __int64 *values,
                              unsigned count, int action, unsigned timo); // 0x004294D0
    virtual void FUN_004295B0(FeslUnknown_0041F960 *packet,
                              int value); // 0x004295B0
    virtual void FUN_0042DF60(FeslUnknown_0041F960 *, int, int,
                              int);                              // 0x0042DF60
    virtual void FUN_0042DFC0(FeslUnknown_0041F960 *, int, int); // 0x0042DFC0
    virtual void FUN_0042E000(FeslUnknown_0041F960 *, int, int, int,
                              char); // 0x0042E000
    virtual void FUN_0042E070(FeslUnknown_0041F960 *, int, int, int, int,
                              int); // 0x0042E070
    virtual void FUN_004295E0(FeslUnknown_0041F960 *p, int lid, int gid, int pid,
                              int reason); // 0x004295E0
    virtual void FUN_00429660(FeslUnknown_0041F960 *self, int a, int b,
                              int c); // 0x00429660
    virtual void FUN_004296C0(FeslUnknown_0041F960 *obj, unsigned lid, unsigned gid, unsigned *ids,
                              unsigned count); // 0x004296C0
    virtual void FUN_0042DB70(FeslUnknown_0041F960 *, unsigned, unsigned, void *, __int64 *, unsigned, int,
                              __int64); // 0x0042DB70

  private:
    void FUN_00428E90(FeslUnknown_0041F960 *fields, int status); // 0x00428E90
};

typedef char FeslUnknown_00428B40_size[sizeof(FeslUnknown_00428B40) == 0xC ? 1 : -1];

} // namespace Fesl
