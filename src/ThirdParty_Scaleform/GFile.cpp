// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUnopenedFile.h"
#include "gfx/GFILEFile.h"
#include "GSysFile.h"

GFILEFile *FUN_0041CA90(const char *, int, int);

// Emitted with GSysFile's base GFile/GDelegatedFile and GUnopenedFile vftables.
// FUNCTION: 0x0041B8F0 GFile::GFile
// FUNCTION: 0x0041B910 GDelegatedFile::GetFilePath
// FUNCTION: 0x0041B920 GDelegatedFile::IsValid
// FUNCTION: 0x0041B940 GDelegatedFile::IsWritable
// FUNCTION: 0x0041B950 GDelegatedFile::Tell
// FUNCTION: 0x0041B960 GDelegatedFile::LTell
// FUNCTION: 0x0041B970 GDelegatedFile::GetLength
// FUNCTION: 0x0041B980 GDelegatedFile::GetErrorCode
// FUNCTION: 0x0041B990 GDelegatedFile::Write
// FUNCTION: 0x0041B9A0 GDelegatedFile::Read
// FUNCTION: 0x0041B9B0 GDelegatedFile::SkipBytes
// FUNCTION: 0x0041B9C0 GDelegatedFile::BytesAvailable
// FUNCTION: 0x0041B9D0 GDelegatedFile::Flush
// FUNCTION: 0x0041B9E0 GDelegatedFile::Seek
// FUNCTION: 0x0041B9F0 GDelegatedFile::LSeek
// FUNCTION: 0x0041BA10 GDelegatedFile::ChangeSize
// FUNCTION: 0x0041BA20 GDelegatedFile::CopyFromStream
// FUNCTION: 0x0041BA30 GDelegatedFile::Close
// FUNCTION: 0x0041BA40 GUnopenedFile::LTell
// FUNCTION: 0x0041BA50 GUnopenedFile::GetErrorCode
// FUNCTION: 0x0041BA60 GUnopenedFile::LSeek
// FUNCTION: 0x0041BA70 GUnopenedFile::`scalar deleting destructor'

// ICF-folded with GDelegatedFile::IsValid (0x0041B920).
bool GSysFile::IsValid()
{
    return pFile && pFile->IsValid();
}

// FUNCTION: 0x0041BAA0
GSysFile::GSysFile()
{
    pFile = *new GUnopenedFile;
}

// Defined before Open() so VC8 emits it in pass 3 after 0x0041BCB0 (GDelegatedFile deleting dtor).
// FUNCTION: 0x0041BCE0
GSysFile::GSysFile(const char *path, SInt flags, SInt mode)
{
    Open(path, flags, mode);
}

// FUNCTION: 0x0041BB20
bool GSysFile::Open(const char *path, SInt flags, SInt mode)
{
    pFile = *FUN_0041CA90(path, flags, mode);
    if (pFile && pFile->IsValid())
    {
        if (flags & Open_NoFollow)
            pFile = *new GBufferedFile(pFile);
        return true;
    }
    pFile = *new GUnopenedFile;
    return false;
}

// FUNCTION: 0x0041BC10
SInt GSysFile::GetErrorCode()
{
    GFile *file = pFile;
    if (file)
        return file->GetErrorCode();
    return Error_FileNotFound;
}

// FUNCTION: 0x0041BC30
bool GSysFile::Close()
{
    if (IsValid())
    {
        pFile->Close();
        pFile = *new GUnopenedFile;
        return true;
    }
    return false;
}

// FUNCTION: 0x0041BCB0 GDelegatedFile::`scalar deleting destructor'
// FUNCTION: 0x0096BE00 GDelegatedFile::LGetLength
