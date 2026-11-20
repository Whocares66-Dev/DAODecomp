extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData { class IAttribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void HasMember();
    virtual void AddMember();
    virtual void RemoveMember();
    virtual void SetMemberName();
    virtual void GetMemberId();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void SetFromText();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void CreateMemberIterator();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(int value);
    int pad[3];
}; }

namespace GUI {
class TournamentScoreboardEntry {
public:
    int pad0[0x58 / 4];
    SmartData::IAttribute sub58;
    int pad1[(0x80 - 0x58 - sizeof(SmartData::IAttribute)) / 4];
    SmartData::IAttribute sub80;
    SmartData::IAttribute sub90;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T* Ptr(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
}

class Stub {
public:
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>* GetAddress_0xC();
};

namespace GUI {
class GUITournamentScoreboard {
public:
    int pad0[0xc0 / 4];
    void ForScript_SetTournamentScoreboardEntry(unsigned int index, int a, int b, int c);
};

}
// FUNCTION: 0x0072B690
void GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry(unsigned int index, int a, int b, int c)
{
    if (index < 0xf) {
        ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>* arr =
            reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 0xc0)->GetAddress_0xC();
        (*arr->Ptr(index))->sub58.Set(a);
        (*arr->Ptr(index))->sub80.Set(b);
        (*arr->Ptr(index))->sub90.Set(c);
    }
}

