extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& vec_at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned int i) {
        if (first == 0 || !(i < size()))
            return s_default;
        return vec_at(i);
    }
    T* first;
    T* last;
    static T s_default;
};
}

class DADM {
public:
    class MessageEntry {
    public:
        int requestId;
    };
    MessageEntry* FindMessageByRequestId(int id);
    char pad0[0x1a0];
    ECBase::ECDynArray<MessageEntry*> messages;  // +0x1a0
};

// FUNCTION: 0x004A5BA0
DADM::MessageEntry* DADM::FindMessageByRequestId(int id)
{
    MessageEntry* result = 0;
    unsigned count = messages.size();
    for (unsigned i = 0; i < count; ++i) {
        if (messages[i]->requestId == id) {
            result = messages[i];
            break;
        }
    }
    return result;
}
