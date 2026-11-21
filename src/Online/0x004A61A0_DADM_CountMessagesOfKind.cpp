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
        if (first == 0 || !(i < size())) return s_default;
        return vec_at(i);
    }
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
};
}
namespace std { class wstring { int unk[7]; }; }
class DADM {
public:
    struct MessageEntry {
        int requestId;
        std::wstring unk4, unk20, unk3C;
        int kind;
    };
    bool IsOfferKnown(const std::wstring& a, const std::wstring& b, const std::wstring& c);
    int CountMessagesOfKind(int kind, bool onlyUnknown);
    int pad0[0x19c/4];
    ECBase::ECDynArray<MessageEntry*> messages;
};
// FUNCTION: 0x004A61A0
int DADM::CountMessagesOfKind(int kind, bool onlyUnknown)
{
    int count = 0;
    for (unsigned i=0; i < messages.size(); ++i) {
        if (messages[i] && messages[i]->kind == kind) {
            if (!onlyUnknown || !IsOfferKnown(messages[i]->unk4, messages[i]->unk20, messages[i]->unk3C))
                ++count;
        }
    }
    return count;
}
