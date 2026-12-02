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

class FeslUnknown_0041F960;

class AsyncRequest
{
  public:
    void FUN_00433700(void *a, OnlineFeatures *self, void (OnlineFeatures::*cb)(void *, int), int b, int timeout);
};

class Persona
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual __int64 vf08();
};

class AccountManager
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual Persona *vf28();
};

class StatService
{
  public:
    virtual AsyncRequest *vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void *request, StatUpdate *update, int count);
};

} // namespace Fesl

// 0x0042C2E0: writes the stats as indexed fields under the prefix (UpdateStats, 0x0042CD40).
void FUN_0042C2E0(Fesl::FeslUnknown_0041F960 *request, const char *prefix, Fesl::StatValue *stats, unsigned count);
