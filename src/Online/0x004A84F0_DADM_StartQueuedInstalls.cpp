extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECResMan {
class ResMan {
public:
    int unk0;
};
ResMan* __cdecl Manager();
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    T& vec_at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return begin[i];
    }
    T& operator[](unsigned int i) {
        if (begin == 0 || !(i < size()))
            return s_default;
        return vec_at(i);
    }
    int unk0;
    T* begin;
    T* end;
    static T s_default;
};
}

class DADM {
public:
    struct MessageEntry {
        char pad0[0x58];
        int type58;
    };
    void RequestInstall(void* message);
    void StartQueuedInstalls();
    char pad0[0x15d];
    unsigned char active15d;
    char pad1[0x19c - 0x15e];
    ECBase::ECDynArray<MessageEntry*> messages;
};

// FUNCTION: 0x004A84F0
void DADM::StartQueuedInstalls()
{
    if (active15d == 0)
        return;
    if (ECResMan::Manager() == 0)
        return;
    if (*(int*)ECResMan::Manager() > 0)
        return;
    for (unsigned int index = 0; index < messages.size(); ++index) {
        if (messages[index]->type58 == 0xc) {
            if (ECResMan::Manager() == 0)
                return;
            if (*(int*)ECResMan::Manager() > 0)
                return;
            RequestInstall(*(void**)messages.At(index));
        }
    }
}
