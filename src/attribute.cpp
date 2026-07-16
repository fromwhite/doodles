#include "attribute.h"

Attribute::Attribute(uint32_t location, uint64_t offset, uint64_t stride,
                     wgpu::VertexFormat format) {

  mLocation = location;

  mOffset = offset;

  mStride = stride;

  mFormat = format;
}

void Attribute::SetBuffer(Buffer *buffer) { mBuffer = buffer; }

void Attribute::Bind(wgpu::RenderPassEncoder &pass, uint32_t slot) {

  if (!mBuffer)
    return;

  pass.SetVertexBuffer(slot, mBuffer->Get());
}

wgpu::VertexAttribute Attribute::GetVertexAttribute() const {

  wgpu::VertexAttribute attr = {};

  attr.shaderLocation = mLocation;

  attr.offset = mOffset;

  attr.format = mFormat;

  return attr;
}

uint32_t Attribute::GetLocation() const { return mLocation; }

uint64_t Attribute::GetStride() const { return mStride; }
