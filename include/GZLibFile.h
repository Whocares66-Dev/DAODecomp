#pragma once
#include <stddef.h>
struct FileState { virtual void vf00(); virtual void vf04(); virtual bool vf08() throw(); };
struct GFileConstantsData { int pad[19]; int value; };
struct StreamState { char pad[0x48]; int unk48; int unk4C; StreamState* FUN_00916BE0(FileState*) throw(); void FUN_00916F80(int); int read(void*, unsigned int); };
struct GZState; class AnimBase;
union Offset { int value; unsigned bits; };
class GRefCountBaseImpl {
public:
 virtual ~GRefCountBaseImpl() throw(); virtual void vf04(); virtual bool vf08() throw();
 GRefCountBaseImpl() throw(); bool SetRefCountMode(unsigned int) throw();
 int unk04, unk08, unk0C;
};
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
class GFileConstants {};
class GFile : public GRefCountBase<GFile>, public GFileConstants {
public:
 virtual void vf04(); virtual bool vf08() throw();
 virtual void vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength();
 virtual int GetErrorCode(); virtual int Write(const unsigned char*, int); virtual int Read(unsigned char*, int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual int Seek(int, int); virtual __int64 LSeek(__int64, int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*, int); virtual bool Close();
 __forceinline GFile() throw() { SetRefCountMode(1); }
};
class GZLibFile : public GFile {
public:
 struct Stream { GFile* file; unsigned unk4; unsigned remaining; };
 virtual ~GZLibFile() throw();
 virtual void vf04(); virtual bool vf08() throw(); virtual void vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength(); virtual int GetErrorCode(); virtual int Write(const unsigned char*, int); virtual int Read(unsigned char*, int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual int Seek(int, int); virtual __int64 LSeek(__int64, int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*, int); virtual bool Close();
 bool vfunction3(); int vfunction5(); int FUN_00916B10(); void FUN_00916B60(int); int FUN_00916B80(); GZLibFile(FileState*) throw(); int FUN_00916DE0(); int vfunction11(void*, unsigned int); int FUN_00917040(Offset, int);
 __forceinline int vfunction15(int x, int y) { return Seek(x,y); }
 __forceinline void vf38(int x, int y) { Seek(x,y); }
 union { StreamState* unk10; GFileConstantsData* GFileConstants; GZState* state; Stream* stream; int* words; AnimBase* animBase; };
};


