#include <string.h>
#include "TiXmlString.h" // verified class header (tools/adopt.py)

void __cdecl Free(void *p);

struct Rep
{
    unsigned int size;
    unsigned int capacity;
    char str[1];
};
extern Rep DAT_00C3EC58;
class FUN_008D5E60
{
  public:
    Rep *rep_;
    void Init(unsigned int sz, unsigned int cap);
};

struct TiXmlNode
{
    int pad[6];
    TiXmlString value;
    void SetValue(const char *str);
};
// Assigns the supplied text to the node's value.

namespace NXU
{
class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
};
class TiXmlNode : public TiXmlBase
{
  public:
    char pad0[0x20 - 4];
    char *value;
};
class TiXmlComment : public TiXmlNode
{
  public:
    virtual ~TiXmlComment();
    virtual void Print(void *file, int indent);
    virtual void Parse();
    virtual void StreamOut();
};
void nxu_fputs(const char *str, void *file);
void nxu_fprintf(void *file, const char *format, const char *text);
} // namespace NXU
extern const char DAT_00B396D4[];
extern const char DAT_00AEEAA4[];

// From src/ThirdParty_PhysX/0x008D5E60_FUN_008D5E60.cpp
// FUNCTION: 0x008D5E60
void FUN_008D5E60::Init(unsigned int sz, unsigned int cap)
{
    if (cap)
    {
        unsigned int bytesNeeded = sizeof(Rep) + cap;
        unsigned int intsNeeded = (bytesNeeded + sizeof(int) - 1) / sizeof(int);
        rep_ = (Rep *)new int[intsNeeded];
        rep_->str[rep_->size = sz] = '\0';
        rep_->capacity = cap;
    }
    else
    {
        rep_ = &DAT_00C3EC58;
    }
}

// From src/ThirdParty_PhysX/0x008D5EE0_FUN_008D5EE0.cpp
// FUNCTION: 0x008D5EE0
void TiXmlNode::SetValue(const char *str)
{
    value.assign(str, (unsigned int)strlen(str));
}

// From src/ThirdParty_PhysX/0x008D60B0_NXU_TiXmlComment_Print.cpp
// FUNCTION: 0x008D60B0
void NXU::TiXmlComment::Print(void *file, int indent)
{
    if (indent > 0)
    {
        do
        {
            NXU::nxu_fputs(DAT_00B396D4, file);
            --indent;
        } while (indent != 0);
    }
    NXU::nxu_fprintf(file, DAT_00AEEAA4, this->value + 8);
}

// From src/ThirdParty_PhysX/0x008D6280_FUN_008D6280.cpp
// FUNCTION: 0x008D6280
TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        Free(rep_);
    }
}
