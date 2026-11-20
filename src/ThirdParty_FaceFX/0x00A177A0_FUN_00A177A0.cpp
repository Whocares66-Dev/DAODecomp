namespace OC3Ent { namespace Face {
void cleanup(); struct Cleanup { int x; Cleanup() : x(0) {} ~Cleanup() { if (x) cleanup(); } };
class FxUseAllocator {};
class FxObject : public FxUseAllocator {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual ~FxObject(); FxObject();
};
struct FxArray { int a,b,c; FxArray():a(0),b(0),c(0) {} ~FxArray(); };
class FxPhonemeMap : public FxObject {
public:
 virtual ~FxPhonemeMap(); FxArray unk4; FxArray unk10; FxPhonemeMap();
};
// Initializes the phoneme map's two empty arrays.
// FUNCTION: 0x00A177A0
FxPhonemeMap::FxPhonemeMap() { Cleanup cleanup; }
}}




