#include "DeathblowParams.h"
#include "dao_vc8_intrin.h"

// FUNCTION: 0x00742D60
DeathblowParams::DeathblowParams()
{
    distanceOffset = 0.0f;
    reserved18 = 0.0f;
    partnerId = -1;
    isInitiator = 0;
    _ReadWriteBarrier();
    tableId = 0;
    _ReadWriteBarrier();
    rowId = 0;
    _ReadWriteBarrier();
    reserved10 = 0;
    _ReadWriteBarrier();
    reserved20 = 0.0f;
    _ReadWriteBarrier();
    reserved24 = 0.0f;
    _ReadWriteBarrier();
    reserved28 = 0.0f;
    _ReadWriteBarrier();
    reserved30 = 0;
    _ReadWriteBarrier();
    blendTime = 0.0f;
    _ReadWriteBarrier();
    reserved31 = 0;
    _ReadWriteBarrier();
    reserved34 = 0;
}
