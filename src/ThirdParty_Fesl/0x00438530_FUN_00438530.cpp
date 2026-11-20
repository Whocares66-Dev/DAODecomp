namespace Fesl { class FeslDate { public: virtual ~FeslDate() {} }; }
class FeslDateData { public: void FUN_0041cec0(void*, int); };
class FeslDate { public: FeslDate* next; int pad4; FeslDateData data; ~FeslDate(); };
// Removes each linked node and releases its storage.
// FUNCTION: 0x00438530
FeslDate::~FeslDate() {
    FeslDate* node = next;
    if (node != this) {
        do {
            FeslDate* old = node;
            node = node->next;
            ((Fesl::FeslDate*)((char*)old + 8))->Fesl::FeslDate::~FeslDate();
            data.FUN_0041cec0(old, 0x14);
        } while (node != this);
    }
}
