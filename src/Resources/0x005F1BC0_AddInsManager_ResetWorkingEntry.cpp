namespace std {
class wstring {
    int pad[7];
public:
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

struct Temp { std::wstring e; Temp(const char* s) : e(s) {} };

class OnlineRec40A { char pad[64]; };
class PrereqItem;
namespace ECBase { template<class T> class ECDynArray { public: int unk0; T* first; T* last; int unkC; void RemoveAt(unsigned int); __forceinline unsigned size() const { return first ? last-first : 0; } __forceinline void Clear(); }; }

class AddInsManager {
public:
    char pad0[0x30];
    std::wstring w30;
    std::wstring w4c;
    std::wstring w68;
    std::wstring w84;
    std::wstring wA0;
    std::wstring wBC;
    std::wstring wD8;
    std::wstring wF4;
    std::wstring w110;
    std::wstring w12C;
    std::wstring w148;
    std::wstring w164;
    std::wstring w180;
    int unk19C;
    int unk1A0;
    int unk1A4;
    char unk1A8;
    char unk1A9;
    char unk1AA;
    char pad1[0x1B0 - 0x1AB];
    int unk1B0;
    char pad2[0x2CC - 0x1B4];
    ECBase::ECDynArray<OnlineRec40A> prereqs2CC;

    int unk2DC;
    int unk2E0;
    int unk2E4;
    int unk2E8;
    int unk2EC;
    int unk2F0;
    template<class T> void EraseVectorElementAt(unsigned int index);
    void ResetWorkingEntry();
};

template<class T> __forceinline void ECBase::ECDynArray<T>::Clear()
{
    unsigned count;
    while ((count = size()) != 0)
        reinterpret_cast<AddInsManager*>(this)->EraseVectorElementAt<PrereqItem>(0);
}

// FUNCTION: 0x005F1BC0
void AddInsManager::ResetWorkingEntry()
{

    {
        std::wstring e = std::wstring("");
        w30 = e;
    }
    {
        std::wstring e = std::wstring("");
        w4c = e;
    }
    unk2DC = 0;
    {
        std::wstring e = std::wstring("");
        w68 = e;
    }
    unk2E0 = 0;
    {
        std::wstring e = std::wstring("");
        w84 = e;
    }
    unk2E4 = 0;
    {
        std::wstring e = std::wstring("");
        wA0 = e;
    }
    {
        std::wstring e = std::wstring("");
        wBC = e;
    }
    unk2E8 = 0;
    {
        std::wstring e = std::wstring("");
        wD8 = e;
    }
    unk2EC = 0;
    {
        std::wstring e = std::wstring("");
        wF4 = e;
    }
    {
        std::wstring e = std::wstring("");
        w110 = e;
    }
    {
        std::wstring e = std::wstring("");
        w12C = e;
    }
    {
        std::wstring e = std::wstring("");
        w148 = e;
    }
    unk2F0 = 0;
    {
        std::wstring e = std::wstring("");
        w164 = e;
    }
    {
        Temp t("-1");
        w180 = t.e;
    }
    unk1B0 = 0;
    unk19C = -1;
    unk1A0 = -1;
    unk1A4 = 0;
    unk1A8 = 0;
    unk1AA = 0;
    unk1A9 = 0;
    prereqs2CC.Clear();
}
