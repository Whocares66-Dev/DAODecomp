class AcceptDataTarget {
public:
    virtual void Accept();
};

class GameMode {
public:
    virtual bool AcceptData(void* data);
};

// FUNCTION: 0x006942A0
bool GameMode::AcceptData(void* data)
{
    if (data != 0) {
        static_cast<AcceptDataTarget*>(data)->Accept();
    }
    return true;
}
