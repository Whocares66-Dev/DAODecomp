struct FxTicker { FxTicker* FUN_00A0E350(int); FxTicker* FUN_00A0E3C0(int); };
FxTicker* FUN_00A09630(FxTicker*, void*);
namespace OC3Ent { namespace Face {
class FxFaceGraphNodeUserProperty;
// The callees serialize three-word FxArray storage. The first array's
// 20-byte element class is unresolved; void preserves that uncertainty.
template<class T> struct FxArray {
    T* data;
    unsigned capacity, size;
    FxTicker* FUN_00A1AE20(FxTicker*);
    FxTicker* FUN_00A14500(FxTicker*);
};
} }
// Serializes scalar fields and two embedded arrays through a ticker.
// FUNCTION: 0x00A1B870
FxTicker* FUN_00A1B870(FxTicker* stream, int* data) {
    int first = data[0];
    int last = data[9];
    ((OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>*)(data + 15))->FUN_00A14500(
      ((OC3Ent::Face::FxArray<void>*)(data + 12))->FUN_00A1AE20(
      FUN_00A09630(stream->FUN_00A0E350((int)&first), data+1)->FUN_00A0E3C0((int)(data+2))->FUN_00A0E3C0((int)(data+3))->FUN_00A0E3C0((int)(data+4))->FUN_00A0E3C0((int)(data+5))->FUN_00A0E350((int)&last)));
    data[0] = first;
    data[9] = last;
    return stream;
}
