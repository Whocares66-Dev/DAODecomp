#include "gfx/GRefCount.h"
#include "GZLibFile.h"

class AnimBase
{
  public:
    int pad0[0x12];
    int currentAnimId;
};

class CCObject
{
  public:
    int pad0[4];
    AnimBase *animBase;
    int GetPlayingAnimation();
};

class Reader
{
  public:
    int read(void *buffer, unsigned int size);
};

struct GFileImpl
{
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int Tell();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int Seek(int pos, int whence);
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int Close();
};

struct GRefHolderVt
{
    int a;
    void(__fastcall *rel)(void *self, int zero);
};

struct GRefHolder
{
    int a;
    int b;
    GRefHolderVt *vt;
};

struct GZState
{
    GFileImpl *file;
    char strm[4];
    unsigned avail;
};

void __stdcall Free(void *ptr);

extern "C" int __cdecl inflateEnd(void *strm);

typedef void(__fastcall *ReleaseFn)(GFile *, int);

extern "C" int __cdecl inflateEnd(void *);

// From src/ThirdParty_Scaleform/0x00916AE0_FUN_00916AE0.cpp
// FUNCTION: 0x00916AE0
bool GZLibFile::vfunction3()
{
    return GFileConstants != 0;
}

// From src/ThirdParty_Scaleform/0x00916AF0_FUN_00916AF0.cpp
// FUNCTION: 0x00916AF0
int GZLibFile::vfunction5()
{
    if (GFileConstants == 0)
        return -1;
    return GFileConstants->value;
}

// From src/ThirdParty_Scaleform/0x00916B10_FUN_00916B10.cpp
// FUNCTION: 0x00916B10
int GZLibFile::FUN_00916B10()
{
    if (!unk10)
        return 0;
    if (unk10->unk48)
        return 0;
    int pos = unk10->unk4C;
    int result = vfunction15(0, 2);
    vfunction15(pos, 0);
    return result;
}

// From src/ThirdParty_Scaleform/0x00916B50_FUN_00916B50.cpp
// FUNCTION: 0x00916B50
int GZLibFile::GetErrorCode()
{
    if (animBase != 0)
    {
        return animBase->currentAnimId;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00916B60_FUN_00916B60.cpp
// FUNCTION: 0x00916B60
void GZLibFile::FUN_00916B60(int value)
{
    vf38(value, 1);
}

// From src/ThirdParty_Scaleform/0x00916B80_FUN_00916B80.cpp
// FUNCTION: 0x00916B80
int GZLibFile::FUN_00916B80()
{
    if (!unk10)
        return 0;
    if (words[0x48 / 4])
        return 0;
    int pos = words[0x4c / 4];
    int end = vfunction15(0, 2);
    vfunction15(pos, 0);
    return end - pos;
}

// From src/ThirdParty_Scaleform/0x00916D70_FUN_00916D70.cpp
// FUNCTION: 0x00916D70
GZLibFile::GZLibFile(FileState *f) throw() : unk10(0)
{
    if (f && f->vf08())
    {
        void *p = GMemory::Alloc(0x1458);
        unk10 = p ? ((StreamState *)p)->FUN_00916BE0(f) : 0;
    }
}

// From src/ThirdParty_Scaleform/0x00916DE0_FUN_00916DE0.cpp
// FUNCTION: 0x00916DE0
int GZLibFile::FUN_00916DE0()
{
    if (unk10)
    {
        void *object = *(void **)unk10;
        return (*(int(__thiscall ***)(void *))object)[1](object);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00917020_FUN_00917020.cpp
// FUNCTION: 0x00917020
int GZLibFile::vfunction11(void *buffer, unsigned int size)
{
    if (unk10 == 0)
        return -1;
    return unk10->read(buffer, size);
}

// From src/ThirdParty_Scaleform/0x00917040_FUN_00917040.cpp
// FUNCTION: 0x00917040
int GZLibFile::FUN_00917040(Offset offsetArg, int origin)
{
    int &offset = offsetArg.value;
    if (!unk10)
        return -1;
    if (unk10->unk48)
        return unk10->unk4C;
    switch (origin)
    {
    case 2:
        unk10->FUN_00916F80(0x7fffffff);
        if (!offset)
            break;
        offset += unk10->unk4C;
        unk10->FUN_00916F80(offset);
        break;
    case 1:
        offset += unk10->unk4C;
    case 0:
        unk10->FUN_00916F80(offset);
        break;
    }
    return unk10->unk4C;
}

// From src/ThirdParty_Scaleform/0x009170D0_FUN_009170D0.cpp
// FUNCTION: 0x009170D0
bool GZLibFile::Close()
{
    GZState *s = state;
    if (!s)
        return false;
    if (s->avail > 0)
    {
        int pos = s->file->Tell();
        s->file->Seek(pos - s->avail, 0);
    }
    int r = inflateEnd(state->strm);
    state->file->Close();
    s = state;
    if (s)
    {
        if (s->file)
            ((GRefHolder *)s->file)->vt->rel(s->file, 0);
        Free(s);
    }
    state = 0;
    return r == 0;
}

// From src/ThirdParty_Scaleform/0x00917150_FUN_00917150.cpp
// FUNCTION: 0x00917150
GZLibFile::~GZLibFile() throw()
{
    Stream *s = stream;
    if (s)
    {
        if (s->remaining > 0)
        {
            int pos = s->file->Tell();
            s->file->Seek(pos - s->remaining, 0);
        }
        inflateEnd(&stream->unk4);
        s = stream;
        if (s)
        {
            if (s->file)
            {
                ReleaseFn *table = *(ReleaseFn **)((char *)s->file + 8);
                table[1](s->file, 0);
            }
            GMemory::Free(s);
        }
    }
}
