namespace std {
template <class T>
class list {
public:
    void push_front(const T& value);
    void push_back(const T& value);
};
}

class CurrentActionQueue {
public:
    int pad0[3];
    std::list<void*> subActions;
};

class CCObject {
public:
    int pad0[0xB7];
    CurrentActionQueue* currentActionQueue;
    int pad1[0x10B - 0xB8];
    unsigned char unk42C;
    unsigned char unk42D;
    unsigned char unk42E;
    unsigned char unk42F;
    void LinkSubAction(void* subAction, int front);
};

// FUNCTION: 0x0073CF20
void CCObject::LinkSubAction(void* subAction, int front)
{
    if (front != 0) {
        currentActionQueue->subActions.push_front(subAction);
        return;
    }
    currentActionQueue->subActions.push_back(subAction);
}
