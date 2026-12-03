#pragma once

// Standard member table read by GFxASCharacter and its registration routine.
struct Record
{
    const char *text;
    int value;
    bool flag;
};
extern Record g_gfxStandardMemberTable[];
