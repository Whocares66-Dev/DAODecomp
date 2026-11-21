// Candidate for 0x00A34CC0 CNetLayer::SendMessage. Check: python tools/daocheck.py <this file>

int __cdecl deflate(void* strm, int flush);
int __cdecl compress2(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen, int level);
void* operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

class ECMemory {
public:
    static void __cdecl Free(void* p);
};

class CNetLayerWindow {
public:
    int pad0;
    int pad1;
    int state;
    int target;
    int padA[(0x948 - 0x10) / 4];
    unsigned int* strm;
    int padB[(0x950 - 0x94c) / 4];
};

class CNetLayer {
public:
    int pad0[4];
    CNetLayerWindow windows[4];
    int pad2550[(0x2954 - 0x2550) / 4];
    int buffer2954[(0x43204 - 0x2954) / 4];
    int hostWindowIndex;
    int pad43208[(0x4323c - 0x43208) / 4];
    unsigned int highestWindowIndex;

    int QueueFragmentedMessage(int target, void* data, unsigned int length, unsigned int flags);
    int SendMessage(int targetId, void* data, unsigned int size, unsigned int flags);
};

// FUNCTION: 0x00A34CC0
int CNetLayer::SendMessage(int targetId, void* data, unsigned int size, unsigned int flags)
{
    int local10 = targetId;
    if (targetId == -3) {
        if (hostWindowIndex != -1)
            local10 = windows[hostWindowIndex].target;
        else
            return 0;
    }
    if ((flags & 1) != 0 || size < 0x80)
        return QueueFragmentedMessage(local10, data, size, flags);
    unsigned int sourceLen = size;

    unsigned int* strm = 0;
    int local4 = 0;
    int bVar1 = 0;
    unsigned int local14 = size + 0x10;
    int iVar3;
    unsigned char* p;
    size = local14;
    if (local14 >= 0x20000)
        p = (unsigned char*)operator_new(local14);
    else
        p = (unsigned char*)buffer2954;

    if (targetId != -2) {
        unsigned int idx = 0;
        for (; idx <= highestWindowIndex; ++idx) {
            if (windows[idx].state == 1 && windows[idx].target == targetId && windows[idx].strm != 0) {
                flags = flags | 0x20;
                strm = windows[idx].strm;
                *strm = (unsigned int)data;
                strm[1] = sourceLen;
                strm[2] = 0;
                strm[3] = (unsigned int)(p + 4);
                bVar1 = 1;
                strm[4] = size;
                strm[5] = 0;
                iVar3 = deflate(strm, 2);
                size = size - strm[4];
                goto LAB_end1;
            }
        }
    }    iVar3 = compress2(p + 4, (unsigned long*)&size, (const unsigned char*)data, sourceLen, 7);

LAB_end1:
    if (iVar3 != 0) {
        if (local14 >= 0x20000)
            operator_delete(p);
        local14 = local14 * 2;
        size = local14;
        if (local14 >= 0x20000)
            p = (unsigned char*)operator_new(local14);
        else
            p = (unsigned char*)buffer2954;
        if (!bVar1) {
            iVar3 = compress2(p + 4, (unsigned long*)&size, (const unsigned char*)data, sourceLen, 7);
        } else {
            *strm = (unsigned int)data;
            strm[1] = sourceLen;
            strm[2] = 0;
            strm[3] = (unsigned int)(p + 4);
            strm[4] = size;
            strm[5] = 0;
            iVar3 = deflate(strm, 2);
            size = size - strm[4];
        }
        if (iVar3 != 0)
            goto LAB_end2;
    }
    p[0] = (unsigned char)sourceLen;
    p[1] = (unsigned char)(sourceLen >> 8);
    p[2] = (unsigned char)(sourceLen >> 0x10);
    p[3] = (unsigned char)(sourceLen >> 0x18);
    local4 = QueueFragmentedMessage(local10, p, size + 4, flags | 0x10);

LAB_end2:
    if (local14 >= 0x20000)
        operator_delete(p);
    return local4;
}
