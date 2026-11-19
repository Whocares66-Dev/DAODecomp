// Candidate for 0x005D4A50 CClientExoApp::StaticClassInfo. Check: python tools/daocheck.py <this file>

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Messages {
class MessageReceiver {
public:
    static ClassInfo s_classInfo;
};

class MessageObserver {
public:
    static ClassInfo s_classInfo;
    static ClassInfo* GetClassInfo();
};
}

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    static ClassInfo* GetClassInfo();
};
}

class CClientExoApp {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

struct MessageObserverLink {
    MessageObserverLink() {
        Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
};

struct SmartObjectLink {
    SmartObjectLink() {
        SmartData::SmartObject::s_classInfo.parent = Messages::MessageObserver::GetClassInfo();
    }
};

struct ClassInfoLink {
    ClassInfoLink(ClassInfo* self, ClassInfo* p) {
        self->parent = p;
    }
};

ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static MessageObserverLink link;
    return &s_classInfo;
}

ClassInfo* SmartData::SmartObject::GetClassInfo()
{
    static SmartObjectLink link;
    return &s_classInfo;
}

// FUNCTION: 0x005D4A50
void* CClientExoApp::StaticClassInfo()
{
    static ClassInfoLink linkCA(&CClientExoApp::s_classInfo, SmartData::SmartObject::GetClassInfo());
    return &CClientExoApp::s_classInfo;
}
