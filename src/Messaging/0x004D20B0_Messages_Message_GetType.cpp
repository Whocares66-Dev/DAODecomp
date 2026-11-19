namespace Messages {
class Message {
public:
    static int s_classInfo;
    int* GetType();
};
}
// FUNCTION: 0x004D20B0
int* Messages::Message::GetType()
{
    return &s_classInfo;
}
