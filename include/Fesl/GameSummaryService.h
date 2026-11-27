#pragma once

namespace Fesl {

// Record walked at a 0x28-byte stride by the AddGameSummary callback.
struct GameSummaryData {
    char key[32];
    const unsigned char* content;
    unsigned size;
};

struct GameSummaryField {
    const char* key;
    const char* value;
};

typedef char GameSummaryData_size[sizeof(GameSummaryData) == 0x28 ? 1 : -1];
typedef char GameSummaryField_size[sizeof(GameSummaryField) == 8 ? 1 : -1];

} // namespace Fesl
