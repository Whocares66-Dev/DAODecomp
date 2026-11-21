#pragma once

namespace ECBase {
struct ECString {
    int chars[4];
    bool operator==(unsigned short *text) const;
    bool operator==(void* other);
};
}

class ScriptVariableNames {
public:
    struct Entry {
        int unk0;
        int unk4;
        int unk8;
        ECBase::ECString name;
        bool NameEquals_wcharptr(unsigned short *text) const;
        bool NameEquals_wstring(void* other);
    };
};
