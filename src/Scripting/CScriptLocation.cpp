#include "CScriptLocation.h"

class CResGFF
{
  public:
    unsigned int ReadFieldDWORD(void *structRef, char *label, int *success, unsigned int defaultValue);
    float ReadFieldFLOAT(unsigned int *structHandle, char *label, int *success, float defaultValue);
    int WriteFieldDWORD(void *structRef, unsigned int value, const char *label);
    int WriteFieldFLOAT(void *structRef, float value, const char *label);
};

// From src/Scripting/0x0064DD90_CScriptLocation_CScriptLocation_copy.cpp
// FUNCTION: 0x0064DD90
CScriptLocation &CScriptLocation::operator=(const CScriptLocation &src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    orientation.x = src.orientation.x;
    orientation.y = src.orientation.y;
    orientation.z = src.orientation.z;
    area = src.area;
    return *this;
}

// From src/Scripting/0x007ABCB0_CScriptLocation_Equals.cpp
// FUNCTION: 0x007ABCB0
int CScriptLocation::Equals(const CScriptLocation *other) const
{
    if (area == other->area)
    {
        if (Vector3::Equals((const Vector3 *)&orientation, (const Vector3 *)&other->orientation))
        {
            if (Vector3::Equals((const Vector3 *)&position, (const Vector3 *)&other->position))
            {
                return 1;
            }
        }
    }
    return 0;
}

// From src/Scripting/0x007ABD00_CScriptLocation_CScriptLocation.cpp
// FUNCTION: 0x007ABD00
CScriptLocation::CScriptLocation()
{
    area = -1;
}

// From src/Scripting/0x007ABD20_CScriptLocation_ReadFromGff.cpp
// FUNCTION: 0x007ABD20
unsigned int CScriptLocation::ReadFromGff(void *gff, unsigned int structId)
{
    unsigned int success;
    CResGFF *res = (CResGFF *)gff;
    unsigned int handle = structId;
    this->area = res->ReadFieldDWORD((void *)handle, "Area", (int *)&success, 0);
    unsigned int ok = success & 1;
    this->orientation.x = res->ReadFieldFLOAT((unsigned int *)handle, "OrientationX", (int *)&success, 0.0f);
    ok &= success;
    this->orientation.y = res->ReadFieldFLOAT((unsigned int *)handle, "OrientationY", (int *)&success, 0.0f);
    ok &= success;
    this->orientation.z = res->ReadFieldFLOAT((unsigned int *)handle, "OrientationZ", (int *)&success, 0.0f);
    ok &= success;
    this->position.x = res->ReadFieldFLOAT((unsigned int *)handle, "PositionX", (int *)&success, 0.0f);
    ok &= success;
    this->position.y = res->ReadFieldFLOAT((unsigned int *)handle, "PositionY", (int *)&success, 0.0f);
    ok &= success;
    this->position.z = res->ReadFieldFLOAT((unsigned int *)handle, "PositionZ", (int *)&success, 0.0f);
    return (volatile unsigned int &)success & ok;
}

// From src/Scripting/0x007ABE10_CScriptLocation_WriteToGff.cpp
// FUNCTION: 0x007ABE10
unsigned int CScriptLocation::WriteToGff(void *gff, void *gffStruct)
{
    CResGFF *g = (CResGFF *)gff;
    int s = g->WriteFieldDWORD(gffStruct, area, "Area") & 1;
    s &= g->WriteFieldFLOAT(gffStruct, orientation.x, "OrientationX");
    s &= g->WriteFieldFLOAT(gffStruct, orientation.y, "OrientationY");
    s &= g->WriteFieldFLOAT(gffStruct, orientation.z, "OrientationZ");
    s &= g->WriteFieldFLOAT(gffStruct, position.x, "PositionX");
    s &= g->WriteFieldFLOAT(gffStruct, position.y, "PositionY");
    return g->WriteFieldFLOAT(gffStruct, position.z, "PositionZ") & s;
}

CScriptLocation::~CScriptLocation()
{
}

// From src/Scripting/0x0072B690_GUI_GUITournamentScoreboard_ForScript_SetTournamentScoreboardEntry.cpp
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData
{
class ScoreboardIntAttribute : public IAttribute
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual bool HasMember(unsigned int id);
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
