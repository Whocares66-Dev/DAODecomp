class CNetLayerWindow {
public:
    int QueueFramePrimary(unsigned short frameBufferId);
    int QueueFrameSecondary(unsigned short frameBufferId);
private:
    int pad0[0x950 / 4];
};

class CNetLayerBufferPool {
public:
    unsigned short AllocateId(int noLock);
    int SetData(unsigned short id, const void* data, unsigned int size, unsigned int aux, int locked, int unused);
    unsigned int ChangeRefCount(unsigned short id, int delta, int noLock);
};

extern unsigned short DAT_00B58EA8;

class CNetLayer {
public:
    int QueueFrame(int connection, int channel, void* frame, unsigned int length, int flags);
private:
    int pad0[0x10 / 4];
    CNetLayerWindow windows[4];
    int pad1[(0x2950 - 0x10 - 0x2540) / 4];
    CNetLayerBufferPool* bufferPool;
};

// FUNCTION: 0x00A33370
int CNetLayer::QueueFrame(int connection, int channel, void* frame, unsigned int length, int flags)
{
    if (length == 0)
        return 0;
    unsigned short id = bufferPool->AllocateId(1);
    if (id == DAT_00B58EA8)
        return 0;
    if (bufferPool->SetData(id, frame, length, 0, 1, 0) == 0)
        return 0;
    bufferPool->ChangeRefCount(id, 1, 1);
    if (channel == 1) {
        windows[connection].QueueFramePrimary(id);
        return 1;
    }
    windows[connection].QueueFrameSecondary(id);
    return 1;
}
