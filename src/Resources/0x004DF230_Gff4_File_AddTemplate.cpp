#include "Gff4/File.h"

// FUNCTION: 0x004DF230
int Gff4::File::AddTemplate(void* templateByValue)
{
    // the built template is the call's temporary: its address is the returned pointer
    return AddBuiltTemplate(&static_cast<const Template&>(BuildTemplate(*(const Template*)templateByValue)));
}
