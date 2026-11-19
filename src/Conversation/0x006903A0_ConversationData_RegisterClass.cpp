namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class MessageRegistry {
public:
    static void* Get();
};

class ConversationData : public SmartData::SmartObject {
public:
    static int* StaticMessageReceiverType();
    void RegisterClass();
    void RegisterHandler_SelectResponseMessage();
};

// FUNCTION: 0x006903A0
void ConversationData::RegisterClass()
{
    int* p = StaticMessageReceiverType();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        ConversationData* self = (ConversationData*)MessageRegistry::Get();
        self->RegisterHandler_SelectResponseMessage();
        return;
    }
}
