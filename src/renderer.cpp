#include "renderer.h"

#include <cstring>
#include <iostream>

static wgpu::VertexAttribute ToWGPUAttribute(

    const Attribute &attr

)

{

  return attr.GetVertexAttribute();
}

struct Vertex {
  float x;
  float y;
};

static Vertex triangle[] = {{0.0f, 0.5f}, {-0.5f, -0.5f}, {0.5f, -0.5f}};

static const char *WGSL_SHADER = R"(

struct VertexInput
{
    @location(0)
    position : vec2<f32>
};

@vertex
fn vertexMain(
    input : VertexInput
)
-> @builtin(position) vec4<f32>
{

    return vec4<f32>(
        input.position,
        0.0,
        1.0
    );

}

@fragment
fn fragmentMain()
-> @location(0) vec4<f32>
{

    return vec4<f32>(
        1.0,
        0.0,
        0.0,
        1.0
    );

}

)";

void Renderer::Initialize(wgpu::Device device, wgpu::Surface surface, int width,
                          int height) {

  mDevice = device;

  mQueue = mDevice.GetQueue();

  mSurface = surface;

  mWidth = width;

  mHeight = height;

  wgpu::SurfaceConfiguration config = {};

  config.device = mDevice;

  config.format = wgpu::TextureFormat::BGRA8Unorm;

  config.width = mWidth;

  config.height = mHeight;

  config.usage = wgpu::TextureUsage::RenderAttachment;

  mSurface.Configure(&config);

  WGPUStringView codeView = {};

  codeView.data = WGSL_SHADER;

  codeView.length = strlen(WGSL_SHADER);

  WGPUShaderSourceWGSL wgsl = {};

  wgsl.chain.sType = WGPUSType_ShaderSourceWGSL;

  wgsl.code = codeView;

  WGPUShaderModuleDescriptor shaderDesc = {};

  shaderDesc.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&wgsl);

  wgpu::ShaderModule shader = wgpu::ShaderModule::Acquire(
      wgpuDeviceCreateShaderModule(mDevice.Get(), &shaderDesc));

  if (!shader) {
    std::cerr << "shader failed\n";
    return;
  }

  CreateVertexBuffer();

  mPositionAttribute =
      Attribute(0, 0, sizeof(Vertex), wgpu::VertexFormat::Float32x2);

  mPositionAttribute.SetBuffer(&mVertexBuffer);

  wgpu::VertexAttribute gpuAttribute = ToWGPUAttribute(mPositionAttribute);

  wgpu::VertexBufferLayout vertexLayout = {};

  vertexLayout.arrayStride = mPositionAttribute.GetStride();

  vertexLayout.attributeCount = 1;

  vertexLayout.attributes = &gpuAttribute;

  wgpu::RenderPipelineDescriptor pipelineDesc = {};

  pipelineDesc.vertex.module = shader;

  pipelineDesc.vertex.entryPoint = "vertexMain";

  pipelineDesc.vertex.bufferCount = 1;

  pipelineDesc.vertex.buffers = &vertexLayout;

  wgpu::ColorTargetState colorTarget = {};

  colorTarget.format = wgpu::TextureFormat::BGRA8Unorm;

  wgpu::FragmentState fragment = {};

  fragment.module = shader;

  fragment.entryPoint = "fragmentMain";

  fragment.targetCount = 1;

  fragment.targets = &colorTarget;

  pipelineDesc.fragment = &fragment;

  mPipeline = mDevice.CreateRenderPipeline(&pipelineDesc);
}

void Renderer::CreateVertexBuffer() {

  mVertexBuffer.Initialize(mDevice, triangle, sizeof(triangle),
                           wgpu::BufferUsage::Vertex |
                               wgpu::BufferUsage::CopyDst);

  mVertexCount = 3;
}

void Renderer::RenderFrame() {

  wgpu::SurfaceTexture surfaceTexture = {};

  mSurface.GetCurrentTexture(&surfaceTexture);

  if (!surfaceTexture.texture) {
    return;
  }

  auto view = surfaceTexture.texture.CreateView();

  auto encoder = mDevice.CreateCommandEncoder();

  wgpu::RenderPassColorAttachment color = {};

  color.view = view;

  color.loadOp = wgpu::LoadOp::Clear;

  color.storeOp = wgpu::StoreOp::Store;

  color.clearValue = {0.1f, 0.1f, 0.1f, 1.0f};

  wgpu::RenderPassDescriptor passDesc = {};

  passDesc.colorAttachmentCount = 1;

  passDesc.colorAttachments = &color;

  auto pass = encoder.BeginRenderPass(&passDesc);

  pass.SetPipeline(mPipeline);

  mPositionAttribute.Bind(

      pass,

      0

  );

  pass.Draw(mVertexCount);

  pass.End();

  auto command = encoder.Finish();

  mQueue.Submit(1, &command);

#if !defined(__EMSCRIPTEN__)

  mSurface.Present();

#endif
}
