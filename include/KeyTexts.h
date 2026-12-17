#pragma once
#include "LocString.h"
#include "Map.h"

// The four key text tables. Every unit that includes this header has its own
// copies, built by Map<int, LocString>::Map (0x00411280) and destroyed by
// Map<int, LocString>::~Map (0x00411340); only InputWord.cpp reads them.
static Map<int, LocString> g_keyboardKeyTexts((LocString()));
static Map<int, LocString> g_mouseKeyTexts((LocString()));
static Map<int, LocString> g_axisTexts((LocString()));
static Map<int, LocString> g_triggerTexts((LocString()));
