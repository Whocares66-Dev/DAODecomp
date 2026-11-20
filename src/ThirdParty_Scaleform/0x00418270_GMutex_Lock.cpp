class GMutexImpl {
public:
    void Lock();
};

class GMutex {
public:
    int unk0[6];
    GMutexImpl* impl;
    void Lock();
};

// FUNCTION: 0x00418270
void GMutex::Lock() {
    impl->Lock();
}
