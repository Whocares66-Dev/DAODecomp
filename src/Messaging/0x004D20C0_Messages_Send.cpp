class MessageRegistry {
public:
    static MessageRegistry* Get();
    bool Dispatch(void* a, void* b);
};

namespace Messages {
bool Send(void* a, void* b);
}

// FUNCTION: 0x004D20C0
bool Messages::Send(void* param_1, void* param_2)
{
    if (param_2 != 0) {
        return MessageRegistry::Get()->Dispatch(param_2, param_1);
    }
    return false;
}
