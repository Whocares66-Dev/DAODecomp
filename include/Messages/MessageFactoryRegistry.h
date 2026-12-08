#pragma once
// The message factories: a message's class name (its CRC) -> its Create
// function, and the binding-text registry. RegisterText / RegisterBindingText
// are templates instantiated once per message class (0x00474FD0 is the entry's
// destructor, 0x00488AC0 the hash_map's operator[], 0x006114F0 another copy of it). The
// original assigned a whole entry built as a temporary (entries[key] =
// MessageFactoryEntry(T::Create, name)): a named local would carry a /GS cookie
// the exe has not, and member-by-member copies are not its code.
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include <hash_map>
#include <map>

namespace Messages
{
typedef Message *(*MessageCreator)();
class MessageFactoryEntry
{
  public:
    MessageCreator create;
    ECBase::ECString name;
    Message *prototype;
    MessageFactoryEntry() : create(0), prototype(0)
    {
    }
    MessageFactoryEntry(MessageCreator c, const ECBase::ECString &n) : create(c), name(n), prototype(0)
    {
    }
    ~MessageFactoryEntry(); // 0x00474FD0
};

// Allow VC8 to inline the destructor into list::_Tidy/clear while keeping
// out-of-line emission available for RegisterText/operator[] and the owning TUs.
inline MessageFactoryEntry::~MessageFactoryEntry()
{
    if (prototype != 0)
    {
        delete prototype;
    }
}

// Separate entry type for BindingTextRegistry (0x00606F30 destructor, 0x006114F0 operator[],
// 0x00610180 insert) with identical layout to MessageFactoryEntry.
class BindingTextEntry
{
  public:
    MessageCreator create;
    ECBase::ECString name;
    Message *prototype;
    BindingTextEntry() : create(0), prototype(0)
    {
    }
    BindingTextEntry(MessageCreator c, const ECBase::ECString &n) : create(c), name(n), prototype(0)
    {
    }
    ~BindingTextEntry(); // 0x00606F30
};

inline BindingTextEntry::~BindingTextEntry()
{
    if (prototype != 0)
    {
        delete prototype;
    }
}

// The message headers do not agree yet on Create's return type (void* in most,
// Message* or the class itself in others); the cast takes any of them and
// generates no code.
template <class T> inline MessageCreator CreatorOf()
{
    return reinterpret_cast<MessageCreator>(&T::Create);
}
} // namespace Messages

typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> MessageFactoryEntries;
typedef stdext::hash_map<unsigned int, Messages::BindingTextEntry> BindingTextEntries;

class MessageFactoryRegistry
{
  public:
    static MessageFactoryRegistry *Get(); // 0x00489BC0
    MessageFactoryEntries entries;
    // The library files this under Messages::MessageFactory::CreateByHash
    // 0x004D22B0; its three callers (0x004D2414, 0x00524DD2, 0x007958C4) all call
    // it on the object MessageFactoryRegistry::Get 0x00489BC0 returns, and it
    // looks the hash up in the hash_map at +0 and calls the entry's create
    // function (node +0xC: MessageFactoryEntry::create), so it is this class's
    // member.
    Messages::Message *CreateByHash(unsigned int hash); // 0x004D22B0, ret 4: null when the hash is unknown
    template <class T> void RegisterText(const ECBase::ECString &name);
};

namespace Messages
{
// The binding-text registry is a second factory registry: GetBindingTextRegistry 0x00613A30 builds it with the
// hash_map's constructor (0x00610070), RegisterBindingText inserts through the hash_map's operator[] (0x006114F0,
// which calls the hash_map's lower_bound), and FromBindingText 0x007957D0 looks names up with CreateByHash.
class BindingTextRegistry
{
  public:
    BindingTextEntries entries;
    Message *CreateByHash(unsigned int hash);
    template <class T> void RegisterBindingText(const ECBase::ECString &name);
};

ECBase::ECString EnsureMessageSuffix(const ECBase::ECString &name);
Message *FromText(const ECBase::ECString &text);
BindingTextRegistry *GetBindingTextRegistry();
Message *FromBindingText(const ECBase::ECString &text);
void RegisterMessageName(int typeId, const ECBase::ECString &name);
} // namespace Messages

template <class T> void MessageFactoryRegistry::RegisterText(const ECBase::ECString &name)
{
    entries[Crc32Wide(name.c_str(), (int)name.length())] =
        Messages::MessageFactoryEntry(Messages::CreatorOf<T>(), name);
}

template <class T> void Messages::BindingTextRegistry::RegisterBindingText(const ECBase::ECString &name)
{
    entries[Crc32Wide(name.c_str(), (int)name.length())] = BindingTextEntry(CreatorOf<T>(), name);
}

// A message type's factory registered under its text name.
template <class T> inline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}
