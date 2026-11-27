#include "GUI/ScaleformResourceFile.h"

// FUNCTION: 0x00522FE0
__int64 GUI::ScaleformResourceFile::LGetLength() {
    return GetLength();
}

// FUNCTION: 0x00523060
int GUI::ScaleformResourceFile::BytesAvailable() {
    int len = GetLength();
    int pos = Tell();
    return len - pos;
}

// FUNCTION: 0x00523460
const char* GUI::ScaleformResourceFile::GetFilePath()
{
    s_path = name.ToNarrow();
    return s_path.c_str();
}
