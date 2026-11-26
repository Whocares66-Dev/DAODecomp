#include "GUI/ScaleformResourceFile.h"

// FUNCTION: 0x00523460
const char* GUI::ScaleformResourceFile::GetFilePath()
{
    s_path = name.ToNarrow();
    return s_path.c_str();
}
