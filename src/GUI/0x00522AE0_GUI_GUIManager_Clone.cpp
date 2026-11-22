#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

// MessageObserver.h supplies the base declarations used by GUIManager.
// Isolate the standalone headers, which declare those bases differently.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}

namespace SmartData {
class Attribute {
public:
    virtual void* GetOwner();
};
}

namespace SmartData {
class Attribute2 {
public:
    virtual void* GetOwner2();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute, public SmartData::Attribute2 {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIManager : public SmartData::SmartObject {
public:
    GUIManager(void* other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIManager();
    virtual void* GetOwner();
    virtual void* GetOwner2();
    int pad[13];
};
}

// FUNCTION: 0x00522AE0
void* GUI::GUIManager::Clone()
{
    return new GUI::GUIManager(this);
}

