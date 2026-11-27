#include "GUI/ScaleformResourceFile.h"
#include <string.h>

inline Resources::~Resources() { Release(); }

namespace GUI {

// FUNCTION: 0x00522F50
ScaleformResourceFile::~ScaleformResourceFile() {
}

// FUNCTION: 0x00522FC0
bool ScaleformResourceFile::IsValid() {
    return begin != 0;
}

// FUNCTION: 0x00522FD0
SInt ScaleformResourceFile::Tell() {
    return cursor - begin;
}

// FUNCTION: 0x00522FE0
SInt64 ScaleformResourceFile::LGetLength() {
    return GetLength();
}

// FUNCTION: 0x00522FF0
int ScaleformResourceFile::Read(unsigned char* buf, int count)
{
    int avail = BytesAvailable();
    if (count >= avail) {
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
SInt ScaleformResourceFile::BytesAvailable() {
    SInt length = GetLength();
    SInt position = Tell();
    return length - position;
}

// FUNCTION: 0x00523080
SInt ScaleformResourceFile::Seek(SInt offset, SInt origin) {
    SInt base = 0;
    switch (origin) {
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
SInt ScaleformResourceFile::CopyFromStream(GFile*, SInt) {
    return -1;
}

// FUNCTION: 0x00523100
bool ScaleformResourceFile::Close() {
    res.Release();
    begin = 0;
    cursor = 0;
    return true;
}

// FUNCTION: 0x00523140
SInt ScaleformResourceFile::GetLength() {
    if (res.resource != 0) {
        return res.Size();
    }
    return 0;
}

// FUNCTION: 0x00523150
SInt ScaleformResourceFile::GetErrorCode() {
    if (res.resource != 0 && begin != 0) {
        return 0;
    }
    return Error_FileNotFound;
}

// FUNCTION: 0x00523460
const char* ScaleformResourceFile::GetFilePath() {
    s_path = name.ToNarrow();
    return s_path.c_str();
}

}
