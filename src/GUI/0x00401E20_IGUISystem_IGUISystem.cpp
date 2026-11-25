#include "GameMode.h"

class IGUISystem : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~IGUISystem();
};

// FUNCTION: 0x00401E20
IGUISystem::~IGUISystem() {}
