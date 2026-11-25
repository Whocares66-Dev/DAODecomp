#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x00522B70 GUI::GUIManager::Initialize.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)






namespace GUI {
void RegisterMessageFactories();
}

namespace GUI {
class GUIManager : public SmartData::SmartObject {
public:
    GUIManager(void* other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~GUIManager();
    virtual void* GetOwner();
    virtual void* GetOwner2();
    bool Initialize();
};
}

// FUNCTION: 0x00522B70
bool GUI::GUIManager::Initialize()
{
    GUI::RegisterMessageFactories();
    this->RegisterClass();
    return true;
}
