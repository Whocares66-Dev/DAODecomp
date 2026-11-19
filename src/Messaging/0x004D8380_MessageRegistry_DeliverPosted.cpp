// Candidate for 0x004D8380 MessageRegistry::DeliverPosted.

extern "C" void __cdecl _invalid_parameter_noinfo(void);

class Message {
public:
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message() {}
};

class Messages {
public:
    static bool Send(void* a, void* b);
};

struct PostedEntry {
    void* handler;
    Message* target;
};

class MessageRegistry {
public:
    char pad0[0x18];
    PostedEntry** blocks;   // +0x18
    unsigned int cap;       // +0x1c
    unsigned int head;      // +0x20
    unsigned int count;     // +0x24

    void DeliverPosted();
};

// FUNCTION: 0x004D8380
void MessageRegistry::DeliverPosted()
{
    while (count != 0) {
        unsigned int h = head;
        if (!(h <= count + h))
            _invalid_parameter_noinfo();
        unsigned int idx = h >> 1;
        unsigned int bit = h & 1;
        if (!(h < count + head))
            _invalid_parameter_noinfo();
        if (!(cap > idx))
            idx -= cap;
        PostedEntry* e = blocks[idx] + bit;
        Message* target = e->target;
        if (target != 0) {
            void* handler = e->handler;
            if (handler != 0)
                Messages::Send(target, handler);
        }
        if (count == 0)
            break;

        PostedEntry* e2 = blocks[head >> 1] + (head & 1);
        Message* t2 = e2->target;
        if (t2 != 0)
            delete t2;

        head = head + 1;
        if (cap * 2 <= head)
            head = 0;
        count = count - 1;
        if (count == 0)
            head = 0;
    }
}
