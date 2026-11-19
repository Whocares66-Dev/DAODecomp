// best attempt, score 4 (0 = match), Claude Haiku: NAME: 0x007fbe20 library name Messages::Message::`scalar deleting destructor' cannot be right as a CharGen name: 0 bytes differ, score 4 from one reference problem at CharGen vftable +0x14 (our implicit CharGen scalar deleting dtor vs the folded Message dtor at 0x007fbe20). Message's slot 4 is its virtual dtor; the original's CharGen table has no own dtor (likely ICF-folded). Ctor body: call Message ctor, fldz/fstp [esi+4], vftable store.
// Candidate for 0x007344A0 CharGenUpdateBeardMessage::CharGenUpdateBeardMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Messages {
class GameMessage {
public:
};

class Message : public GameMessage {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

class CharGenUpdateBeardMessage : public Messages::Message {
public:
    CharGenUpdateBeardMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);

    float unk4;
};

// FUNCTION: 0x007344A0
CharGenUpdateBeardMessage::CharGenUpdateBeardMessage()
{
    unk4 = 0;
}
