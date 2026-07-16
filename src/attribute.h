#pragma once

#include "buffer.h"
#include <webgpu/webgpu_cpp.h>

class Attribute {

public:
  Attribute() = default;

  Attribute(uint32_t location, uint64_t offset, uint64_t stride,
            wgpu::VertexFormat format);

  void SetBuffer(Buffer *buffer);

  void Bind(wgpu::RenderPassEncoder &pass, uint32_t slot);

  wgpu::VertexAttribute GetVertexAttribute() const;

  uint32_t GetLocation() const;

  uint64_t GetStride() const;

private:
  Buffer *mBuffer = nullptr;

  uint32_t mLocation = 0;

  uint64_t mOffset = 0;

  uint64_t mStride = 0;

  wgpu::VertexFormat mFormat;
};
