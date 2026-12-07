# Known hack sites (unmarked, tracked here until removed)

- `src/GUI/ScaleformRenderer.cpp`, `Renderer::ScaleformRenderer::ApplyFillTexture` (0x00A20020): the
  `texgenX[stage]` argument of the first `SetShaderParameterData` call is read through a
  `static_cast<D3DDriver::ShaderParameter *const volatile &>`. Without the volatile reference the compiler
  hoists the argument loads above the float stores (60 bytes differ). Remove it once the function matches
  without it.
