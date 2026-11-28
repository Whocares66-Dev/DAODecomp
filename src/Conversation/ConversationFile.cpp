#include "ConversationFile.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Conversation.h"

// The executable's Conversation::GetLine symbol takes the conversation image
// view as its receiver.
static __forceinline Gff4::StructReader *ReadConversationLine(ConversationFile *file, void *out, unsigned int line)
{
    return static_cast<Gff4::StructReader *>(reinterpret_cast<Conversation *>(file)->GetLine(out, line));
}

// From src/Conversation/0x007EEF90_ConversationFile_EndPlotGuid.cpp
// FUNCTION: 0x007EEF90
const wchar_t *ConversationFile::EndPlotGuid()
{
    Gff4::StructReader root;
    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    Gff4::TemplateView tv;
    Gff4::Field *fd = static_cast<Gff4::Field *>(
        reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(&tv))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0)
    {
        const wchar_t *def = L"";
        void *fd2 = reinterpret_cast<Gff4::TemplateView *>(sub.GetTemplateView(&tv))->FindFieldById(0x300c);
        return static_cast<const wchar_t *>(sub.ReadStringPtr(fd2, &def));
    }
    return L"";
}

// From src/Conversation/0x007EF010_ConversationFile_EndScript.cpp
// FUNCTION: 0x007EF010
const wchar_t *ConversationFile::EndScript()
{
    int local10[4];
    Gff4::StructReader local20;
    unsigned int local34;

    ((Gff4::ImageView *)this)->GetRootStructReader(&local20);
    Gff4::Field *field = (Gff4::Field *)((Gff4::TemplateView *)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0)
    {
        local34 = 0;
        void *field2 = ((Gff4::TemplateView *)local30.GetTemplateView(local10))->FindFieldById(0x300f);
        return (const wchar_t *)local30.ReadStringPtr(field2, &local34);
    }
    return L"";
}

// From src/Conversation/0x007EF190_ConversationFile_EndPlotFlag.cpp
// FUNCTION: 0x007EF190
int ConversationFile::EndPlotFlag()
{
    Gff4::StructReader root;
    ((Gff4::ImageView *)this)->GetRootStructReader(&root);
    unsigned int tv[4];
    Gff4::Field *fd = root.GetTemplateView(tv)->FindFieldById(0x2ee3);
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0)
    {
        unsigned int val = 0;
        unsigned int *fd2 = (unsigned int *)sub.GetTemplateView(tv)->FindFieldById(0x300d);
        return sub.ReadDword(fd2, &val);
    }
    return 0;
}

// From src/Conversation/0x007EF210_ConversationFile_EndPlotTest.cpp
// FUNCTION: 0x007EF210
bool ConversationFile::EndPlotTest()
{
    int local10[4];
    unsigned char local31;
    Gff4::StructReader local20;

    ((Gff4::ImageView *)this)->GetRootStructReader(&local20);
    Gff4::Field *field = (Gff4::Field *)((Gff4::TemplateView *)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0)
    {
        local31 = 1;
        void *field2 = ((Gff4::TemplateView *)local30.GetTemplateView(local10))->FindFieldById(0x300e);
        unsigned char value = local30.ReadByte(field2, &local31);
        return reinterpret_cast<const bool &>(value);
    }
    return true;
}

// From src/Conversation/0x007EF290_ConversationFile_EndScriptParameter.cpp
// FUNCTION: 0x007EF290
int ConversationFile::EndScriptParameter()
{
    Gff4::StructReader root;
    int tvBuf[4];
    unsigned int value;

    ((Gff4::ImageView *)this)->GetRootStructReader(&root);
    Gff4::Field *field = static_cast<Gff4::Field *>(
        reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(tvBuf))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(field);
    if (sub.dataPtr != 0)
    {
        value = 0;
        unsigned int *field2 = reinterpret_cast<unsigned int *>(
            reinterpret_cast<Gff4::TemplateView *>(sub.GetTemplateView(tvBuf))->FindFieldById(0x3010));
        return sub.ReadDword(field2, &value);
    }
    return 0;
}

// FUNCTION: 0x007EF5B0
unsigned int ConversationFile::LineChildCount(unsigned int line)
{
    struct
    {
        const char *data;
        unsigned int offset;
    } list;
    int local10[4];
    int local20[4];

    Gff4::StructReader *reader = ReadConversationLine(this, local20, line);
    void *fd = ((Gff4::TemplateView *)reader->GetTemplateView(local10))->FindFieldById(0x3070);
    reader->MakeListReader(&list, fd);
    unsigned int offset = list.offset;
    unsigned int data = reinterpret_cast<unsigned int>(list.data);
    if (data != 0 && offset != 0xffffffff)
        return *reinterpret_cast<const unsigned int *>(data + offset);
    return 0;
}

// FUNCTION: 0x007EF610
const unsigned int *ConversationFile::LineChildren(unsigned int line)
{
    int lineOut[4];
    Gff4::StructReader *reader = ReadConversationLine(this, lineOut, line);
    int tvOut[4];
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(tvOut))->FindFieldById(0x3070);
    // MakeListReader writes the data address and byte offset into two words.
    unsigned int list[2];
    reader->MakeListReader(list, field);
    return reinterpret_cast<const unsigned int *>(list[1] + 4 + list[0]);
}

// FUNCTION: 0x007EF6B0
const wchar_t *ConversationFile::LineCondPlotGuid(unsigned int line)
{
    struct Bufs
    {
        unsigned int lineOut[4];
        unsigned int tv[4];
    };
    Bufs b;
    Gff4::StructReader *sr = ReadConversationLine(this, b.lineOut, line);
    void *fd = ((Gff4::TemplateView *)sr->GetTemplateView(b.tv))->FindFieldById(0x2fb0);
    Gff4::StructReader sub = sr->GetStructField((Gff4::Field *)fd);
    if (sub.dataPtr != 0)
    {
        wchar_t *def = (wchar_t *)L"";
        void *fd2 = ((Gff4::TemplateView *)sub.GetTemplateView(b.tv))->FindFieldById(0x300c);
        return (const wchar_t *)sub.ReadStringPtr(fd2, &def);
    }
    return L"";
}

// FUNCTION: 0x007EF740
int ConversationFile::LineCondPlotFlag(unsigned int line)
{
    Gff4::StructReader lineRd;
    Gff4::StructReader *r = ReadConversationLine(this, &lineRd, line);
    void *fd;
    {
        unsigned int tv1[4];
        fd = ((Gff4::TemplateView *)r->GetTemplateView(tv1))->FindFieldById(0x2fb0);
    }
    Gff4::StructReader cond = r->GetStructField((Gff4::Field *)fd);
    if (cond.dataPtr != 0)
    {
        line = 0;
        unsigned int tv2[4];
        void *fd2 = ((Gff4::TemplateView *)cond.GetTemplateView(tv2))->FindFieldById(0x300d);
        return cond.ReadDword((unsigned int *)fd2, &line);
    }
    return 0;
}

// FUNCTION: 0x007EF7D0
unsigned char ConversationFile::LineCondPlotTest(unsigned int line)
{
    struct
    {
        Gff4::StructReader local20;
        int local10[4];
    } f;
    Gff4::StructReader *sr = ReadConversationLine(this, &f.local20, line);
    Gff4::Field *fd = (Gff4::Field *)((Gff4::TemplateView *)sr->GetTemplateView(f.local10))->FindFieldById(0x2fb0);
    Gff4::StructReader local30 = sr->GetStructField(fd);
    if (local30.dataPtr != 0)
    {
        *(unsigned char *)&line = 1;
        void *fd2 = ((Gff4::TemplateView *)local30.GetTemplateView(f.local10))->FindFieldById(0x300e);
        return local30.ReadByte(fd2, (unsigned char *)&line);
    }
    return true;
}
