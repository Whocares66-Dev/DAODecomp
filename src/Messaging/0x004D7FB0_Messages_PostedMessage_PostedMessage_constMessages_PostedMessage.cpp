inline void* operator new(unsigned int, void* where) { return where; }
void operator delete(void*, void*);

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
};
}

// FUNCTION: 0x004D7FB0
void CopyPostedMessage(Messages::PostedMessage* volatile dst, const Messages::PostedMessage* src) {
    new (dst) Messages::PostedMessage(*src);
}

