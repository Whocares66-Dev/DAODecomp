#include "MessageRegistryRows.h"

// FUNCTION: 0x004D9170
MessageRegistry::MessageRegistry()
{
    rows().Rows::Rows(0);
    nextClassId = 0;
    blocks = 0;
    cap = 0;
    head = 0;
    count = 0;
}

MessageRegistry::~MessageRegistry()
{
    rows().~Rows();
}
