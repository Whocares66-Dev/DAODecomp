#pragma once
#include "GFile.h"
#include "ECBase/ECString.h"

namespace GUI {
class ScaleformResourceFile : public GFile {
public:
    ECBase::ECString name;
    static ECBase::PoolCharString s_path;
    virtual const char* GetFilePath();  // 0x00523460
};
}
