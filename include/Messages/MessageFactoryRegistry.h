#pragma once
// The message factories: a message's class name (its CRC) -> its Create function, and the binding-text registry.
// RegisterText / RegisterBindingText are templates instantiated once per message class (0x00474FD0 is the entry's
// destructor, 0x00488AC0 the hash_map's operator[], 0x006114F0 the map's). The original assigned a whole entry built
// as a temporary (entries[key] = MessageFactoryEntry(T::Create, name)): a named local would carry a /GS cookie the
// exe has not, and member-by-member copies are not its code.
#include "ECBase/ECString.h"
#include <hash_map>
#include <map>

namespace Messages {
class Message;
typedef Message* (*MessageCreator)();
class MessageFactoryEntry {
public:
    MessageCreator create;
    ECBase::ECString name;
    int flag;
    MessageFactoryEntry(MessageCreator c, const ECBase::ECString& n) : create(c), name(n), flag(0) {}
    ~MessageFactoryEntry();
};
// The message headers do not agree yet on Create's return type (void* in most, Message* or the class itself in
// others); the cast takes any of them and generates no code.
template<class T> inline MessageCreator CreatorOf() { return reinterpret_cast<MessageCreator>(&T::Create); }
}

typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> MessageFactoryEntries;
typedef std::map<unsigned int, Messages::MessageFactoryEntry> BindingTextEntries;
// the exe has both operator[] out of line (an entry has no default constructor to inline them with)
template<> Messages::MessageFactoryEntry& MessageFactoryEntries::operator[](const unsigned int&);
template<> Messages::MessageFactoryEntry& BindingTextEntries::operator[](const unsigned int&);

class MessageFactoryRegistry {
public:
    MessageFactoryEntries entries;
    template<class T> void RegisterText(const ECBase::ECString& name);
};

namespace Messages {
class BindingTextRegistry : public BindingTextEntries {
public:
    template<class T> void RegisterBindingText(const ECBase::ECString& name);
};
}

template<class T> void MessageFactoryRegistry::RegisterText(const ECBase::ECString& name)
{
    entries[Crc32Wide((void*)name.c_str(), (int)name.length())] = Messages::MessageFactoryEntry(Messages::CreatorOf<T>(), name);
}

template<class T> void Messages::BindingTextRegistry::RegisterBindingText(const ECBase::ECString& name)
{
    (*this)[Crc32Wide((void*)name.c_str(), (int)name.length())] = MessageFactoryEntry(CreatorOf<T>(), name);
}
