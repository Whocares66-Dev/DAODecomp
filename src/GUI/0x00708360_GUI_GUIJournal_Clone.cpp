#include "GUI/GUIScene.h"
#include "GUI/GUIJournal.h"
namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};


// Stand-in for the member objects' common vtable: slots 0..20 are unnamed.
class PRCSubBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
};

class PRCSub : public PRCSubBase {
public:
    virtual void SetContent(const void* p);
};


}

// FUNCTION: 0x00708360
SmartData::SmartObject* GUI::GUIJournal::Clone()
{
    return new GUI::GUIJournal(*this);
}
