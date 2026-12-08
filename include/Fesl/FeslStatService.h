#pragma once

class OnlineFeatures;

namespace Fesl
{

struct StatValue
{
    int type;
    int flags;
    const char *name;
    union {
        float value;
        int raw;
    };
    const char *text;
    StatValue() : type(0), flags(1), name(0), value(0.0f), text(0)
    {
    }
};

struct StatOwner
{
    __int64 persona;
    int type;
    StatOwner() : persona(0), type(0)
    {
    }
    StatOwner(__int64 p, int t) : persona(p), type(t)
    {
    }
};

struct StatUpdate
{
    StatOwner owner;
    int count;
    StatValue *stats;
    StatUpdate() : count(0), stats(0)
    {
    }
};

class TxnPacket;

} // namespace Fesl

// 0x0042C2E0: writes the stats as indexed fields under the prefix (UpdateStats, 0x0042CD40).
void FUN_0042C2E0(Fesl::TxnPacket *request, const char *prefix, Fesl::StatValue *stats, unsigned count);
