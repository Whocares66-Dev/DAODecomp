#pragma once
#include "Messages/GameMessage.h"
#pragma push_macro("std")
#undef std
namespace ECBase
{
class ECString;
}
#pragma pop_macro("std")
class RimLoadedMessage : public Messages::GameMessage
{
  public:
    RimLoadedMessage();
    RimLoadedMessage(const RimLoadedMessage &other);
    RimLoadedMessage(const ECBase::ECString &name);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~RimLoadedMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    // The VC8 string occupies 0x1c bytes at +4. Keep its storage independent
    // of consumers' legacy STL declarations; the owner defines its lifetime.
    // A character buffer preserves /GS for callers with a stack message.
    struct NameStorage
    {
        __declspec(align(4)) char storage[0x1c];
        NameStorage();
        NameStorage(const NameStorage &other);
        NameStorage(const ECBase::ECString &name);
        ~NameStorage();
        NameStorage &operator=(const NameStorage &other);
    } rimName;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
