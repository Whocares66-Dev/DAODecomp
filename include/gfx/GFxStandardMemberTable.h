#pragma once

// Standard member table read by GFxASCharacter and its registration routine.
struct Record
{
    const char *text;
    char value;
    char pad[3];
    bool flag;
};
extern Record DAT_00C19850[];
