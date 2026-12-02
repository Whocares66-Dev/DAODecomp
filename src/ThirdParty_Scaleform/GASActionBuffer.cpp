#include "GASActionBuffer.h"
#include "GASGlobalContext.h"

struct GASActionBufferRefObj
{
    char pad[12];
    int unkC;
    void FUN_009802B0();
};
struct GASActionBufferDataA
{
    GASActionBufferRefObj **data;
    char pad[12];
    void FUN_00934A90(unsigned);
};
struct GASActionBufferReceiver
{
    GASActionBufferRefObj *FUN_009804B0(const char *);
};
struct Log
{
    virtual void unused();
    virtual bool enabled();
};
void FUN_0092FDD0(char *, const char *, ...);
__forceinline bool BufferEmpty(unsigned size, char *text)
{
    if (size < 1 || *text == 0)
        return true;
    return false;
}
struct GASActionBufferBuffer
{
    char pad[16];
    char *text;
    unsigned size;
    __forceinline bool IsEmpty() const
    {
        if (size < 1 || *text == 0)
            return true;
        return false;
    }
};
struct GASActionBufferContext
{
    int pad[4];
    __forceinline char *GetData()
    {
        return (char *)this + 0x10;
    }
};
struct ProcessDeclDictReceiver
{
    char pad[16];
    GASActionBufferBuffer *buffer;
    GASActionBufferDataA data;
    unsigned offset;
    void ProcessDeclDict(GASActionBufferContext **context, unsigned start, unsigned length, Log *log);
};
// Processes the dictionary in the action buffer.

// From src/ThirdParty_Scaleform/0x00937660_FUN_00937660.cpp

// FUNCTION: 0x00937660
GASActionBuffer::GASActionBuffer(GASStringContext *context, GASActionBufferData *data) throw()
{
    if (data)
        data->pRefCountImpl->pAddRef(data);
    unk10 = data;
    GASGlobalContext *global = context->global;
    const M10 &string = global->m10;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    GASStringNode *node = string.node;
    unk20.node = node;
    ++node->refCount;
    unk24 = -1;
}

// From src/ThirdParty_Scaleform/0x00935F40_FUN_00935F40.cpp
// FUNCTION: 0x00935F40
void ProcessDeclDictReceiver::ProcessDeclDict(GASActionBufferContext **context, unsigned start, unsigned length,
                                              Log *log)
{
    char *text = BufferEmpty(buffer->size, buffer->text) ? 0 : buffer->text;
    if (offset == start)
        return;
    if (offset != (unsigned)-1)
    {
        if (log->enabled())
            FUN_0092FDD0((char *)log,
                         "Error: ProcessDeclDict(%d, %d) - DeclDict was already "
                         "processed at %d\n",
                         start, length, offset);
        return;
    }
    offset = start;
    unsigned count = ((unsigned char)text[start + 4] << 8) | (unsigned char)text[start + 3];
    unsigned pos = start + 2;
    data.FUN_00934A90(count);
    for (unsigned i = 0; i < count; ++i)
    {
        GASActionBufferRefObj *obj =
            ((GASActionBufferReceiver *)((*context)->GetData() + 0x22c))->FUN_009804B0(text + pos + 3);
        ++obj->unkC;
        GASActionBufferRefObj **slot = &data.data[i];
        ++obj->unkC;
        {
            GASActionBufferRefObj *old = *slot;
            if (--old->unkC == 0)
                old->FUN_009802B0();
        }
        *slot = obj;
        if (--obj->unkC == 0)
            obj->FUN_009802B0();
        while (text[pos + 3])
        {
            if (pos >= length)
            {
                if (log->enabled())
                    FUN_0092FDD0((char *)log, "Error: Action buffer dict length exceeded\n");
                for (; i < count; ++i)
                {
                    obj = ((GASActionBufferReceiver *)((*context)->GetData() + 0x22c))->FUN_009804B0("<invalid>");
                    ++obj->unkC;
                    slot = &data.data[i];
                    ++obj->unkC;
                    {
                        GASActionBufferRefObj *old = *slot;
                        if (--old->unkC == 0)
                            old->FUN_009802B0();
                    }
                    *slot = obj;
                    if (--obj->unkC == 0)
                        obj->FUN_009802B0();
                }
                return;
            }
            ++pos;
        }
        ++pos;
    }
}
