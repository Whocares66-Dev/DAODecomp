extern "C" void __cdecl _invalid_parameter_noinfo();
class Core {
public:
    int unk0;
    void VectorClear(bool flag);
};
namespace ECBase {
template<class T> class ECDynArray : public Core {
public:
    static T s_default;
    T* first;
    T* last;
    unsigned Size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return s_default;
    }
};
}
class ContentManager { public: void MarkProgressDirty(); };
class OnlineFeatures {
public:
    int pad0[0x6d20 / 4];
    ContentManager* contentManager;
};
class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};
class DADM {
public:
    class MessageEntry { public: ~MessageEntry(); };
    int pad0[0x19c / 4];
    ECBase::ECDynArray<MessageEntry*> messages;
    void ClearMessageEntries();
};
// FUNCTION: 0x004A7020
void DADM::ClearMessageEntries()
{
    for (unsigned i = 0; i < messages.Size(); ++i) {
        if (messages.At(i) != 0) {
            delete messages.At(i);
            messages.At(i) = 0;
        }
    }
    messages.VectorClear(false);
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->contentManager != 0) {
            f->contentManager->MarkProgressDirty();
        }
    }
}
