#pragma once

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk04;
    void (__thiscall **unk08)(GRefCountBaseImpl*);
    int unk0C;
};

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

class GASActionBufferData : public GRefCountBaseImpl {};

struct GASStringNode {
    int unk00[3];
    unsigned refCount;
};

struct GASString {
    GASStringNode* node;
};

struct GASGlobalContext {
    char pad0[16];
    GASString unk10;
};

struct GASStringContext {
    GASGlobalContext* global;
};

class GASActionBuffer : public GRefCountBase<GASActionBuffer> {
public:
    GASActionBuffer(GASStringContext* context, GASActionBufferData* data) throw();
    virtual ~GASActionBuffer() throw();
    GASActionBufferData* unk10;
    volatile int unk14, unk18, unk1C;
    volatile GASString unk20;
    int unk24;
};


