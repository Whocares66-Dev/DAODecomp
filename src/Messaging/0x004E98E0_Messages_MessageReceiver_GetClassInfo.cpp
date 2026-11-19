namespace Messages {
class MessageReceiver {
public:
    static int s_classInfo;
    int* GetClassInfo();
};
}
// FUNCTION: 0x004E98E0
int* Messages::MessageReceiver::GetClassInfo()
{
    return &s_classInfo;
}
