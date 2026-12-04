#pragma once

namespace Messages
{
namespace Private
{
class Target
{
  public:
    int unk0;
};

class MessageHandler
{
  public:
    MessageHandler();
    virtual ~MessageHandler()
    {
    }
    virtual bool Handle(void *receiver, void *message) = 0;

    union {
        int unk4;
        bool(__thiscall *scaleformHandlerFn)(void *, void *);
    };
    bool (Target::*handlerFn)(void *);
    int adjust;

    template <class Fn> __forceinline void SetHandlerFn(Fn fn)
    {
        *reinterpret_cast<Fn *>(&handlerFn) = fn;
    }

    bool Handle_ScaleformManagerReceiver(void *receiver, void *message);
    bool Handle_CCAreaReceiver(void *receiver, void *message);
    bool Handle_GameObjectReceiver(void *receiver, void *message);
};
} // namespace Private
} // namespace Messages
