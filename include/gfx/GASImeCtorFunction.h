#ifndef INC_GASIMECTORFUNCTION_H
#define INC_GASIMECTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

// GASImeCtorFunction (ActionScript's System.IME): RTTI bases GASCFunctionObject
// -> GASFunctionObject -> GASObject. Size 0x34 (alloc at 0x009CB17C,
// constructor 0x009CAB10: base ctor 0x00981920, vftable 0x00B54A8C at +0 and
// 0x00B54A2C at +0x10, then the native table install); no members of its own.
//
// vftable 0x00B54A8C has 15 slots, one more than GASCFunctionObject's 14. Slot
// 14 is real: the word after it (0x00B54AC8) holds 0x00B8CB50, a
// complete-object locator (RTTI) pointer, which starts the next class's vftable
// block (0x00B54ACC); and slots 0..13 are GASCFunctionObject's, with slot 12
// (0x009BD510) unchanged. Slot 14 is 0x009BD510 as well (xor eax,eax; ret 4:
// one argument, returns 0).
class GASImeCtorFunction : public GASCFunctionObject
{
  public:
    GASImeCtorFunction(GASStringContext *psc); // 0x009CAB10

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009CB160

    virtual void *vf14_009BD510(void *arg); // slot 14, 0x009BD510

    // Natives from the library:
    static void getConversionMode(const GASFnCall &fn);    // 0x009CAC90
    static void setCompositionString(const GASFnCall &fn); // 0x009CAD40
    static void setConversionMode(const GASFnCall &fn);    // 0x009CADE0
    static void setEnabled(const GASFnCall &fn);           // 0x009CAE90
    static void getEnabled(const GASFnCall &fn);           // 0x009CAF10

    static const GASNameFunction StaticFunctionTable[]; // 0x00B549F0
    static const GASNameNumber ConversionModes[];       // 0x00B549A8
};

typedef char GASImeCtorFunction_size_check[sizeof(GASImeCtorFunction) == 0x34 ? 1 : -1];

#endif
