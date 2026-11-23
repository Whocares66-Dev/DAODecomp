#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "GFile.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
__forceinline GFile::GFile() { SetRefCountModeNoThrow(this, 1); }
class GFILEFile : public GFile { public: GFILEFile(const char*, unsigned int, unsigned int) throw(); virtual ~GFILEFile() throw(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); char* unk14; int unk18; FILE* unk1C; unsigned int unk20; int unk24; int unk28; };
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
