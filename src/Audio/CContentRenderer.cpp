#include "EclipsePrivate/CContentRenderer.h"

// From
// src/Audio/0x005BDCE0_EclipsePrivate_CContentRenderer_CContentRenderer.cpp
// FUNCTION: 0x005BDCE0
EclipsePrivate::CContentRenderer::~CContentRenderer() {}

// From
// src/Audio/0x005BDD00_EclipsePrivate_CContentRenderer_SetListenerPosition.cpp
// FUNCTION: 0x005BDD00
void EclipsePrivate::CContentRenderer::SetListenerPosition(
    const float *position) {
  __m128 v = _mm_load_ps(position);
  _mm_store_ps((float *)&this->listenerPosition, v);
}

// From
// src/Audio/0x005BDD20_EclipsePrivate_CContentRenderer_SetListenerOrientation.cpp
// FUNCTION: 0x005BDD20
void EclipsePrivate::CContentRenderer::SetListenerOrientation(
    const float *forward, const float *up) {
  *(__m128 *)&this->listenerUp = *(const __m128 *)up;
  *(__m128 *)&this->listenerForward = *(const __m128 *)forward;
}
