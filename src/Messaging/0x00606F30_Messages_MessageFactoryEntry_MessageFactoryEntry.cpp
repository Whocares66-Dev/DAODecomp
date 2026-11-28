// Candidate for 0x00606F30 Messages::MessageFactoryEntry::~MessageFactoryEntry.
// Check: python tools/daocheck.py <this file>

namespace std
{
struct wstring
{
    int pad0[5];
    ~wstring();
};
} // namespace std

namespace Messages
{
class Payload
{
  public:
    virtual ~Payload();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void Release(int flags);
};

class MessageFactoryEntry
{
  public:
    int pad0;
    std::wstring name;
    int pad1[2];
    Payload *payload;
    ~MessageFactoryEntry();
};
} // namespace Messages

// FUNCTION: 0x00606F30
Messages::MessageFactoryEntry::~MessageFactoryEntry()
{
    Payload *p = payload;
    if (p != 0)
    {
        p->Release(1);
    }
}
