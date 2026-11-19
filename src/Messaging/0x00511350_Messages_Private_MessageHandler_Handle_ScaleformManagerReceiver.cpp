namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    bool (__thiscall *handlerFn)(void*, void*);  // +0x4
    virtual bool Handle(void*receiver, void*message);
};

// FUNCTION: 0x00511350
bool MessageHandler::Handle(void*receiver, void*message)
{
    return handlerFn(receiver, message);
}
}
}
