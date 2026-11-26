#include "GUI/GUICredits.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include <string>
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

extern template __declspec(noinline) std::wstring::~basic_string();

namespace ECBase {
class ECString;
}

namespace SmartData {
struct IAttribute;
}

namespace SmartData {
template<class T> struct AttrSize { enum { words = 10 }; };
}

namespace SmartData {
template<> struct AttrSize<unsigned int> { enum { words = 4 }; };
}

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBaseA;
}

namespace SmartData {
class AttrBaseB {
public:
    virtual ~AttrBaseB();
};
}


// From src/GUI/0x0071F6C0_GUI_GUICredits_GUICredits.cpp
// FUNCTION: 0x0071F6C0
GUI::GUICredits::~GUICredits()
{
}

// From src/GUI/0x0071F8B0_GUI_GUICredits_CountNewlines.cpp
// FUNCTION: 0x0071F8B0
unsigned __stdcall GUI::GUICredits::CountNewlines(std::wstring* text)
{
    int* w = (int*)text;
    const wchar_t* s;
    if ((unsigned)w[6] >= 8) {
        s = (const wchar_t*)w[1];
    } else {
        s = (const wchar_t*)&w[1];
    }
    unsigned r = 0;
    unsigned i = 0;
    unsigned n = (unsigned)w[5];
    n = n - 1;
    if (n != 0) {
        do {
            if (s[i] == 0xd && s[i + 1] == 10) {
                r = r + 1;
            }
            i = i + 1;
        } while (i < n);
    }
    return r;
}

// From src/GUI/0x0071F8F0_GUI_GUICredits_Clone.cpp
// FUNCTION: 0x0071F8F0
SmartData::SmartObject* GUI::GUICredits::Clone()
{
    return new GUICredits(*this);
}
