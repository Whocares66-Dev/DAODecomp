#pragma once
#include "GRefCountBase.h"
#include "GRefCountImpl.h"

class GASActionBufferData : public GRefCountBaseImpl
{
};

struct GASStringNode
{
    int unk00[3];
    unsigned refCount;
};

struct GASString
{
    GASStringNode *node;
};

class GASGlobalContext;

struct GASStringContext
{
    GASGlobalContext *global;
};

class GASActionBuffer : public GRefCountBase<GASActionBuffer>
{
  public:
    GASActionBuffer(GASStringContext *context, GASActionBufferData *data) throw();
    virtual ~GASActionBuffer() throw();
    GASActionBufferData *unk10;
    volatile int unk14, unk18, unk1C;
    volatile GASString unk20;
    int unk24;
};
