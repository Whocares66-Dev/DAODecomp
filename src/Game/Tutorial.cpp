#include "Tutorial.h"
#include "LocString.h"

// FUNCTION: 0x00693390
Tutorial::Tutorial(void *title, void *text, void *codexResRef)
    : attr58(*static_cast<const LocString *>(title)), attr8c(*static_cast<const LocString *>(text)),
      attrC0(*static_cast<const ECBase::ECString *>(codexResRef))
{
    AddNamedMember(L"Title", &attr58);
    AddNamedMember(L"Text", &attr8c);
    AddNamedMember(L"CodexResRef", &attrC0);
}

// FUNCTION: 0x00693590 Tutorial::~Tutorial
void EmitTutorialDestructor(Tutorial *object)
{
    object->Tutorial::~Tutorial();
}
