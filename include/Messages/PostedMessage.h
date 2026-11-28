#pragma once

// The posted message, seen through its vftable: slot 1 clones it, slot 4 is its
// scalar deleting destructor.
struct PostedObject
{
    virtual void Slot0();
    virtual void *Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ~PostedObject();
};

namespace Messages
{
struct PostedMessage
{
    unsigned unk0;
    void *unk4;
    PostedMessage(const PostedMessage &o)
    {
        unk0 = o.unk0;
        PostedObject *p = (PostedObject *)o.unk4;
        unk4 = p ? p->Slot1() : 0;
    }
    // Inline in the exe: the entry deletes its message through vftable slot 4
    // with flag 1 when it dies (Messages::Post 0x004D20E0,
    // GuiFSCommand::PostMessage 0x0051B680 at +0x6A).
    ~PostedMessage()
    {
        PostedObject *p = (PostedObject *)unk4;
        if (p)
            delete p;
    }
    static void CopyPostedMessage(PostedMessage *volatile dst, const PostedMessage *src);
};
} // namespace Messages
