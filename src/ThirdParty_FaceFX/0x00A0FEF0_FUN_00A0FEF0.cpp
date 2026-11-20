namespace OC3Ent { namespace Face {
class FxObject { public: virtual ~FxObject(); FxObject(); };
class FxRefObject : public FxObject { public: int FxUseAllocator; FxRefObject(); };
class FxString { public: char* data; unsigned size; FxString(const char*, unsigned); ~FxString(); };
class FxRefString : public FxRefObject { public: FxString unk08; FxRefString(const char*); };
} }
// FUNCTION: 0x00A0FEF0
OC3Ent::Face::FxRefString::FxRefString(const char* str) : FxRefObject(), unk08(str, (unsigned)-1) {}
