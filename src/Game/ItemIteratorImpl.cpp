#include "../../include/ItemIteratorImpl.h"

// Emit the inline destructor and its vftable for standalone verification.
// FUNCTION: 0x00764220 ItemIteratorImpl::~ItemIteratorImpl
void VerifyItemIteratorImplDestructor(ItemIteratorImpl* iterator)
{
    iterator->ItemIteratorImpl::~ItemIteratorImpl();
}
