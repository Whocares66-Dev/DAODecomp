#pragma once

class ScriptDebugger;

// Passed by ScriptDebugger::ResumeExecution to CVirtualMachine::RunScriptChunk.
struct ResumeRecord
{
    __forceinline ResumeRecord() : flag(0), mode(0), unk08(0), unk0C(-1), dbg(0)
    {
    }
    int flag;
    unsigned int mode;
    int unk08;
    int unk0C;
    ScriptDebugger *dbg;
};
