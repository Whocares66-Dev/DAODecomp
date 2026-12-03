#pragma once

#include "ECBase/ECString.h"
#include "WStringMap.h"
#include "Map.h"

// 0x88 bytes. Two inputs-by-id sets and two text sets, each the engine's keyed
// map with a flag value.
class InputModeGroup
{
  public:
    // The library names the text set InputModeGroup::TextSet (its constructor
    // 0x0088F9A0, copy constructor 0x0088F930 and Insert 0x0088F5A0): it is
    // WStringMap<unsigned char>.
    typedef WStringMap<unsigned char> TextSet;
    typedef Map<int, bool> InputSet;

    union {
        unsigned char barUnlistedText; // +0x00
        unsigned char unk0;            // legacy alias used by GuiFSCommand.cpp
    };
    union {
        unsigned char barUnlistedInputs; // +0x01
        unsigned char unk1;              // legacy alias used by GuiFSCommand.cpp
    };
    InputSet p1;         // +0x04
    InputSet p2;         // +0x18
    bool allowAllText;   // +0x2c
    TextSet allowedText; // +0x30
    TextSet barredText;  // +0x5c; total size 0x88

    void SetAllowAllText(bool);
    bool AllowsInput(unsigned int *);
    int BarsInput(unsigned int *);
    int AllowsText(const ECBase::ECString &);
    int BarsText(const ECBase::ECString &);
    void AllowInput(const unsigned int &); // 0x0088F750
    void BarInput(const unsigned int &);   // 0x0088F7B0
    void Allow(const ECBase::ECString &);
    void Bar(const ECBase::ECString &);
    InputModeGroup &operator=(const InputModeGroup &);
    InputModeGroup(const InputModeGroup &);
    InputModeGroup();
    ~InputModeGroup();
};
typedef char InputModeGroup_size_must_be_0x88[sizeof(InputModeGroup) == 0x88 ? 1 : -1];
