#include "buffer.h"

void Buffer::Initialize(wgpu::Device device, const void *data, size_t size,
                        wgpu::BufferUsage usage) {

  mSize = size;

  wgpu::BufferDescriptor desc = {};

  desc.size = size;

  desc.usage = usage;

  mBuffer = device.CreateBuffer(&desc);

  if (data) {
    device.GetQueue().WriteBuffer(mBuffer, 0, data, size);
  }
}

void Buffer::Upload(wgpu::Queue queue, const void *data, size_t size) {

  queue.WriteBuffer(mBuffer, 0, data, size);
}
