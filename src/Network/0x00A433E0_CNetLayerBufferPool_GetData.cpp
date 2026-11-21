#include "CNetLayerBufferPage.h"
#include "Multithreading/Mutex.h"

class CNetLayerBufferPool {
public:
    int Lock();
    int Unlock();
    int GetData(unsigned int id, void** outData, unsigned int* outSize, unsigned int* outAux, unsigned short* outNextId, int locked);
private:
    unsigned short firstUsedId;
    unsigned short unk2;
    unsigned int currentPage;
    unsigned int usedCount;
    unsigned int peakUsedCount;
    unsigned int pageCount;
    unsigned int peakPageCount;
    CNetLayerBufferPage* pages[256];
    Multithreading::Mutex mutex;
};

int CNetLayerBufferPool::Lock() {
    mutex.Lock(-1);
    return 1;
}

int CNetLayerBufferPool::Unlock() {
    mutex.Unlock();
    return 1;
}

__forceinline unsigned short MakeId(unsigned short page, unsigned short slot)
{
    page <<= 8;
    return page + slot;
}

// FUNCTION: 0x00A433E0
int CNetLayerBufferPool::GetData(unsigned int id, void** outData, unsigned int* outSize, unsigned int* outAux, unsigned short* outNextId, int locked)
{
    union { unsigned int value; struct { unsigned char slot, page; }; } cur;
    cur.value = id;
    if (locked == 0) {
        Lock();
    }
    unsigned short* saved = outNextId;
    unsigned int page = (unsigned char)((unsigned short)cur.value >> 8);
    *saved = 0xffff;
    int result;
    if (pages[page] != 0) {
        result = pages[page]->GetSlot((unsigned char)cur.value, outData, outSize, outAux, (unsigned char*)&id);
        if ((unsigned char)id != 0xff) {
            *saved = MakeId(cur.page, (unsigned char)id);
            goto done;
        }
    } else {
        result = 0;
    }
    for (unsigned int i = page + 1; i < 0x100; i++) {
        if (pages[i] != 0) {
            unsigned char b = pages[i]->FindFirstUsedSlot();
            if (b != 0xff) {
                *saved = MakeId((unsigned char)i, b);
                goto done;
            }
        }
    }
    *saved = 0xffff;
done:
    if (locked == 0) {
        Unlock();
    }
    return result;
}
