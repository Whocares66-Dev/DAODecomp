class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk04;
    void (__thiscall **unk08)(GRefCountBaseImpl*);
    int unk0C;
};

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

class GASActionBuffer : public GRefCountBaseImpl {
public:
    GASActionBuffer(GASStringContext* context, GASActionBufferData* data) throw();
    virtual ~GASActionBuffer() throw();
    GASActionBufferData* unk10;
    volatile int unk14, unk18, unk1C;
    volatile GASString unk20;
    int unk24;
};

// Retains the action data and initializes the buffer's string from its context.
// FUNCTION: 0x00937660
GASActionBuffer::GASActionBuffer(GASStringContext* context, GASActionBufferData* data) throw()
{
    if (data)
        (*data->unk08)(data);
    unk10 = data;
    GASGlobalContext* global = context->global;
    const GASString& string = global->unk10;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    GASStringNode* node = string.node;
    unk20.node = node;
    ++node->refCount;
    unk24 = -1;
}
