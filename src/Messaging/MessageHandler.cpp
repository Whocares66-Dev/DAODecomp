#include "Messages/Private/MessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

// From
// src/Messaging/0x00511350_Messages_Private_MessageHandler_Handle_ScaleformManagerReceiver.cpp
namespace Messages {
namespace Private {
// FUNCTION: 0x00511350
bool MessageHandler::Handle_ScaleformManagerReceiver(void *receiver,
                                                     void *message) {
  return scaleformHandlerFn(receiver, message);
}
} // namespace Private
} // namespace Messages

// From src/Messaging/0x0060C480_Messages_Private_MessageHandler_Handle.cpp
namespace Messages {
namespace Private {
// FUNCTION: 0x0060C480
bool MessageHandler::Handle(void *receiver, void *message) {
  return (((Target *)((char *)receiver + adjust))->*handlerFn)(message);
}
} // namespace Private
} // namespace Messages

// From
// src/Messaging/0x0067BC60_Messages_Private_MessageHandler_Handle_CCAreaReceiver.cpp
namespace Messages {
namespace Private {
// FUNCTION: 0x0067BC60
bool MessageHandler::Handle_CCAreaReceiver(void *receiver, void *message) {
  char *r = receiver ? (char *)receiver - 0xd4 : 0;
  return (((Target *)(r + adjust))->*handlerFn)(message);
}
} // namespace Private
} // namespace Messages

// From
// src/Messaging/0x006A4CF0_Messages_Private_MessageHandler_Handle_GameObjectReceiver.cpp
namespace Messages {
namespace Private {
// FUNCTION: 0x006A4CF0
bool MessageHandler::Handle_GameObjectReceiver(void *receiver, void *message) {
  char *p = receiver ? (char *)receiver - 0x18 : 0;
  return (((Target *)(p + adjust))->*handlerFn)(message);
}
} // namespace Private
} // namespace Messages
