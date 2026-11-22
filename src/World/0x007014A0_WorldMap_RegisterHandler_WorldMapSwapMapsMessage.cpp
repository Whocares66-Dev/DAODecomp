#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "WorldMapSwapMapsMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared header supplies only receiver overloads, not this receiver's layout.
#define WorldMap WorldMapReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef WorldMap

namespace Messages {
class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};
}

class WorldMap : public Messages::MessageReceiver, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage(const WorldMapSwapMapsMessage& message);
    void RegisterHandler_WorldMapSwapMapsMessage();
};

// The base message's local initialization guard is not exposed by its header.
extern unsigned int DAT_00C1D264;
typedef Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapSwapMapsMessage,
    &WorldMap::HandleMessage> SwapMapsHandler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline
MemberFunctionMessageHandler<WorldMap, WorldMapSwapMapsMessage, &WorldMap::HandleMessage>::MemberFunctionMessageHandler()
{
    typedef bool (WorldMap::*Fn)(const WorldMapSwapMapsMessage&);
    *(Fn*)&handlerFn = &WorldMap::HandleMessage;
}
} }

// FUNCTION: 0x007014A0
void WorldMap::RegisterHandler_WorldMapSwapMapsMessage()
{
    SwapMapsHandler* h = new SwapMapsHandler();
    if ((WorldMapSwapMapsMessage::GetType::s_guard & 1) == 0) {
        WorldMapSwapMapsMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapSwapMapsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(StaticClassInfo(), &WorldMapSwapMapsMessage::s_classInfo, h);
}
