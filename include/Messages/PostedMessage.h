#pragma once

struct PostedObject {
    virtual void Slot0();
    virtual void* Slot1();
};

namespace Messages {
struct PostedMessage {
    unsigned unk0;
    void* unk4;
    PostedMessage(const PostedMessage& o) {
        unk0 = o.unk0;
        PostedObject* p = (PostedObject*)o.unk4;
        unk4 = p ? p->Slot1() : 0;
    }
    static void CopyPostedMessage(PostedMessage* volatile dst, const PostedMessage* src);
};
}
