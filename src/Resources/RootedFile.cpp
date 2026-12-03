#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ImageView.h" // verified class header (tools/adopt.py)

using namespace Gff4;

__forceinline bool IsGff4(const ImageView &view)
{
    return view.data != 0 && view.size > 0x1c && *(const int *)view.data == 0x20464647 &&
           ((const int *)view.data)[1] == 0x302e3456;
}

// From src/Resources/0x004DAAA0_Gff4_File_GetRootRef.cpp
// FUNCTION: 0x004DAAA0
Gff4::BlockRef Gff4::RootedFile::GetRootRef()
{
    TemplateView view;
    GetTemplateViewRef(&view, 0);
    return BlockRef(rootBlock, 0, TypeWord(view.GetLabel()));
}

// From src/Resources/0x004DB5B0_Gff4_File_IsRootBlockValid.cpp
// FUNCTION: 0x004DB5B0
bool Gff4::RootedFile::IsRootBlockValid()
{
    return IsBlockSizeValid(rootBlock);
}

// From src/Resources/RootedFile.cpp
// FUNCTION: 0x004DEAC0
int Gff4::RootedFile::DefineRootTemplate(void *templateByValue)
{
    if (pendingTemplates == 0)
    {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->DefineRootTemplate(templateByValue);
}

// From src/Resources/0x004DEB60_Gff4_RootedFile_CommitRootBlock.cpp
// FUNCTION: 0x004DEB60
bool Gff4::RootedFile::CommitRootBlock()
{
    File *pending = pendingTemplates;
    if (pending != 0)
    {
        if (rootBlock != 0)
        {
            Block *out;
            bool ok = ConvertToType(TakeRoot(&out), this, 0x40000000, pending, &out);
            rootBlock = out;
            pending = pendingTemplates;
            head = pending->head;
            templates = pending->templates;
            File *p = pendingTemplates;
            if (p != 0)
            {
                p->templates.~ECDynArray();
                ::operator delete(p);
            }
            pendingTemplates = 0;
            return ok;
        }
        head = pending->head;
        templates = pending->templates;
        File *p = pendingTemplates;
        if (p != 0)
        {
            p->templates.~ECDynArray();
            ::operator delete(p);
        }
        pendingTemplates = 0;
        rootBlock = NewBlock(this, 0x40000000, 0, 0);
        return true;
    }
    return false;
}

// From src/Resources/0x004DF2D0_Gff4_RootedFile_RootedFile.cpp
// FUNCTION: 0x004DF2D0
Gff4::RootedFile::RootedFile()
{
    pendingTemplates = 0;
    rootBlock = 0;
}

// From src/Resources/0x004DF2F0_Gff4_RootedFile_AddTemplate.cpp
// FUNCTION: 0x004DF2F0
int Gff4::RootedFile::AddTemplate(void *templateByValue)
{
    if (pendingTemplates == 0)
    {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->AddTemplate(templateByValue);
}

// From src/Resources/0x004DF390_Gff4_RootedFile_Reset.cpp
// FUNCTION: 0x004DF390
void Gff4::RootedFile::Reset()
{
    File::Reset();
    File *p = pendingTemplates;
    if (p != 0)
    {
        p->templates.~ECDynArray();
        ::operator delete(p);
    }
    Block *b = rootBlock;
    pendingTemplates = 0;
    if (b != 0)
    {
        b->Clear();
        ::operator delete(b);
    }
    rootBlock = 0;
}

// From src/Resources/0x004DF3E0_Gff4_RootedFile_Load.cpp
// FUNCTION: 0x004DF3E0
bool Gff4::RootedFile::Load(const void *volatile image, unsigned int size)
{
    const void *data = image;
    unsigned int viewStorage[2];
    ImageView &view = *(ImageView *)viewStorage;
    view.data = const_cast<void *>(data);
    view.size = size;
    if (!IsGff4(view))
    {
        return false;
    }
    else
    {
        Reset();
        bool ok = ReadTemplates(data, size);
        Block *out = 0;
        if (ok)
        {
            unsigned int hdr = ((const unsigned int *)view.data)[6];
            TemplateView tv;
            view.GetTemplateView(&tv, 0);
            unsigned int label = (unsigned int)tv.GetLabel();
            ok = ReadBlockFromImage((const char *)data + hdr, size - hdr, 0, TypeWord(label | 0x40000000), &out);
            if (ok)
            {
                rootBlock = out;
            }
        }
        return ok;
    }
    return false;
}

// From src/Resources/0x004DF490_Gff4_RootedFile_RootedFile.cpp
// FUNCTION: 0x004DF490
Gff4::RootedFile::~RootedFile()
{
    Reset();
}

// FUNCTION: 0x004DBF40
bool RootedFile::FUN_004DBF40(ECBase::ECDynArray<unsigned char> &output)
{
    unsigned int headerSize = ComputeHeaderSize();
    unsigned int start;
    unsigned int end = 0;
    AssignBlockOffsets(rootBlock, &start, &end);
    output.resize(end + headerSize, 0xff);
    WriteHeader(output.Begin());
    WriteBlock(rootBlock, 0, output.Begin() + headerSize, end);
    return true;
}
