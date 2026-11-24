// 0x0079ADD0 CCTrigger::~CCTrigger.
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"

// the exe calls these out of line
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> void vector<void*>::_Tidy() throw();
}

class CCModule {
public:
    void RemoveNamedSlot(void* a, int objectId);  // 0x00600270
};

class CCTrigger : public CCObject {
public:
    virtual int RestoreState();                   // folded stub 0x005BDCF0
    virtual int Update();                         // 0x00798DB0
    virtual int ContainsPoint(void* point);
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual void LoadFromStruct(void*gff4Struct);
    virtual void SetLocation(CCArea *area, void*position, int flag);
    virtual ~CCTrigger();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    virtual void RemoveFromArea();                // 0x0079ACF0
    std::wstring linkedTo;
    int pad2;
    std::wstring keyName;
    int pad3[(0x490 - 0x47c) / 4];
    Math::Vector4f* points;
    int pad4;
    unsigned int* outlineIndices;
    int pad5[(0x4b0 - 0x49c) / 4];
    std::vector<void*> vec;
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
