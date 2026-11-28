#include "Messages/PostedMessage.h"
namespace Messages
{

struct MessageResource
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(int flags);
};

struct ScopedPostedMessage
{
    unsigned storage[sizeof(PostedMessage) / sizeof(unsigned)];
    ScopedPostedMessage(void *r, void *m)
    {
        PostedMessage &value = *(PostedMessage *)storage;
        value.unk0 = (unsigned)r;
        value.unk4 = m;
    }
    ~ScopedPostedMessage()
    {
        MessageResource *message = (MessageResource *)((PostedMessage *)storage)->unk4;
        if (message)
            message->Slot4(1);
    }
    const PostedMessage &value() const
    {
        return *(const PostedMessage *)storage;
    }
};

} // namespace Messages

namespace std
{
template <class T> struct deque
{
    void push_back(const T &v);
};
} // namespace std

namespace Messages
{
class MessageRegistry
{
  public:
    static std::deque<PostedMessage> *Get();
};

void Post(void *message, void *receiver);
} // namespace Messages

// FUNCTION: 0x004D20E0
void Messages::Post(void *message, void *receiver)
{
    ScopedPostedMessage m(receiver, message);
    MessageRegistry::Get()->push_back(m.value());
}
