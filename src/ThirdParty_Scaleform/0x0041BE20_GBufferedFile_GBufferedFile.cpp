// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFile.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"

// FUNCTION: 0x0041BE20
GBufferedFile::GBufferedFile(GFile* pfile) throw() : GDelegatedFile(pfile)
{
    pBuffer = (UByte*)GMemory::AllocAligned(0x1ff8, 0x20, 0);
    BufferMode = NoBuffer;
    FilePos = pfile->LTell();
}

// The delegating slots and the scalar deleting destructors are emitted with the vftables stored by the constructor above.
// FUNCTION: 0x0041B910 GDelegatedFile::GetFilePath
// FUNCTION: 0x0041B940 GDelegatedFile::IsWritable
// FUNCTION: 0x0041B950 GDelegatedFile::Tell
// FUNCTION: 0x0041B960 GDelegatedFile::LTell
// FUNCTION: 0x0041B970 GDelegatedFile::GetLength
// FUNCTION: 0x0096BE00 GDelegatedFile::LGetLength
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
// FUNCTION: 0x0041BCB0 GDelegatedFile::`scalar deleting destructor'
