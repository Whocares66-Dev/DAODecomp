namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    void* At(unsigned int index);
    unsigned char VectorContains(unsigned int* value);
};
}

namespace GraphicsStructures {
class ObjectNodeLight {
public:
    char pad0[0x168];
    int roomIdMember;
    char pad1[0x188 - 0x16c];
    void* room;
    bool PassesRoomTest(int roomId);
};

// FUNCTION: 0x0053D210
bool ObjectNodeLight::PassesRoomTest(int roomId)
{
    void* pvVar1;
    if (roomId != -1) {
        pvVar1 = room;
        if (pvVar1 != 0) {
            if (roomId == roomIdMember)
                return true;
            ECBase::ECDynArray<unsigned int>* list = (ECBase::ECDynArray<unsigned int>*)((char*)pvVar1 + 0xc0);
            if ((int)list->first == 0)
                return false;
            int count = ((int)list->last - (int)list->first) >> 2;
            if (count == 0)
                return false;
            if (count == 1) {
                if (*(int*)list->At(0) == -1)
                    return true;
            }
            bool contains = list->VectorContains((unsigned int*)&roomId);
            return contains;
        }
    }
    return true;
}
}
