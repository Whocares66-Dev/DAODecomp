struct EightByteElement;

class Core {
public:
    template<class T> void GetVectorRange(void** begin, void*** self);
};

namespace GraphicsStructures {
class Object {
public:
    void ResetClipKeyCursors(void* clipEntry);
private:
    int pad0[0x18c / 4];
    Core rangeCore;
    int pad1[(0x1d8 - 0x190) / 4];
    int exportFirst;
    int exportLast;
};
}

// FUNCTION: 0x00549580
void GraphicsStructures::Object::ResetClipKeyCursors(void* clipEntry)
{
    unsigned short uVar2 = *(unsigned short*)((char*)clipEntry + 0x2c);
    if (uVar2 != 0xffff) {
        int iVar5;
        if (exportFirst == 0) {
            iVar5 = 0;
        } else {
            iVar5 = (exportLast - exportFirst) / 0x30;
        }
        Object* self;
        rangeCore.GetVectorRange<EightByteElement>(&clipEntry, (void***)&self);
        char* p = (char*)clipEntry + uVar2 * 8;
        char* end = p + iVar5 * 8;
        for (; p < end; p += 8) {
            *(unsigned short*)(p + 4) = 0;
        }
    }
}
