#if defined(__APPLE__) && defined(__has_include)
#if __has_include(<UIKit/UIKit.h>)

#include "../src/renderer.h"
#import <QuartzCore/CAMetalLayer.h>
#import <UIKit/UIKit.h>
#include <dawn/dawn_proc.h>
#include <dawn/native/DawnNative.h>
#include <webgpu/webgpu_cpp.h>

@interface DoodlesIOSRenderer : NSObject {
  std::unique_ptr<dawn::native::Instance> _instance;
  std::unique_ptr<Renderer> _rendererImpl;
}

- (instancetype)initAndBindToView:(UIView *)uiView
                            width:(int)width
                           height:(int)height;
- (void)drawTick;

@end

@implementation DoodlesIOSRenderer

- (instancetype)initAndBindToView:(UIView *)uiView
                            width:(int)width
                           height:(int)height {
  self = [super init];
  if (self) {
    dawnProcSetProcs(&dawn::native::GetProcs());
    _instance = std::make_unique<dawn::native::Instance>();

    CAMetalLayer *metalLayer = [CAMetalLayer layer];
    metalLayer.frame = uiView.bounds;
    [uiView.layer addSublayer:metalLayer];

    WGPUSurfaceSourceMetalLayer metalSource = {};
    metalSource.chain.sType = WGPUSType_SurfaceSourceMetalLayer;
    metalSource.layer = (__bridge void *)metalLayer;

    wgpu::SurfaceDescriptor surfaceDesc = {};
    surfaceDesc.nextInChain =
        reinterpret_cast<WGPUChainedStruct *>(&metalSource);

    _rendererImpl = std::make_unique<Renderer>();
    _rendererImpl->InitializeWithDescriptor(wgpu::Instance(_instance->Get()),
                                            &surfaceDesc, width, height);
  }
  return self;
}

- (void)drawTick {
  if (_rendererImpl) {
    _rendererImpl->RenderFrame();
  }
}

@end

#endif
#endif
