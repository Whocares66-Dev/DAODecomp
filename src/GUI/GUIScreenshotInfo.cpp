#include "GUI/GUIScreenshotInfo.h"

namespace
{
__forceinline void InitEmpty(GUI::GUIScreenshotInfo *screenshot, const ECBase::ECString &filename,
                             const ECBase::ECString &title, const ECBase::ECString &description,
                             const ECBase::ECString &date, const ECBase::ECString &hero,
                             const ECBase::ECString &heroClassID, const ECBase::ECString &status,
                             const ECBase::ECString &type)
{
    screenshot->Init(&filename, &title, &description, &date, &hero, &heroClassID, &status, &type, false, false, true,
                     false);
}
} // namespace

// FUNCTION: 0x00623BC0
GUI::GUIScreenshotInfo::GUIScreenshotInfo()
    : a58(ECBase::ECString()), a80(ECBase::ECString()), aa8(ECBase::ECString()), ad0(ECBase::ECString()),
      af8(ECBase::ECString()), a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()), a198(0.0f),
      a1a8(false), attr1b8(false), a1c8(false), a1d8(false)
{
    InitEmpty(this, L"", L"", L"", L"", L"", L"", L"", L"");
}

// FUNCTION: 0x00623FE0
GUI::GUIScreenshotInfo::~GUIScreenshotInfo()
{
}
