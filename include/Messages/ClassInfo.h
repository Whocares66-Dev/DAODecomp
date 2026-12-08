#pragma once
#include "NoWinClassMacros.h"

namespace Messages
{
struct ClassInfo
{
    int id;
    Messages::ClassInfo *parent;
};

// The one-time link of a class's static class info to its parent's: the object
// a class's StaticClassInfo() declares as a function-local static, so the
// compiler's own init guard (test/or on a flag word) wraps the store, and a
// parent's StaticClassInfo() inlined into a child brings its guard along
// (0x00401DB0 IGUISystem, 0x005D4A50 CClientExoApp, 0x004A9C40).
struct ClassInfoLink
{
    ClassInfoLink(ClassInfo *info, ClassInfo *parent)
    {
        info->parent = parent;
    }
};
} // namespace Messages

// The body of StaticClassInfo(), shared by both forms below. ParentInfo is the
// expression giving the parent's class info: Base::StaticClassInfo() of the
// direct base that has one.
#define DAO_CLASS_INFO_BODY(ParentInfo)                                                                                \
    static Messages::ClassInfoLink link(&s_classInfo, ParentInfo);                                                     \
    return &s_classInfo;

// In a class body: s_classInfo plus StaticClassInfo() defined inline (inlined
// into the children's).
#define DAO_DECLARE_CLASS_INFO(ParentInfo)                                                                             \
    static Messages::ClassInfo s_classInfo;                                                                            \
    static Messages::ClassInfo *StaticClassInfo()                                                                      \
    {                                                                                                                  \
        DAO_CLASS_INFO_BODY(ParentInfo)                                                                                \
    }

// As DAO_DECLARE_CLASS_INFO, with the compiler told to expand it where the
// parent's is itself expanded (the GUI scenes), and for the message classes:
// Messages::RegisterFactories 0x0078D1A0 expands the first 52 messages' links
// (two each) and calls GetType for the rest, but as plain inline functions our
// unit runs out of inline budget after 34 of them.
#define DAO_DECLARE_CLASS_INFO_FORCED(ParentInfo)                                                                      \
    static Messages::ClassInfo s_classInfo;                                                                            \
    static __forceinline Messages::ClassInfo *StaticClassInfo()                                                        \
    {                                                                                                                  \
        DAO_CLASS_INFO_BODY(ParentInfo)                                                                                \
    }

// For a parent whose class info is an out-of-line call (the GUI scenes call
// GUIScene's, 0x00619AF0): StaticClassInfo() with a plain guarded store, which
// needs no exception frame around the call.
#define DAO_DECLARE_CLASS_INFO_GUARDED(ParentInfo)                                                                     \
    static Messages::ClassInfo s_classInfo;                                                                            \
    static Messages::ClassInfo *StaticClassInfo()                                                                      \
    {                                                                                                                  \
        static int s_guard;                                                                                            \
        if ((s_guard & 1) == 0)                                                                                        \
        {                                                                                                              \
            s_guard |= 1;                                                                                              \
            s_classInfo.parent = ParentInfo;                                                                           \
        }                                                                                                              \
        return &s_classInfo;                                                                                           \
    }

// In a class body: StaticClassInfo() out of line (the class's GetClassInfo
// jumps to it); the definition is DAO_IMPLEMENT_CLASS_INFO in the class's
// source file.
#define DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()                                                                           \
    static Messages::ClassInfo s_classInfo;                                                                            \
    static Messages::ClassInfo *StaticClassInfo();
#define DAO_IMPLEMENT_CLASS_INFO(Class, ParentInfo)                                                                    \
    Messages::ClassInfo *Class::StaticClassInfo()                                                                      \
    {                                                                                                                  \
        DAO_CLASS_INFO_BODY(ParentInfo)                                                                                \
    }
