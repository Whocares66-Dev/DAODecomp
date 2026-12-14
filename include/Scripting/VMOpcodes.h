#pragma once

// Dragon Age: Origins NWScript Virtual Machine opcodes, aux codes, stack/array types,
// and VM error codes (cross-referenced with xoreos nwscript/ncsfile.cpp, NWNXLib VirtualMachine.hpp,
// and DAO script.ldf).
namespace Scripting
{
namespace VMOpcode
{
enum Enum
{
    Invalid = 0x00,
    CopyDownSP = 0x01,     // CPDOWNSP
    ReserveSpace = 0x02,   // RSADD
    CopyTopSP = 0x03,      // CPTOPSP
    Const = 0x04,          // CONST
    Action = 0x05,         // ACTION
    LogAnd = 0x06,         // LOGANDII
    LogOr = 0x07,          // LOGORII
    BitOr = 0x08,          // INCORII
    BitXor = 0x09,         // EXCORII
    BitAnd = 0x0A,         // BOOLANDII
    Equal = 0x0B,          // EQUAL
    NotEqual = 0x0C,       // NEQUAL
    GreaterEqual = 0x0D,   // GEQ
    Greater = 0x0E,        // GT
    Less = 0x0F,           // LT
    LessEqual = 0x10,      // LEQ
    ShiftLeft = 0x11,      // SHLEFTII
    ShiftRight = 0x12,     // SHRIGHTII (exe rounds negative values toward zero: neg; sar; neg at 0x00A312BB)
    UShiftRight = 0x13,    // USHRIGHTII (exe uses signed arithmetic sar edx,cl at 0x00A3131C, not logical shr)
    Add = 0x14,            // ADD
    Sub = 0x15,            // SUB
    Mul = 0x16,            // MUL
    Div = 0x17,            // DIV
    Mod = 0x18,            // MODII
    Neg = 0x19,            // NEG
    BitNot = 0x1A,         // COMPII
    MoveSP = 0x1B,         // MOVSP
    StoreStateAll = 0x1C,  // STORESTATEALL
    Jump = 0x1D,           // JMP
    CallSub = 0x1E,        // JSR
    JumpZero = 0x1F,       // JZ
    Return = 0x20,         // RETN
    Destruct = 0x21,       // DESTRUCT
    LogNot = 0x22,         // NOTI
    DecSP = 0x23,          // DECISP
    IncSP = 0x24,          // INCISP
    JumpNonZero = 0x25,    // JNZ
    CopyDownBP = 0x26,     // CPDOWNBP
    CopyTopBP = 0x27,      // CPTOPBP
    DecBP = 0x28,          // DECIBP
    IncBP = 0x29,          // INCIBP
    SaveBP = 0x2A,         // SAVEBP
    RestoreBP = 0x2B,      // RESTOREBP
    StoreState = 0x2C,     // STORESTATE
    Nop = 0x2D,            // NOP
    WaitFor = 0x2E,        // DAO coroutine wait-for (seconds)
    WaitUntil = 0x2F,      // DAO coroutine wait-until (delay)
    WriteArray = 0x30,     // DAO array write (SP-relative)
    WriteArrayBP = 0x31,   // DAO array write (BP-relative)
    ReadArray = 0x32,      // DAO array read (SP-relative)
    ReadArrayBP = 0x33,    // DAO array read (BP-relative)
    StoreStateAll2 = 0x34, // DAO duplicate of StoreStateAll
    Stop = 0x35,           // DAO halt / return Success
    SetWaitTimeout = 0x36, // DAO set wait-until timeout in ms (preserves top int)
    GetRef = 0x37,         // DAO reference (not handled in RunScriptChunk)
    GetRefArray = 0x39,    // DAO array reference (not handled in RunScriptChunk)
};
} // namespace VMOpcode

// Operand types of the arithmetic, logical and comparison opcodes (the byte after the opcode).
namespace VMAuxCode
{
enum Enum
{
    IntInt = 0x20,          // II
    FloatFloat = 0x21,      // FF
    ObjectObject = 0x22,    // OO
    StringString = 0x23,    // SS
    StructStruct = 0x24,    // TT (the structure size follows)
    IntFloat = 0x25,        // IF
    FloatInt = 0x26,        // FI
    EngineStructure = 0x30, // + n, 0x30..0x39
    VectorVector = 0x3A,    // VV
    VectorFloat = 0x3B,     // VF
    FloatVector = 0x3C,     // FV
};
} // namespace VMAuxCode

namespace VMError
{
enum Enum
{
    Success = 0,
    TooManyInstructions = -632,
    TooManyLevelsOfRecursion = -633,
    FileNotOpened = -634,
    FileNotCompiledSuccessfully = -635,
    InvalidAuxCode = -636,
    NullVirtualMachineNode = -637,
    StackOverflow = -638,
    StackUnderflow = -639,
    InvalidOpCode = -640,
    InvalidExtraDataOnOpCode = -641,
    InvalidCommand = -642,
    FakeShortcutLogicalOperation = -643,
    DivideByZero = -644,
    FakeAbortScript = -645,
    IPOutOfCodeSegment = -646,
    CommandImplementerNotSet = -647,
    UnknownTypeOnRunTimeStack = -648,
    ArrayAccessFailed = -649,
};
} // namespace VMError

// Script value type tags. Verified against ScriptArray::ElementType 0x00A2D010, which maps each
// array tag to its element tag (0x40->3, 0x41->4, 0x42->5, 0x43->6, 0x44->0x60, 0x50+n->0x10+n).
// Engine structure order is script.ldf's ENGINE_STRUCTURE_0..5.
namespace ScriptType
{
enum Enum
{
    Int = 0x03,
    Float = 0x04,
    String = 0x05,
    Object = 0x06,
    Resource = 0x60,

    EngineStructure = 0x10, // + n, n = script.ldf ENGINE_STRUCTURE_n
    Event = EngineStructure + 0,
    Location = EngineStructure + 1,
    Command = EngineStructure + 2,
    Effect = EngineStructure + 3,
    ItemProperty = EngineStructure + 4,
    Player = EngineStructure + 5,

    // Array tags (ScriptArray::kInt..kStructure)
    IntArray = 0x40,
    FloatArray = 0x41,
    StringArray = 0x42,
    ObjectArray = 0x43,
    ResourceArray = 0x44,
    EngineStructureArray = 0x50, // + n, 0x50..0x59
};
} // namespace ScriptType
} // namespace Scripting
