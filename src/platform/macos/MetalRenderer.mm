#include "scene/BVH.h"
#include "scene/Camera.h"
#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include <cstdint>
#include <iostream>
#include "MetalRenderer.h"
#include "geometry/Triangle.h"
#include "scene/Material.h"

static CAMetalLayer* layer;
static id<MTLCommandQueue> cmdQueue;
id<MTLDevice> device;
//id<MTLBuffer> triangleVertexBuffer;
id<MTLBuffer> vertexBuffer;
id<MTLBuffer> triangleBuffer;
id<MTLBuffer> pointlightBuffer;
id<MTLBuffer> bvhBuffer;
id<MTLBuffer> bvhTriangleIndicesBuffer;
id<MTLComputePipelineState> pipelineState;


bool initializeMetal(GLFWwindow* window, Scene* scene) {

    device = MTLCreateSystemDefaultDevice();
    if(device == nullptr) {
        return false;
    }

    NSWindow* nativeWindow = glfwGetCocoaWindow(window);
    NSView* view = [nativeWindow contentView];

    layer = [CAMetalLayer layer];
    layer.device = device;
    layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
    layer.framebufferOnly = NO;
    layer.displaySyncEnabled = NO; //VSync

    cmdQueue = [device newCommandQueue];
    if(cmdQueue == nil) {return false;}

    id<MTLLibrary> library = [device newDefaultLibrary];

    if (library == nil) {
        NSLog(@"No Metal-Shader-Library found");
        return false;
    }
    std::cout << "Loading Shaders\n";
    //id<MTLFunction> vertexShader = [library newFunctionWithName:@"vertexShader"];
    //id<MTLFunction> fragmentShader = [library newFunctionWithName:@"fragmentShader"];
    id<MTLFunction> computeShader = [library newFunctionWithName:@"computeShader"];

    if(computeShader == nil){
        NSLog(@"Could not create the compute shader");
        return false;
    }

    //if(fragmentShader == nil || vertexShader == nil) {return false;}

    MTLRenderPipelineDescriptor* pipelineDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
    pipelineDescriptor.label = @"Triangle Renderer";
    //pipelineDescriptor.vertexFunction = vertexShader;
    //pipelineDescriptor.fragmentFunction = fragmentShader;
    if(pipelineDescriptor == nil) {return false;}
    MTLPixelFormat pixelFormat = layer.pixelFormat;
    pipelineDescriptor.colorAttachments[0].pixelFormat = pixelFormat;

    NSError* error = nil;
    pipelineState = [device newComputePipelineStateWithFunction:computeShader error:&error];

    if(pipelineState == nil) {
        NSLog(@"Could not create compute-pipeline: %@", error);
        return false;
    }

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    layer.drawableSize = CGSizeMake(width, height);

    [view setWantsLayer:YES];
    [view setLayer:layer];

    vertexBuffer = [
        device
        newBufferWithBytes:scene->vertices.data()
        length:scene->vertices.size() * sizeof(Vertex)
        options:MTLResourceStorageModeShared
    ];

    triangleBuffer = [
        device
        newBufferWithBytes:scene->triangles.data()
        length:scene->triangles.size() * sizeof(Triangle)
        options:MTLResourceStorageModeShared
    ];

    pointlightBuffer = [
        device
        newBufferWithBytes:scene->pointlights.data()
        length:scene->pointlights.size() * sizeof(Pointlight)
        options:MTLResourceStorageModeShared
    ];

    bvhBuffer = [
        device
        newBufferWithBytes:scene->bvhNodes.data()
        length:scene->bvhNodes.size() * sizeof(BVH)
        options:MTLResourceStorageModeShared
    ];

    bvhTriangleIndicesBuffer = [
        device
        newBufferWithBytes:scene->triangleIndices.data()
        length:scene->triangleIndices.size() * sizeof(uint32_t)
        options:MTLResourceStorageModeShared
    ];

    if(vertexBuffer == nil || triangleBuffer == nil || pointlightBuffer == nil) {return false;}

    return true;
}

void renderMetalFrame(GLFWwindow* window, Scene* scene, Settings* settings) {

    if(scene->vertices.empty() || scene->triangles.empty()) {return;}

    const auto& vertices = scene->objects[0].vertices;
    if(vertices.empty()) {return;}

    /*triangleVertexBuffer = [device newBufferWithBytes:vertices.data()
                                    length:vertices.size() * sizeof(Vertex)
                                    options:MTLResourceStorageModeShared];
    */
    @autoreleasepool { 

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if(width <= 0 || height <= 0) {
            return;
        }

        CGSize size = CGSizeMake(width, height);
        if(!CGSizeEqualToSize(layer.drawableSize, size)) {
            layer.drawableSize = size;
        }

        id<CAMetalDrawable> drawable = [layer nextDrawable];
        if(drawable == nil) {return;}

        id<MTLTexture> outputTexture = drawable.texture;

        id<MTLCommandBuffer> cmdBuffer = [cmdQueue commandBuffer];
        id<MTLComputeCommandEncoder> computeEncoder = [cmdBuffer computeCommandEncoder];

        [computeEncoder setComputePipelineState:pipelineState];

        uint32_t triangleCount = static_cast<uint32_t>(scene->triangles.size());
        uint32_t pointlightCount = static_cast<uint32_t>(scene->pointlights.size());

        [computeEncoder setBuffer:vertexBuffer offset:0 atIndex:0];
        [computeEncoder setBuffer:triangleBuffer offset:0 atIndex:1];
        [computeEncoder setBuffer:pointlightBuffer offset:0 atIndex:2];
        [computeEncoder setBuffer:bvhBuffer offset:0 atIndex:3];
        [computeEncoder setBuffer:bvhTriangleIndicesBuffer offset:0 atIndex:4];
        [computeEncoder setBytes:&scene->camera length:sizeof(Camera) atIndex:5];
        [computeEncoder setBytes:&triangleCount length:sizeof(triangleCount) atIndex:6];
        [computeEncoder setBytes:&pointlightCount length:sizeof(pointlightCount) atIndex:7];
        [computeEncoder setBytes:settings length:sizeof(Settings) atIndex:8];

        [computeEncoder setTexture:outputTexture atIndex:0];

        MTLSize gridSize = MTLSizeMake(outputTexture.width, outputTexture.height, 1);

        MTLSize groupSize = MTLSizeMake(8, 8, 1);

        [computeEncoder dispatchThreads:gridSize threadsPerThreadgroup:groupSize];

        [computeEncoder endEncoding];

        /*MTLRenderPassDescriptor* pass = [MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture = drawable.texture;
        pass.colorAttachments[0].loadAction = MTLLoadActionClear;
        pass.colorAttachments[0].clearColor = MTLClearColorMake(0.1, 0.2, 0.8, 1.0);
        pass.colorAttachments[0].storeAction = MTLStoreActionStore;

        id<MTLRenderCommandEncoder> encoder = [cmdBuffer renderCommandEncoderWithDescriptor:pass];
        [encoder endEncoding];
        */
        [cmdBuffer presentDrawable:drawable];
        [cmdBuffer commit];
    }
}