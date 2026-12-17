#import <UIKit/UIKit.h>
#import <MetalKit/MetalKit.h>

#include "Ashgate.h"
#include "FieldUI.h"
using namespace ashgate;
static UIColor *tint(unsigned c, float alpha) {
    return [UIColor colorWithRed:(c >> 16) / 255.f
                           green:((c >> 8) & 255) / 255.f
                            blue:(c & 255) / 255.f
                           alpha:alpha];
}
@interface Overlay : UIView {
  @public
    FieldUI field;
}
@end
@implementation Overlay
- (void)drawRect:(CGRect)area {
    CGContextRef ctx = UIGraphicsGetCurrentContext();
    CGFloat scale = self.bounds.size.height / 390.;
    CGContextScaleCTM(ctx, scale, scale);
    for (const Item &i : field.items) {
        UIColor *color = tint(i.color, i.alpha);
        [color set];
        switch (i.kind) {
        case Element::Block:
            CGContextFillRect(ctx, CGRectMake(i.x, i.y, i.w, i.h));
            break;
        case Element::Label: {
            NSString *s = [NSString stringWithUTF8String:i.text.c_str()];
            UIFont *font = [UIFont fontWithName:@"AvenirNextCondensed-Heavy" size:i.w]
                               ?: [UIFont boldSystemFontOfSize:i.w];
            NSDictionary *attr = @{
                NSFontAttributeName : font,
                NSForegroundColorAttributeName : color,
                NSKernAttributeName : @(i.w * .024)
            };
            CGSize size = [s sizeWithAttributes:attr];
            [s drawAtPoint:CGPointMake(i.x - size.width * i.h * .5, i.y - size.height * .5)
                withAttributes:attr];
            break;
        }
        case Element::Circle: {
            CGRect rc = CGRectMake(i.x - i.w, i.y - i.w, 2 * i.w, 2 * i.w);
            if (i.h) {
                CGContextSetLineWidth(ctx, i.h);
                CGContextStrokeEllipseInRect(ctx, rc);
            } else
                CGContextFillEllipseInRect(ctx, rc);
            break;
        }
        case Element::Arc: {
            CGContextSetLineWidth(ctx, i.h);
            CGContextSetLineCap(ctx, kCGLineCapRound);
            CGFloat start = -M_PI_2;
            CGFloat end = start + i.fill * 2.0 * M_PI;
            CGContextAddArc(ctx, i.x, i.y, i.w, start, end, 0);
            CGContextStrokePath(ctx);
            break;
        }
        case Element::Line:
            CGContextSetLineWidth(ctx, 2);
            CGContextMoveToPoint(ctx, i.x, i.y);
            CGContextAddLineToPoint(ctx, i.w, i.h);
            CGContextStrokePath(ctx);
            break;
        case Element::Image:
            [[UIImage imageNamed:[NSString stringWithUTF8String:i.text.c_str()].lowercaseString]
                drawInRect:CGRectMake(i.x, i.y, i.w, i.h)];
            break;
        }
    }
}
@end
@interface Game : UIViewController <MTKViewDelegate> {
    Run run;
    Mesh dynamic;
    Overlay *hud;
    id<MTLCommandQueue> queue;
    id<MTLRenderPipelineState> world, sky;
    id<MTLDepthStencilState> depth;
    id<MTLBuffer> floorBuffer;
    CFTimeInterval previous;
    NSMapTable<UITouch *, NSNumber *> *touches;
    int nextTouch;
    UIImpactFeedbackGenerator *feedback;
    int best;
}
@end
@implementation Game
- (BOOL)prefersStatusBarHidden {
    return YES;
}
- (BOOL)prefersHomeIndicatorAutoHidden {
    return YES;
}
- (void)loadView {
    auto gpu = MTLCreateSystemDefaultDevice();
    MTKView *view = [[MTKView alloc] initWithFrame:CGRectZero device:gpu];
    view.depthStencilPixelFormat = MTLPixelFormatDepth32Float;
    view.multipleTouchEnabled = YES;
    view.preferredFramesPerSecond = 60;
    self.view = view;
    view.isAccessibilityElement = YES;
    view.accessibilityIdentifier = @"Ashgate";
    view.accessibilityLabel = @"Scourge Survivors";
    hud = [[Overlay alloc] initWithFrame:view.bounds];
    hud.opaque = NO;
    hud.backgroundColor = UIColor.clearColor;
    hud.userInteractionEnabled = NO;
    hud.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [view addSubview:hud];
    queue = [gpu newCommandQueue];
    id<MTLLibrary> lib = [gpu newDefaultLibrary];
    auto pipeline = ^(NSString *vs, NSString *fs) {
      MTLRenderPipelineDescriptor *desc = [MTLRenderPipelineDescriptor new];
      desc.vertexFunction = [lib newFunctionWithName:vs];
      desc.fragmentFunction = [lib newFunctionWithName:fs];
      desc.colorAttachments[0].pixelFormat = view.colorPixelFormat;
      desc.depthAttachmentPixelFormat = view.depthStencilPixelFormat;
      NSError *error = nil;
      id<MTLRenderPipelineState> result = [gpu newRenderPipelineStateWithDescriptor:desc error:&error];
      if (!result)
          [NSException raise:@"Metal pipeline" format:@"%@", error];
      return result;
    };
    world = pipeline(@"foundry", @"ink");
    sky = pipeline(@"sky", @"dusk");
    MTLDepthStencilDescriptor *ds = [MTLDepthStencilDescriptor new];
    ds.depthCompareFunction = MTLCompareFunctionLess;
    ds.depthWriteEnabled = YES;
    depth = [gpu newDepthStencilStateWithDescriptor:ds];
    Mesh scene;
    foundry(scene);
    floorBuffer = [gpu newBufferWithBytes:scene.data()
                                   length:scene.size() * sizeof(Vertex)
                                  options:MTLResourceStorageModeShared];
    touches = [NSMapTable weakToStrongObjectsMapTable];
    feedback = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleMedium];
    best = (int)[NSUserDefaults.standardUserDefaults integerForKey:@"best"];
    run.start();
    run.phase = Phase::Ready;
    [[NSNotificationCenter defaultCenter] addObserver:self
                                             selector:@selector(suspend:)
                                                 name:UIApplicationWillResignActiveNotification
                                               object:nil];
    view.delegate = self;
}
- (void)suspend:(NSNotification *)note {
    run.pause();
    hud->field.cancel(run);
    [touches removeAllObjects];
    previous = 0;
}
- (void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size {
}
- (void)drawInMTKView:(MTKView *)view {
    auto pass = view.currentRenderPassDescriptor;
    if (!pass || view.bounds.size.height == 0)
        return;
    auto now = CACurrentMediaTime();
    auto &ui = hud->field;
    ui.width = view.bounds.size.width * 390 / view.bounds.size.height;
    ui.inset = std::max(16.f, float(std::max(view.safeAreaInsets.left, view.safeAreaInsets.right) * 390 /
                                    view.bounds.size.height));
    Phase phase = run.phase;
    int health = run.hp;
    run.advance(previous ? float(now - previous) : 0);
    previous = now;
    if (health != run.hp)
        [feedback impactOccurred];
    if (phase != run.phase)
        ui.cancel(run);
    if (run.kills > best) {
        best = run.kills;
        [NSUserDefaults.standardUserDefaults setInteger:best forKey:@"best"];
    }
    ui.layout(run, best);
    view.accessibilityValue =
        @[ @"Ready", @"Running", @"Paused", @"Draft", @"Lost", @"Cleared" ][(int)run.phase];
    [hud setNeedsDisplay];
    actors(dynamic, run);
    id<MTLBuffer> frame = [view.device newBufferWithBytes:dynamic.data()
                                                   length:dynamic.size() * sizeof(Vertex)
                                                  options:MTLResourceStorageModeShared];
    id<MTLCommandBuffer> cmd = [queue commandBuffer];
    auto enc = [cmd renderCommandEncoderWithDescriptor:pass];
    float camera[] = {run.player.x,
                      run.player.y,
                      eye(run),
                      run.yaw,
                      ui.width / 390,
                      run.time,
                      float(view.drawableSize.width),
                      float(view.drawableSize.height),run.pitch,0,0,0};
    [enc setFragmentBytes:camera length:sizeof camera atIndex:1];
    [enc setRenderPipelineState:sky];
    [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    [enc setRenderPipelineState:world];
    [enc setDepthStencilState:depth];
    [enc setVertexBytes:camera length:sizeof camera atIndex:1];
    for (id<MTLBuffer> mesh in @[ floorBuffer, frame ]) {
        [enc setVertexBuffer:mesh offset:0 atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:mesh.length / sizeof(Vertex)];
    }
    [enc endEncoding];
    [cmd presentDrawable:view.currentDrawable];
    [cmd commit];
}
- (Vec)position:(UITouch *)t {
    CGPoint p = [t locationInView:self.view];
    return Vec{float(p.x), float(p.y)} * (390.f / self.view.bounds.size.height);
}
- (void)touchesBegan:(NSSet<UITouch *> *)set withEvent:(UIEvent *)ev {
    for (UITouch *t in set) {
        int key = nextTouch++;
        [touches setObject:@(key) forKey:t];
        hud->field.press(run, key, [self position:t]);
    }
}
- (void)touchesMoved:(NSSet<UITouch *> *)set withEvent:(UIEvent *)ev {
    for (UITouch *t in set) {
        NSNumber *key = [touches objectForKey:t];
        if (key)
            hud->field.drag(run, key.intValue, [self position:t]);
    }
}
- (void)touchesEnded:(NSSet<UITouch *> *)set withEvent:(UIEvent *)ev {
    for (UITouch *t in set) {
        NSNumber *key = [touches objectForKey:t];
        if (key)
            hud->field.release(run, key.intValue);
        [touches removeObjectForKey:t];
    }
}
- (void)touchesCancelled:(NSSet<UITouch *> *)set withEvent:(UIEvent *)ev {
    [self touchesEnded:set withEvent:ev];
}
@end
@interface App : UIResponder <UIApplicationDelegate>
@property(nonatomic, strong) UIWindow *window;
@end
@implementation App
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    self.window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    self.window.rootViewController = [Game new];
    [self.window makeKeyAndVisible];
    return YES;
}
@end
int main(int argc, char **argv) {
    @autoreleasepool {
        return UIApplicationMain(argc, argv, nil, NSStringFromClass(App.class));
    }
}
