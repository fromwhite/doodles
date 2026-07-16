#if !defined(__EMSCRIPTEN__) && !defined(__APPLE_TARGET_EMBEDDED__)

#define GLFW_EXPOSE_NATIVE_COCOA

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <objc/message.h>
#include <objc/runtime.h>

#include <dawn/dawn_proc.h>
#include <dawn/native/DawnNative.h>

#include <iostream>
#include <memory>
#include <vector>

#include "renderer.h"

void *CreateMetalLayerForNSWindow(void *nsWindow) {

  id contentView = ((id (*)(id, SEL))objc_msgSend)(
      (id)nsWindow, sel_registerName("contentView"));

  id metalLayer = ((id (*)(Class, SEL))objc_msgSend)(
      objc_getClass("CAMetalLayer"), sel_registerName("layer"));

  ((void (*)(id, SEL, id))objc_msgSend)(
      contentView, sel_registerName("setLayer:"), metalLayer);

  ((void (*)(id, SEL, bool))objc_msgSend)(
      contentView, sel_registerName("setWantsLayer:"), true);

  return (void *)metalLayer;
}

int main() {

  if (!glfwInit())
    return -1;

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

  GLFWwindow *window =
      glfwCreateWindow(800, 600, "Doodles Dawn", nullptr, nullptr);

  if (!window)
    return -1;

  id cocoaWindow = glfwGetCocoaWindow(window);

  void *metalLayer = CreateMetalLayerForNSWindow(cocoaWindow);

  dawnProcSetProcs(&dawn::native::GetProcs());

  auto instance = std::make_unique<dawn::native::Instance>();

  wgpu::Instance wgpuInstance(instance->Get());

  static auto keepAlive = std::move(instance);

  wgpu::SurfaceDescriptor surfaceDesc = {};

  wgpu::SurfaceSourceMetalLayer metalSource = {};

  metalSource.layer = metalLayer;

  surfaceDesc.nextInChain = &metalSource;

  wgpu::Surface surface = wgpuInstance.CreateSurface(&surfaceDesc);

  wgpu::RequestAdapterOptions options = {};

  options.powerPreference = wgpu::PowerPreference::HighPerformance;

  auto adapters = keepAlive->EnumerateAdapters(&options);

  if (adapters.empty()) {
    std::cerr << "No adapter\n";

    return -1;
  }

  wgpu::DeviceDescriptor deviceDesc = {};

  wgpu::Device device =
      wgpu::Device::Acquire(adapters[0].CreateDevice(&deviceDesc));

  int width;
  int height;

  glfwGetFramebufferSize(window, &width, &height);

  Renderer renderer;

  renderer.Initialize(device, surface, width, height);

  while (!glfwWindowShouldClose(window)) {

    glfwPollEvents();

    renderer.RenderFrame();
  }

  glfwDestroyWindow(window);

  glfwTerminate();

  return 0;
}

#endif
