#pragma once

// VC8 containers are complete in the registry implementation.
namespace std {
template<class T> class allocator;
template<class T, class A> class _Vector_val;
}

namespace Messages {
struct ClassInfo;
class Message;
class MessageReceiver;
struct PostedMessage;
namespace Private { class MessageHandler; }
bool Send(Message* message, MessageReceiver* receiver);
}

class MessageRegistry {
    typedef Messages::Private::MessageHandler RegistryHandler;
    typedef std::_Vector_val<RegistryHandler*, std::allocator<RegistryHandler*> > SlotVectorBase;
public:
    class Row;
private:
    class Rows;
    // The registry owns a VC8 vector here. Keep its implementation header
    // private so clients of Register need only the messaging declarations.
    __declspec(align(4)) unsigned char rowStorage[16];
    Rows& rows();
    MessageRegistry(const MessageRegistry&);
    MessageRegistry& operator=(const MessageRegistry&);
public:
    int nextClassId;
    char pad14[4];
    Messages::PostedMessage** blocks;
    unsigned int cap, head, count;

    static Row s_defaultRow;
    static RegistryHandler* s_defaultSlot;
    MessageRegistry();
    ~MessageRegistry();
    static MessageRegistry* Get();
    void AssignClassId(int* classId);

    // Preserve the out-of-line call in HasHandler.
    inline __declspec(noinline) SlotVectorBase& GetRow(unsigned int index);
    bool HasHandler(Messages::ClassInfo* a, Messages::ClassInfo* b);
    RegistryHandler* Find(Messages::ClassInfo* a, Messages::ClassInfo* b);
    bool Dispatch(Messages::MessageReceiver* receiver, Messages::Message* message);
    void DeliverPosted();
    void Register(unsigned int* classId, unsigned int* slot, unsigned int value);
};
