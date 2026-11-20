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
        char pad0[0x58];
        int unk58;
    };
    void StartQueuedDownloads();
    bool IsIdle();
    void RequestDownloadOf(void* message);
    char pad0[0x1a0];
    ECBase::ECDynArray<MessageEntry*> messages;
};

// FUNCTION: 0x004A8440
void DADM::StartQueuedDownloads()
{
    for (unsigned int i = 0; i < messages.size(); ++i) {
        if (!IsIdle()) return;
        if (messages[i]->unk58 == 4)
            RequestDownloadOf(messages[i]);
    }
}
