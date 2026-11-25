#include <memory>
#include <vector>
#include "GameModeController.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00641220
void GameModeController::InsertRequest(const Gff4::StructReader& value, unsigned index)
{
    std::vector<Gff4::StructReader>* requests = (std::vector<Gff4::StructReader>*)this;
    if (index < requests->size()) {
        std::vector<Gff4::StructReader>::iterator where = requests->begin() + index;
        requests->insert(where, value);
    }
    else
        requests->push_back(value);
}

