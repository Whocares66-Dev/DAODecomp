// 0x0079ADD0 CCTrigger::~CCTrigger.
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCTrigger.h"

// the exe calls these out of line
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> void vector<void*>::_Tidy() throw();
}

class CCModule {
public:
    void RemoveNamedSlot(void* a, int objectId);  // 0x00600270
};


// FUNCTION: 0x0079ADD0
CCTrigger::~CCTrigger()
{
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        m->RemoveNamedSlot(&this->namedSlot, CGameObject_data.Get());
    }
    if (this->GetArea() != 0) {
        this->RemoveFromArea();
    }
    CCObject::ReleaseAnimation();
    if (this->points != 0) {
        ::operator delete(this->points);
        this->points = 0;
    }
    if (this->outlineIndices != 0) {
        ::operator delete(this->outlineIndices);
        this->outlineIndices = 0;
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
}
