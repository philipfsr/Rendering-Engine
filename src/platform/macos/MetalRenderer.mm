#include "scene/BVH.h"
#include "scene/Camera.h"
#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include <cstdint>
#include <vector>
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


static id<MTLAccelerationStructure> metalScene;

static bool buildMetalScene(const Scene& scene) {
    
    std::vector<uint32_t> indices;
    indices.reserve(scene.triangles.size() * 3);
    for (const Triangle& triangle : scene.triangles) {
        indices.insert(indices.end(), {triangle.a, triangle.b, triangle.c});
    }
    id<MTLBuffer> indexBuffer = [device newBufferWithBytes:indices.data()
        length:indices.size() * sizeof(uint32_t) options:MTLResourceStorageModeShared];
    if (!indexBuffer) return false;

    auto geometry = [MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
    geometry.vertexBuffer = vertexBuffer;
    geometry.vertexStride = sizeof(Vertex);
    geometry.indexBuffer = indexBuffer;
    geometry.indexType = MTLIndexTypeUInt32;
    geometry.triangleCount = scene.triangles.size();
    geometry.opaque = YES;

    auto descriptor = [MTLPrimitiveAccelerationStructureDescriptor descriptor];
    descriptor.geometryDescriptors = @[geometry];
    auto sizes = [device accelerationStructureSizesWithDescriptor:descriptor];
    metalScene = [device newAccelerationStructureWithSize:sizes.accelerationStructureSize];
    id<MTLBuffer> scratch = [device newBufferWithLength:sizes.buildScratchBufferSize
                                              options:MTLResourceStorageModePrivate];
    if (!metalScene || !scratch) return false;

    id<MTLCommandBuffer> build = [cmdQueue commandBuffer];
    auto encoder = [build accelerationStructureCommandEncoder];
    if (!encoder) return false;
    [encoder buildAccelerationStructure:metalScene descriptor:descriptor
                          scratchBuffer:scratch scratchBufferOffset:0];
    [encoder endEncoding];
    [build commit];
    [build waitUntilCompleted];
    if (build.error) NSLog(@"Metal BVH build failed: %@", build.error);
    return build.status == MTLCommandBufferStatusCompleted;
}

bool initializeMetal(GLFWwindow* window, Scene* scene, Settings* settings) {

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
    if (settings->useMetalRT && !device.supportsRaytracing) {
        NSLog(@"Metal ray tracing unavailable");
        return false;
    }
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

    if (settings->useMetalRT && !buildMetalScene(*scene)) return false;
    std::cout << (settings->useMetalRT ? "Metal ray tracing active\n" : "Custom BVH active\n");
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
        if (metalScene) [computeEncoder setAccelerationStructure:metalScene atBufferIndex:9];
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