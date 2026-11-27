#include "OC3Ent/Face/FxPhonemeMap.h"
#include "OC3Ent/Face/FxObject.h"
namespace OC3Ent { namespace Face {

struct FxRecordArray {
    int data;
    int size;
    int capacity;
    ~FxRecordArray();
};

struct FxNameArray {
    int data;
    int size;
    int capacity;
    ~FxNameArray();
};

} }

// FUNCTION: 0x00A17730
OC3Ent::Face::FxPhonemeMap::~FxPhonemeMap() {
}
