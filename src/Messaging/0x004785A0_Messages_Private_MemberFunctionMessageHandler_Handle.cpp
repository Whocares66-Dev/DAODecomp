namespace Messages {
namespace Private {
class OnlineFeatures {
public:
    int unk0;
};
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    int unk4;                                        // +0x4
    bool (OnlineFeatures::*handlerFn)(void*);        // +0x8
    int adjust;                                      // +0xc
    virtual bool Handle(void* receiver, void* message);
};

// FUNCTION: 0x004785A0
bool MemberFunctionMessageHandler::Handle(void* receiver, void* message)
{
    int off = receiver ? (int)receiver - 8 : 0;
    return (((OnlineFeatures*)((char*)off + adjust))->*handlerFn)(message);
}
}
}
