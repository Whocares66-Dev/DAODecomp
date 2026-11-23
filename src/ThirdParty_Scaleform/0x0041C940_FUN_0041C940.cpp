#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "GFile.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class GFILEFile : public GFile { public: GFILEFile(const char*, unsigned int, unsigned int) throw(); virtual ~GFILEFile() throw();     virtual void GetFilePath();     virtual int IsValid();     virtual bool vf0C();     virtual int Tell();     virtual __int64 LTell();     virtual int GetLength();     virtual __int64 LGetLength();     virtual int GetErrorCode();     virtual int Write(const void*, int);     virtual int Read(void*, int);     virtual int SkipBytes(int);     virtual int BytesAvailable();     virtual bool Flush();     virtual int Seek(int, int);     virtual __int64 LSeek(__int64, int);     virtual bool ChangeSize(int);     virtual int CopyFromStream(GFile*, int);     virtual bool Close(); char* unk14; int unk18; FILE* unk1C; unsigned int unk20; int unk24; int unk28; };
namespace GMemory { void* __stdcall Alloc(unsigned int); }
int FUN_0041C590();
int FUN_008E2CD9(FILE**, const char*, const char*);
// Opens a file with flags and records its status.
// FUNCTION: 0x0041C940
GFILEFile::GFILEFile(const char* path, unsigned int flags, unsigned int permissions) throw() {
 unsigned int len = strlen(path) + 1;
 unk14 = (char*)GMemory::Alloc(len);
 memcpy(unk14, path, len);
 unk20 = flags;
 const char* mode = "rb";
 if (flags & 4) mode = (flags & 1) ? "w+b" : "wb";
 else if (flags & 8) mode = (flags & 1) ? "a+b" : "ab";
 else if (flags & 2) mode = "r+b";
 int drive;
 volatile UINT oldMode[2];
 if (path && *path && path[1] == ':') { drive = 1; oldMode[1] = SetErrorMode(1); } else drive = 0;
 FUN_008E2CD9(&unk1C, unk14, mode);
 if (unk1C) rewind(unk1C);
 *(bool*)&unk18 = unk1C != 0;
 if (!*(bool*)&unk18) unk24 = FUN_0041C590(); else unk24 = 0;
 unk28 = 0;
 if (drive) SetErrorMode(oldMode[1]);
}
