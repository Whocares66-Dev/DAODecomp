#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace GUI {
class GUIMessage : public Messages::Message {
public:
    __forceinline void* GetType() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
class RunScriptMessage : public GUIMessage {
public:
    RunScriptMessage();
    RunScriptMessage(const RunScriptMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~RunScriptMessage();
    virtual void Read(void* stream);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring scriptText;
};
}
