#pragma once
#include "Messages/ClassInfo.h"
#include "ECBase/ECString.h"

namespace Messages
{

class DataStream;

// The engine's message base class, from the exe: 4 bytes (the vfptr), vftable
// 0x00AF0DDC (typeinfo 0x00BF0C0C). Slot 0 GetType returns the class's
// ClassInfo after linking it to its parent once; slot 2 InitType does the
// linking only (no return value: GUI::DialogBoxClosedMessage::InitType
// 0x004B24D0 ends without setting eax). The base's slots 2, 3 and 5 are the
// linker-folded no-ops 0x005BDCF0 (ret) and 0x00455850 (ret 4).
class Message
{
  public:
    Message();                       // 0x004D2070: ++s_instanceCount
    Message(const Message &other);   // 0x004D2080
    virtual Messages::ClassInfo *GetType() const;         // slot 0, 0x004D20B0: &s_classInfo
    virtual Messages::Message *Clone() = 0;       // slot 1 (_purecall in the base table)
    virtual void InitType();         // slot 2
    virtual void vf0C();             // slot 3
    virtual ~Message();              // slot 4, 0x004D20A0: --s_instanceCount
    virtual void Read(DataStream *stream); // slot 5: reads the payload from a message stream
    static ClassInfo s_classInfo;    // 0x00BF0C2C
    // the root of the class-info tree: linked to nothing, so no guard (RegisterHandler<GUISystem, Message>
    // 0x00523CF0 passes &s_classInfo as is)
    static ClassInfo *StaticClassInfo()
    {
        return &s_classInfo;
    }
    static int s_instanceCount;      // 0x00C2BF4C
};

} // namespace Messages
