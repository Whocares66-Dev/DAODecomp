namespace OC3Ent { namespace Face {
class FxObject { public: virtual ~FxObject(); FxObject(); };
class FxRefObject : public FxObject { public: int FxUseAllocator; FxRefObject(); };
void FxFree(void*, unsigned);
class FxString { public: char* data; unsigned size; __forceinline FxString() : data(0), size(0) { if (size) FxFree(data, size); } ~FxString(); };
class FxRefString : public FxRefObject { public: FxString unk08; int unk10; FxRefString(); };
} }
// Initializes an empty reference string.
// FUNCTION: 0x00A0FEA0
OC3Ent::Face::FxRefString::FxRefString() : FxRefObject(), unk08(), unk10(0) {}

