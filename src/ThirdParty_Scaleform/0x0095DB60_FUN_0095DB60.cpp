// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include <stddef.h>
#include "GFxResource.h"
#include "gfx/GTLTypes.h"
#include "gfx/GFxCharacterDef.h"
#include "gfx/GFxStyles.h"
// The game's shape layer is newer than include/gfx's (RTTI at 0x00B4CC2C: GFxMorphCharacterDef : GFxShapeCharacterDef :
// GFxShapeBaseCharacterDef : GFxCharacterDef : GFxResource), so its classes are declared here as the exe has them; the
// morph's own members and constructor are the SDK's.
class GFxMeshSet;
class GFxShapeWithStyles { public: char data[0x88]; GFxShapeWithStyles(unsigned int) throw(); };
class GFxShapeBaseCharacterDef : public GFxCharacterDef { public: GFxShapeBaseCharacterDef() {} };
class GFxShapeCharacterDef : public GFxShapeBaseCharacterDef { public: virtual void Display(GFxDisplayContext &context, GFxCharacter* inst, StackData stackData); virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const; virtual GRectF GetRectBoundsLocal() const; virtual UInt GetResourceTypeCode() const; GFxShapeWithStyles shape; GFxShapeCharacterDef() throw() : shape(0x1fe2) {} };
class GFxShapeBase { public: virtual ~GFxShapeBase() throw(); char data[0x2c]; GFxShapeBase() throw(); };
class GFxConstShapeNoStyles : public GFxShapeBase { public: int unk30; static void* operator new(size_t n) throw() { return GMemory::Alloc(n); } GFxConstShapeNoStyles() throw() : unk30(0) {} };
class GFxMorphCharacterDef : public GFxShapeCharacterDef { public: GFxMorphCharacterDef(); virtual void Display(GFxDisplayContext &context, GFxCharacter* inst, StackData stackData); virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const; virtual GRectF GetRectBoundsLocal() const; GFxConstShapeNoStyles* pShape1; GFxConstShapeNoStyles* pShape2; GTL::garray<GFxFillStyle> Shape1FillStyles; GTL::garray<GFxFillStyle> Shape2FillStyles; GTL::garray<GFxLineStyle> Shape1LineStyles; GTL::garray<GFxLineStyle> Shape2LineStyles; class Edge { public: Float Cx, Cy; Float Ax, Ay; }; class Path { public: UInt Fill0, Fill1, Line; Float Ax, Ay; GTL::garray<Edge> Edges; bool NewShape; }; GTL::garray<Path> Paths; Float LastRatio; GFxMeshSet* pMesh; };
// Initializes morph shape state and allocates its two endpoint shapes.
// FUNCTION: 0x0095DB60
GFxMorphCharacterDef::GFxMorphCharacterDef()
: LastRatio(-1.0f), pMesh(0)
{
 pShape1 = new GFxConstShapeNoStyles;
 pShape2 = new GFxConstShapeNoStyles;
}


