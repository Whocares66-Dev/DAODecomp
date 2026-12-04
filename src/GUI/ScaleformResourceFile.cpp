// The original translation unit of the object 0x00522F50..0x005234E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define GFILE_OUT_OF_LINE
#include "GUI/ScaleformResourceFile.h"
#include <string.h>

namespace GUI
{
ECBase::ECString __stdcall ReplaceExtension(const ECBase::ECString &path, const ECBase::ECString &ext);

typedef ECBase::ECString *(__thiscall *ReplaceExtensionProc)(const ScaleformResourceFile *, void *,
                                                             const ECBase::ECString &, const ECBase::ECString &);

// Owns the string constructed in the caller-supplied return buffer.
class ExtensionResult
{
  public:
    __forceinline ExtensionResult(ECBase::ECString *&result, const ScaleformResourceFile *file,
                                  const ECBase::ECString &path, const ECBase::ECString &ext)
    {
        result = reinterpret_cast<ReplaceExtensionProc>(&ReplaceExtension)(file, storage, path, ext);
    }
    __forceinline ~ExtensionResult()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
    }

  private:
    ExtensionResult(const ExtensionResult &);
    ExtensionResult &operator=(const ExtensionResult &);

    union {
        unsigned alignment;
        unsigned char storage[sizeof(ECBase::ECString)];
    };
};

} // namespace GUI

extern const unsigned int DAT_00AF046C;

inline Resources::~Resources()
{
    Release();
}

#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "PopupData.h"
#include "Graphics/IRenderableNode.h"
#include "CCArea.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GMemory.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "VfxManager.h"
#include "CCVisualEffect.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "CRules.h"

// From src/GUI/0x005108E0_GUI_InstallScaleformAllocators.cpp
// Candidate for 0x005108E0 GUI::InstallScaleformAllocators. Check: python
// tools/daocheck.py <this file>

namespace GUI
{
class ScaleformMemoryAllocator;

extern ScaleformMemoryAllocator g_scaleformAllocator;

class ScaleformDebugMemoryAllocator;

extern ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;

// FUNCTION: 0x00522F50
ScaleformResourceFile::~ScaleformResourceFile()
{
}

// FUNCTION: 0x00522FC0
bool ScaleformResourceFile::IsValid()
{
    return begin != 0;
}

// FUNCTION: 0x00522FD0
SInt ScaleformResourceFile::Tell()
{
    return cursor - begin;
}

// FUNCTION: 0x00522FE0
SInt64 ScaleformResourceFile::LGetLength()
{
    return GetLength();
}

// FUNCTION: 0x00522FF0
int ScaleformResourceFile::Read(unsigned char *buf, int count)
{
    int avail = BytesAvailable();
    if (count >= avail)
    {
        count = BytesAvailable();
    }
    memcpy(buf, cursor, count);
    cursor += count;
    return count;
}

// FUNCTION: 0x00523030
int ScaleformResourceFile::SkipBytes(int count)
{
    int avail = BytesAvailable();
    int n = (count < avail) ? count : BytesAvailable();
    cursor += n;
    return n;
}

// FUNCTION: 0x00523060
SInt ScaleformResourceFile::BytesAvailable()
{
    SInt length = GetLength();
    SInt position = Tell();
    return length - position;
}

// FUNCTION: 0x00523080
SInt ScaleformResourceFile::Seek(SInt offset, SInt origin)
{
    SInt base = 0;
    switch (origin)
    {
    case Seek_Set:
        base = 0;
        break;
    case Seek_Cur:
        base = Tell();
        break;
    case Seek_End:
        base = GetLength();
        break;
    }
    SInt position = base + offset;
    SInt length = GetLength();
    SInt result = (position < length) ? position : GetLength();
    cursor = begin + result;
    return Tell();
}

// FUNCTION: 0x005230F0
SInt ScaleformResourceFile::CopyFromStream(GFile *, SInt)
{
    return -1;
}

// FUNCTION: 0x00523100
bool ScaleformResourceFile::Close()
{
    res.Release();
    begin = 0;
    cursor = 0;
    return true;
}

// FUNCTION: 0x00523140
SInt ScaleformResourceFile::GetLength()
{
    if (res.resource != 0)
    {
        return res.Size();
    }
    return 0;
}

// FUNCTION: 0x00523150
SInt ScaleformResourceFile::GetErrorCode()
{
    if (res.resource != 0 && begin != 0)
    {
        return 0;
    }
    return Error_FileNotFound;
}

// FUNCTION: 0x00523170
ECBase::ECString __stdcall ReplaceExtension(const ECBase::ECString &path, const ECBase::ECString &ext)
{
    ECBase::ECString result(path);
    result = result.Left(result.length() - 4);
    result.append(ext);
    return result;
}

// FUNCTION: 0x00523220
ScaleformResourceFile::ScaleformResourceFile(const char *path) : name(path), begin(0), cursor(0)
{
    ECBase::ECString fileName(path);
    res = Resources::Find(fileName, DAT_00AF046C);
    (void)(res.resource && fileName.Right(4) == L".swf");
    if (!res.resource)
    {
        if (fileName.Right(4) == L".swf")
        {
            ECBase::ECString *result;
            res = Resources::Find(*(ExtensionResult(result, this, fileName, L".gfx"), result), DAT_00AF046C);
        }
    }
    if (res.resource)
    {
        const unsigned char *data = static_cast<const unsigned char *>(res.Data());
        begin = data;
        cursor = data;
    }
}

// FUNCTION: 0x00523460
const char *ScaleformResourceFile::GetFilePath()
{
    s_path = name.ToNarrow();
    return s_path.c_str();
}

} // namespace GUI

SInt GUI::ScaleformResourceFile::Write(const UByte *, SInt)
{
    return 0;
}

ECBase::PoolCharString GUI::ScaleformResourceFile::s_path;

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GUI::ScaleformResourceFile::Flush()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GUI::ScaleformResourceFile::IsWritable()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool GUI::ScaleformResourceFile::ChangeSize(int)
{
    return 0;
}

// the exe folds this body with GZLibFile::LTell (0x00916B00)
SInt64 GUI::ScaleformResourceFile::LTell()
{
    return Tell();
}

// the exe folds this body with GZLibFile::LSeek (0x00916BC0)
SInt64 GUI::ScaleformResourceFile::LSeek(SInt64 offset, SInt origin)
{
    return Seek(SInt(offset), origin);
}
