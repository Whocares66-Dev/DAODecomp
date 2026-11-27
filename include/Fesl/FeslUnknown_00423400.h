#pragma once

namespace Fesl {
class FeslUnknown_0041F960;

// Indexes the stats.%d fields of a tag buffer.
class FeslUnknown_00423400 {
public:
    struct Stat {
        char key[0x40];
        float value;
        char text[0x100];
    };

    bool FUN_00423400(unsigned index, Stat* out); // 0x00423400

private:
    FeslUnknown_0041F960* owner;
    unsigned count;
};

} // namespace Fesl
