class GMutexSignal {
public:
    bool IsNull() const;
};
class GMutex {
public:
    int pad0[5];
    GMutexSignal* signal;
    virtual bool IsSignaled() const;
};
// FUNCTION: 0x00418290
bool GMutex::IsSignaled() const {
    return signal->IsNull();
}
