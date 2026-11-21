#pragma once

#include <windows.h>

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace SmartData {
class Attribute {
public:
    char* Get();
    int unk0;
};
}

namespace GUI {
class GUIPaperdoll {
public:
    class Command {
    public:
        virtual ~Command();
        virtual void Execute() = 0;
        virtual void Finish();
        int unk4;
        int sequence;
        GUIPaperdoll* paperdoll;
    };

    class CommandApplyMorph : public Command {
    public:
        virtual void Execute();
    };

    void SetModelParts3And4Flag(bool flag);
    void RefreshPaperCreature(void* appearance);
    void UpdateCharGenScreenshot();

    static General::SafePointer s_pendingHeadMorph;

    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char pad1[0x120 - 0x60];
    int unk120;
    char pad2[0x130 - 0x124];
    int unk130;
    char pad3[0x140 - 0x134];
    int field140;
    SmartData::Attribute attr144;
    char pad4[0x2f4 - 0x148];
    int field2F4;
};


}

