#pragma once

#include <webgpu/webgpu_cpp.h>

class Buffer {

public:
  Buffer() = default;

  void Initialize(wgpu::Device device, const void *data, size_t size,
                  wgpu::BufferUsage usage);

  void Upload(wgpu::Queue queue, const void *data, size_t size);

  wgpu::Buffer Get() const { return mBuffer; }

private:
  wgpu::Buffer mBuffer;

  size_t mSize = 0;
};
