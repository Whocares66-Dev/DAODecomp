namespace Messages {
namespace Private {
class Target {
public:
    int unk0;
};
class MessageHandler {
public:
    virtual ~MessageHandler();
    int unk4;                                  // +0x4
    bool (Target::*handlerFn)(void*);          // +0x8
    int adjust;                                // +0xc
    virtual bool Handle(void*receiver, void*message);
};

// FUNCTION: 0x006A4CF0
bool MessageHandler::Handle(void*receiver, void*message)
{
    char* p = receiver ? (char*)receiver - 0x18 : 0;
    return (((Target*)(p + adjust))->*handlerFn)(message);
}
}
}
