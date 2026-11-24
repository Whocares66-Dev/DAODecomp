#include "Gff4/FlatFile.h"

// FUNCTION: 0x0056F0D0
int Gff4::FlatFile::AddAlignedTemplate(const Template* def)
{
    // the aligned copy is the call's temporary: its address is the returned pointer, and it dies after the add
    return AddSortedTemplate(&(const Template&)MakeAlignedStruct(*def));
}
