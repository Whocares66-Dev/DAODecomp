#include "ECBase/ECString.h"
#include <windows.h>
#include "GraphicsStructures/MorphBuilderXML.h"
#include "Resources.h" // verified class header (tools/adopt.py)
extern ECBase::ECString g_emptyString, g_xmlExtension;
extern int DAT_00AF046C;
#include "Multithreading/SynchSafePointer.h"
namespace GraphicsStructures
{
class Morph;
}
namespace ECResMan
{
bool __cdecl IsValidResourceName(void *, bool);
}
__forceinline Resources::~Resources()
{
    Release();
}
namespace XMLParser2
{
class ExpatParser
{
  public:
    int pad[5];
    ExpatParser();
    ~ExpatParser();
    bool Parse(void *, int, void *);
};
} // namespace XMLParser2
// __noop() supplies zero late enough for VC8 to compare against the zero in BL.
__forceinline bool IsNonzero(bool value)
{
    return value != __noop();
}
namespace GraphicsStructures
{
// FUNCTION: 0x0057A260
Multithreading::SynchSafePointer<Morph> __cdecl LoadMorph(ECBase::ECString *name, void *device)
{
    static char s_morExtension[28];
    Multithreading::SynchSafePointer<Morph> result(0);
    ECBase::ECString lower = name->ToLowerAscii();
    unsigned idx = lower.find(*(ECBase::ECString *)s_morExtension, 0);
    ECBase::ECString *right = idx != -1 ? &g_emptyString : (ECBase::ECString *)s_morExtension;
    ECBase::ECString a = lower + (const wchar_t *)right;
    ECBase::ECString b = a + (const wchar_t *)&g_xmlExtension;
    if (ECResMan::IsValidResourceName(&b, false))
    {
        Resources res = Resources::Find(&b, DAT_00AF046C);
        if (res.resource)
        {
            XMLParser2::ExpatParser parser;
            MorphBuilderXML builder(device);
            if (IsNonzero(parser.Parse(res.Data(), res.Size(), &builder)))
                result = (Morph *)builder.TakeMorph();
        }
    }
    if (!result.target)
    {
        Resources res = Resources::Find(&a, DAT_00AF046C);
        if (res.resource)
        {
            MorphBuilderXML builder(device);
            if (IsNonzero(builder.Load(&res)))
                result = (Morph *)builder.TakeMorph();
        }
    }
    return result;
}
} // namespace GraphicsStructures
