struct GLock {
    int pad[8];
    void Lock();
    void Unlock();
};

class GFxMovieDataDef {
public:
    class LoadTaskData {
    public:
        int pad0[0x74 / 4];
        int unk74;
        int pad78[0xe4 / 4 - 0x78 / 4];
        GLock lock;
        void* unk104;
        int pad108;
        int unk10C;
        int unk110;
        void FUN_009177A0(const int* data);
    };
};

// Forwards a two-word record into the task data array under its lock.
// FUNCTION: 0x009177A0
void GFxMovieDataDef::LoadTaskData::FUN_009177A0(const int* data) {
    lock.Lock();
    int* destination = static_cast<int*>(unk104) + unk74 * 2;
    destination[0] = data[0];
    destination[1] = data[1];
    unk110 += 1;
    lock.Unlock();
}
