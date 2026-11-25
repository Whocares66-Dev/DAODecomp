#pragma once
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace GUI {
class RunConsoleCommandMessage : public GUIMessage {
public:
    RunConsoleCommandMessage();
    RunConsoleCommandMessage(const RunConsoleCommandMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void* ar);
    static void* Create();
    std::wstring text;
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
    virtual void Serialize(void* p);
};

