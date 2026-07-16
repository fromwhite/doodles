#pragma once

#include "attribute.h"
#include "buffer.h"
#include <webgpu/webgpu_cpp.h>

class Renderer {

public:
  Renderer() = default;

  void Initialize(wgpu::Device device, wgpu::Surface surface, int width,
                  int height);

  void RenderFrame();

private:
  void CreateVertexBuffer();

private:
  wgpu::Device mDevice;

  wgpu::Queue mQueue;

  wgpu::Surface mSurface;

  wgpu::RenderPipeline mPipeline;

  uint32_t mVertexCount = 0;

  int mWidth = 0;

  int mHeight = 0;

  Attribute mPositionAttribute;

  Buffer mVertexBuffer;
};
