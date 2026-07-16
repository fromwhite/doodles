#include <emscripten/bind.h>

#include "../src/renderer.h"
#include <webgpu/webgpu.h>
#include <webgpu/webgpu_cpp.h>

class WebFFI {

public:
  WebFFI() = default;

  void InitializeRenderer(int width, int height) {

    mWidth = width;
    mHeight = height;

    mInstance = wgpu::CreateInstance();

    if (!mInstance) {
      return;
    }

    wgpu::EmscriptenSurfaceSourceCanvasHTMLSelector canvasSource(
        {.nextInChain = nullptr, .selector = "#canvas"});

    wgpu::SurfaceDescriptor surfaceDesc = {};

    surfaceDesc.nextInChain = &canvasSource;

    mSurface = mInstance.CreateSurface(&surfaceDesc);

    if (!mSurface) {
      return;
    }

    WGPUDevice rawDevice = emscripten_webgpu_get_device();

    if (!rawDevice) {
      return;
    }

    wgpu::Device device = wgpu::Device::Acquire(rawDevice);

    mRenderer.Initialize(device, mSurface, width, height);
  }

  void Render() { mRenderer.RenderFrame(); }

private:
  Renderer mRenderer;

  wgpu::Instance mInstance;

  wgpu::Surface mSurface;

  int mWidth = 0;

  int mHeight = 0;
};

EMSCRIPTEN_BINDINGS(doodles_web) {

  emscripten::class_<WebFFI>("WebFFI")

      .constructor<>()

      .function("initializeRenderer", &WebFFI::InitializeRenderer)

      .function("render", &WebFFI::Render);
}
