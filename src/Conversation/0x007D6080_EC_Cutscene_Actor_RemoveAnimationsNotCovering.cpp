namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& At(unsigned int i) { if (i < size()) return ((T* volatile&)first)[i]; return T::s_empty; }
    void RemoveAt(unsigned int index);
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    class ActionPlayAnimation {
    public:
        void UndoAppliedGad();
    };

    class ClipRecord {
    public:
        ClipRecord();
        ~ClipRecord();
        bool Outside(const double& t) const { return t < f38 || t >= f3c; }
        std::wstring name;
        std::wstring desc;
        float f38;
        float f3c;
        ActionPlayAnimation* action;
        static ClipRecord s_empty;
    };

    void RemoveAnimation(std::wstring* treeName, std::wstring* clipName);
    void RemoveAnimationsNotCovering(volatile float time);

    char pad0[0x528];
    ECBase::ECDynArray<ClipRecord> clipRecords;
};
}
}

// FUNCTION: 0x007D6080
void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)
{
    unsigned int i = 0;
    while (i < clipRecords.size()) {
        ClipRecord* r = &clipRecords.At(i);
        double start = r->f38;
        double t = time;
        if (!(t < start || t >= r->f3c)) {
            ++i;
        } else {
            RemoveAnimation(&r->name, &r->desc);
            r->action->UndoAppliedGad();
            clipRecords.RemoveAt(i);
        }
    }
}
