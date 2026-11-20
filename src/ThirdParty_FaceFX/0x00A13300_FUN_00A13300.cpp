#include <new>
namespace OC3Ent { namespace Face {
class FxFaceGraphNodeUserProperty {
public:
    FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty&);
};
}}
// Constructs a property in the supplied storage when it is non-null.
// FUNCTION: 0x00A13300
void FUN_00A13EB0_(OC3Ent::Face::FxFaceGraphNodeUserProperty* p, const OC3Ent::Face::FxFaceGraphNodeUserProperty& value)
{
    new (p) OC3Ent::Face::FxFaceGraphNodeUserProperty(value);
}

