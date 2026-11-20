#include <new>
namespace OC3Ent { namespace Face {
class FxFaceGraphNodeLink {
public:
    FxFaceGraphNodeLink(const FxFaceGraphNodeLink&);
};
}}
#define FUN_00A13E60 FUN_00A13E60_impl
// Constructs a node link in the supplied storage when it is non-null.
// FUNCTION: 0x00A13E60
void FUN_00A13E60(OC3Ent::Face::FxFaceGraphNodeLink* p, const OC3Ent::Face::FxFaceGraphNodeLink& other)
{
    new (p) OC3Ent::Face::FxFaceGraphNodeLink(other);
}

