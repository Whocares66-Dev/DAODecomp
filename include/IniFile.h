#pragma once
#include "ECBase/ECString.h"
#include "ListWithDefault.h"

class IniFile
{
  public:
    IniFile();    // 0x0048A970, plain ret
    ~IniFile();   // 0x0048A9D0, plain ret: Clear(), then the members
    void Clear(); // 0x004E2900, plain ret
    bool ReadIniString(ECBase::ECString &out, const ECBase::ECString &file, const ECBase::ECString &section,
                       const ECBase::ECString &key); // 0x004E1BF0
    bool WriteIniString(const ECBase::ECString &value, const ECBase::ECString &file, const ECBase::ECString &section,
                        const ECBase::ECString &key); // 0x004E1CD0

    ECBase::ECString path;    // +0x00: base name (Clear assigns L"" to it)
    ListWithDefault sections; // +0x1C: ListWithDefault; Clear pops its list until
                              // the size at +0x24 is 0
};

// Inline: the out-of-line copy (0x0048A9D0) lies with the first object in link order that needs one (OnlineFeatures
// in this build, CClientOptions in the EA build).
inline IniFile::~IniFile()
{
    Clear();
}

// Free functions defined in IniFile.cpp, declared here once for all users.
int FUN_004E13D0();
