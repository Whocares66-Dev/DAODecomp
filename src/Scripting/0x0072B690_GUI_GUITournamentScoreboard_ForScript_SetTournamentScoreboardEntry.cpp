#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData
{
class ScoreboardIntAttribute : public IAttribute
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void *value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void *name, unsigned int key);
    virtual unsigned int GetMemberId(void *name);
    virtual void *GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *text);
    virtual void *GetTextInto(void *outText);
    virtual void *GetText(void *out);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *other);
    virtual void Set(int value);
    int pad[3];
};
} // namespace SmartData

namespace GUI
{
class TournamentScoreboardEntry
{
  public:
    int pad0[0x58 / 4];
    SmartData::ScoreboardIntAttribute sub58;
    int pad1[(0x80 - 0x58 - sizeof(SmartData::ScoreboardIntAttribute)) / 4];
    SmartData::ScoreboardIntAttribute sub80;
    SmartData::ScoreboardIntAttribute sub90;
};
} // namespace GUI

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    virtual void vf00();
    T *begin;
    T *end;
    static T s_default;
    unsigned int size() const
    {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    T &operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T *Ptr(unsigned int index)
    {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
} // namespace ECBase

namespace GUI
{
class GUITournamentScoreboard
{
  public:
    int pad0[0xc0 / 4];
    void ForScript_SetTournamentScoreboardEntry(unsigned int index, int a, int b, int c);
};

} // namespace GUI
// FUNCTION: 0x0072B690
void GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry(unsigned int index, int a, int b, int c)
{
    if (index < 0xf)
    {
        ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *arr =
            reinterpret_cast<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *>(
                reinterpret_cast<Stub *>(reinterpret_cast<char *>(this) + 0xc0)->GetAddress_0xC());
        (*arr->Ptr(index))->sub58.Set(a);
        (*arr->Ptr(index))->sub80.Set(b);
        (*arr->Ptr(index))->sub90.Set(c);
    }
}
