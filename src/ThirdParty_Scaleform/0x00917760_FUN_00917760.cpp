class GLock {
public:
    char pad0[0x14];
    void Lock();
    void Unlock();
};

class GFxMovieDataDef {
public:
    class LoadTaskData {
    public:
        char pad0[0x74];
        int unk74;
        char pad78[0x6c];
        GLock lock;
        unsigned* unkF8;
        void vfunction3(unsigned* data);
    };
};

// FUNCTION: 0x00917760
void GFxMovieDataDef::LoadTaskData::vfunction3(unsigned* data)
{
    lock.Lock();
    unsigned* destination = (unsigned*)((char*)unkF8 + unk74 * 8);
    destination[0] = data[0];
    destination[1] = data[1];
    lock.Unlock();
}
