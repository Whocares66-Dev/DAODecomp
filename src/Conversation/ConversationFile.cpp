#include "ConversationFile.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "Conversation.h"

// From src/Conversation/0x007EEF90_ConversationFile_EndPlotGuid.cpp
// FUNCTION: 0x007EEF90
const wchar_t* ConversationFile::EndPlotGuid()
{
    Gff4::StructReader root;
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    Gff4::TemplateView tv;
    Gff4::Field* fd = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&tv))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0) {
        const wchar_t* def = L"";
        void* fd2 = reinterpret_cast<Gff4::TemplateView*>(sub.GetTemplateView(&tv))->FindFieldById(0x300c);
        return static_cast<const wchar_t*>(sub.ReadStringPtr(fd2, &def));
    }
    return L"";
}

// From src/Conversation/0x007EF010_ConversationFile_EndScript.cpp
// FUNCTION: 0x007EF010
const wchar_t* ConversationFile::EndScript()
{
    int local10[4];
    Gff4::StructReader local20;
    unsigned int local34;

    ((Gff4::ImageView*)this)->GetRootStructReader(&local20);
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0) {
        local34 = 0;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(local10))->FindFieldById(0x300f);
        return (const wchar_t*)local30.ReadStringPtr(field2, &local34);
    }
    return L"";
}

// From src/Conversation/0x007EF190_ConversationFile_EndPlotFlag.cpp
// FUNCTION: 0x007EF190
int ConversationFile::EndPlotFlag()
{
    Gff4::StructReader root;
    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    unsigned int tv[4];
    Gff4::Field* fd = root.GetTemplateView(tv)->FindFieldById(0x2ee3);
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0) {
        unsigned int val = 0;
        unsigned int* fd2 = (unsigned int*)sub.GetTemplateView(tv)->FindFieldById(0x300d);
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

    ((Gff4::ImageView*)this)->GetRootStructReader(&local20);
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0) {
        local31 = 1;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(local10))->FindFieldById(0x300e);
        unsigned char value = local30.ReadByte(field2, &local31);
        return reinterpret_cast<const bool&>(value);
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

    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    Gff4::Field* field = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(tvBuf))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(field);
    if (sub.dataPtr != 0) {
        value = 0;
        unsigned int* field2 = reinterpret_cast<unsigned int*>(reinterpret_cast<Gff4::TemplateView*>(sub.GetTemplateView(tvBuf))->FindFieldById(0x3010));
        return sub.ReadDword(field2, &value);
    }
    return 0;
}
