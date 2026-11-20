namespace OC3Ent { namespace Face {
class FxObject {
public:
    virtual ~FxObject();
};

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

class FxPhonemeMap : public FxObject {
public:
    FxRecordArray records;
    FxNameArray names;
    virtual ~FxPhonemeMap();
};
} }

// FUNCTION: 0x00A17730
OC3Ent::Face::FxPhonemeMap::~FxPhonemeMap() {
}
