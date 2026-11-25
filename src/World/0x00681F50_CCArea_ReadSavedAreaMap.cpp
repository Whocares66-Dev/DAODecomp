#include "CCArea.h"
#include "Gff4/BlockRef.h"

// out of line in the exe (0x005801D0)
template<> void std::vector<unsigned char>::push_back(const unsigned char& value);

// Core::VectorReserveIfLarger<unsigned char> 0x006807B0: thiscall on the array, the count pushed (the library's name;
// ECDynArray::ReserveIfAboveSize's shape). No header declares it under that name yet.
struct Core {
    template<class T> void VectorReserveIfLarger(unsigned int count);
};

// FUNCTION: 0x00681F50
ECBase::ECDynArray<unsigned char> __stdcall CCArea::ReadSavedAreaMap(Gff4::BlockRef saved)
{
    ECBase::ECDynArray<unsigned char> result(0);
    if (saved.block && saved.HasField(0x3e90)) {
        Gff4::BlockRef list;
        saved.GetStructFieldRef(&list, 0x3e90);
        if (list.block) {
            unsigned int size = list.GetListCount();
            ((Core*)&result)->VectorReserveIfLarger<unsigned char>(size);
            for (unsigned int i = 0; i < size; ++i) {
                unsigned char value = list.GetListElementByte(i);
                result.push_back(value);
            }
        }
    }
    return result;
}
