#import <UIKit/UIKit.h>
NS_ASSUME_NONNULL_BEGIN
@interface BMMacroTouchInjector : NSObject
+ (BOOL)isAvailable;
+ (BOOL)sendTapAtPoint:(CGPoint)point fromOverlayWindow:(UIWindow *)overlayWindow;
@end
NS_ASSUME_NONNULL_END
#import <mach/mach_time.h>
#import <dlfcn.h>
#import <unistd.h>
typedef struct __IOHIDEvent *BMHIDEventRef;
typedef struct {
uint32_t hi;
uint32_t lo;
} BMWallTime;
typedef double BMHIDFloat;
typedef uint32_t BMIOOptionBits;
typedef uint32_t BMHIDEventField;
#define BMHIDEventFieldBase(type) ((uint32_t)(type) << 16)
enum {
BMHIDDigitizerTransducerTypeHand = 3
};
enum {
BMHIDEventTypeDigitizer = 11
};
enum {
BMHIDDigitizerEventRange = 0x00000001,
BMHIDDigitizerEventTouch = 0x00000002,
BMHIDDigitizerEventPosition = 0x00000004
};
enum {
BMHIDEventFieldDigitizerX = BMHIDEventFieldBase(BMHIDEventTypeDigitizer),
BMHIDEventFieldDigitizerY,
BMHIDEventFieldDigitizerZ,
BMHIDEventFieldDigitizerButtonMask,
BMHIDEventFieldDigitizerType,
BMHIDEventFieldDigitizerIndex,
BMHIDEventFieldDigitizerIdentity,
BMHIDEventFieldDigitizerEventMask,
BMHIDEventFieldDigitizerRange,
BMHIDEventFieldDigitizerTouch,
BMHIDEventFieldDigitizerPressure,
BMHIDEventFieldDigitizerAuxiliaryPressure,
BMHIDEventFieldDigitizerTwist,
BMHIDEventFieldDigitizerTiltX,
BMHIDEventFieldDigitizerTiltY,
BMHIDEventFieldDigitizerAltitude,
BMHIDEventFieldDigitizerAzimuth,
BMHIDEventFieldDigitizerQuality,
BMHIDEventFieldDigitizerDensity,
BMHIDEventFieldDigitizerIrregularity,
BMHIDEventFieldDigitizerMajorRadius,
BMHIDEventFieldDigitizerMinorRadius,
BMHIDEventFieldDigitizerCollection,
BMHIDEventFieldDigitizerCollectionChord,
BMHIDEventFieldDigitizerChildEventMask,
BMHIDEventFieldDigitizerIsDisplayIntegrated
};
typedef BMHIDEventRef (*BMHIDCreateDigitizerEventFn)(CFAllocatorRef,
BMWallTime,
uint32_t,
uint32_t,
uint32_t,
uint32_t,
uint32_t,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
Boolean,
Boolean,
BMIOOptionBits);
typedef BMHIDEventRef (*BMHIDCreateFingerEventFn)(CFAllocatorRef,
BMWallTime,
uint32_t,
uint32_t,
uint32_t,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
BMHIDFloat,
Boolean,
Boolean,
BMIOOptionBits);
typedef void (*BMHIDSetIntegerValueFn)(BMHIDEventRef, BMHIDEventField, int);
typedef void (*BMHIDAppendEventFn)(BMHIDEventRef, BMHIDEventRef);
static BMHIDCreateDigitizerEventFn BMHIDCreateDigitizerFunction;
static BMHIDCreateFingerEventFn BMHIDCreateFingerFunction;
static BMHIDSetIntegerValueFn BMHIDSetIntegerFunction;
static BMHIDAppendEventFn BMHIDAppendEventFunction;
static BOOL BMIOKitReady = NO;
static BOOL BMLoadIOKit(void) {
static dispatch_once_t onceToken;
dispatch_once(&onceToken, ^{
void *handle = dlopen("/System/Library/Frameworks/IOKit.framework/IOKit", RTLD_NOW);
if (!handle) {
handle = dlopen("/System/Library/PrivateFrameworks/IOKit.framework/IOKit", RTLD_NOW);
}
if (!handle) return;
BMHIDCreateDigitizerFunction =
(BMHIDCreateDigitizerEventFn)dlsym(handle, "IOHIDEventCreateDigitizerEvent");
BMHIDCreateFingerFunction =
(BMHIDCreateFingerEventFn)dlsym(handle, "IOHIDEventCreateDigitizerFingerEventWithQuality");
BMHIDSetIntegerFunction =
(BMHIDSetIntegerValueFn)dlsym(handle, "IOHIDEventSetIntegerValue");
BMHIDAppendEventFunction =
(BMHIDAppendEventFn)dlsym(handle, "IOHIDEventAppendEvent");
BMIOKitReady = (BMHIDCreateDigitizerFunction &&
BMHIDCreateFingerFunction &&
BMHIDSetIntegerFunction &&
BMHIDAppendEventFunction);
});
return BMIOKitReady;
}
@interface UITouch (BMMacroPrivate)
- (void)setWindow:(UIWindow *)window;
- (void)setView:(UIView *)view;
- (void)setTapCount:(NSUInteger)tapCount;
- (void)setTimestamp:(NSTimeInterval)timestamp;
- (void)setPhase:(UITouchPhase)touchPhase;
- (void)setGestureView:(UIView *)view;
- (void)_setLocationInWindow:(CGPoint)location resetPrevious:(BOOL)resetPrevious;
- (void)_setIsFirstTouchForView:(BOOL)firstTouchForView;
- (void)_setHidEvent:(BMHIDEventRef)event;
@end
@interface UIEvent (BMMacroPrivate)
- (void)_clearTouches;
- (void)_addTouch:(UITouch *)touch forDelayedDelivery:(BOOL)delayed;
- (void)_setHIDEvent:(BMHIDEventRef)event;
@end
@interface UIApplication (BMMacroPrivate)
- (UIEvent *)_touchesEvent;
@end
@implementation BMMacroTouchInjector
+ (BOOL)isAvailable {
if (!BMLoadIOKit()) return NO;
UIApplication *application = UIApplication.sharedApplication;
return [application respondsToSelector:NSSelectorFromString(@"_touchesEvent")];
}
+ (BMHIDEventRef)hidEventAtPoint:(CGPoint)point touching:(BOOL)touching moving:(BOOL)moving {
if (!BMLoadIOKit()) return NULL;
uint64_t absolute = mach_absolute_time();
BMWallTime timestamp;
timestamp.hi = (uint32_t)(absolute >> 32);
timestamp.lo = (uint32_t)absolute;
uint32_t eventMask = moving ? BMHIDDigitizerEventPosition
: (BMHIDDigitizerEventRange | BMHIDDigitizerEventTouch);
BMHIDEventRef handEvent = BMHIDCreateDigitizerFunction(kCFAllocatorDefault,
timestamp,
BMHIDDigitizerTransducerTypeHand,
0,
0,
BMHIDDigitizerEventTouch,
0,
0,
0,
0,
0,
0,
0,
1,
0);
if (!handEvent) return NULL;
BMHIDEventRef fingerEvent = BMHIDCreateFingerFunction(kCFAllocatorDefault,
timestamp,
1,
2,
eventMask,
point.x,
point.y,
0.0,
0.0,
0.0,
5.0,
5.0,
1.0,
1.0,
1.0,
(Boolean)touching,
(Boolean)touching,
0);
if (!fingerEvent) {
CFRelease(handEvent);
return NULL;
}
BMHIDSetIntegerFunction(handEvent, BMHIDEventFieldDigitizerIsDisplayIntegrated, 1);
BMHIDSetIntegerFunction(fingerEvent, BMHIDEventFieldDigitizerIsDisplayIntegrated, 1);
BMHIDAppendEventFunction(handEvent, fingerEvent);
CFRelease(fingerEvent);
return handEvent;
}
+ (NSArray<UIWindow *> *)candidateWindowsExcluding:(UIWindow *)overlayWindow {
NSMutableArray<UIWindow *> *windows = [NSMutableArray array];
for (UIScene *scene in UIApplication.sharedApplication.connectedScenes) {
if (![scene isKindOfClass:UIWindowScene.class]) continue;
UIWindowScene *windowScene = (UIWindowScene *)scene;
for (UIWindow *window in windowScene.windows) {
if (window == overlayWindow) continue;
if (window.hidden || window.alpha <= 0.01 || !window.userInteractionEnabled) continue;
if (window.windowLevel >= UIWindowLevelAlert) continue;
[windows addObject:window];
}
}
return windows;
}
+ (BOOL)dispatchTouch:(UITouch *)touch
phase:(UITouchPhase)phase
inWindow:(UIWindow *)window
view:(UIView *)view
point:(CGPoint)point {
UIApplication *application = UIApplication.sharedApplication;
UIEvent *event = [application _touchesEvent];
if (!event) return NO;
NSTimeInterval now = NSProcessInfo.processInfo.systemUptime;
[touch setWindow:window];
[touch setTapCount:1];
[touch _setLocationInWindow:point resetPrevious:(phase == UITouchPhaseBegan)];
[touch setView:view];
[touch setPhase:phase];
[touch setTimestamp:now];
if ([touch respondsToSelector:@selector(_setIsFirstTouchForView:)]) {
[touch _setIsFirstTouchForView:(phase == UITouchPhaseBegan)];
}
if ([touch respondsToSelector:@selector(setGestureView:)]) {
[touch setGestureView:view];
}
BMHIDEventRef hidEvent = [self hidEventAtPoint:point
touching:(phase != UITouchPhaseEnded)
moving:(phase == UITouchPhaseMoved)];
if (!hidEvent) return NO;
[touch _setHidEvent:hidEvent];
[event _clearTouches];
[event _setHIDEvent:hidEvent];
[event _addTouch:touch forDelayedDelivery:NO];
[application sendEvent:event];
CFRelease(hidEvent);
return YES;
}
+ (BOOL)sendTapAtPoint:(CGPoint)point fromOverlayWindow:(UIWindow *)overlayWindow {
if (![self isAvailable] || !overlayWindow) return NO;
NSArray<UIWindow *> *windows = [self candidateWindowsExcluding:overlayWindow];
for (UIWindow *window in windows) {
CGPoint pointInWindow = [overlayWindow convertPoint:point toWindow:window];
if (!CGRectContainsPoint(window.bounds, pointInWindow)) continue;
UIView *targetView = [window hitTest:pointInWindow withEvent:nil];
if (!targetView) targetView = window;
if (!targetView) continue;
UITouch *touch = [[UITouch alloc] init];
if (![self dispatchTouch:touch
phase:UITouchPhaseBegan
inWindow:window
view:targetView
point:pointInWindow]) {
return NO;
}
usleep(12000);
return [self dispatchTouch:touch
phase:UITouchPhaseEnded
inWindow:window
view:targetView
point:pointInWindow];
}
return NO;
}
@end
__attribute__((constructor)) static void BMMacroTouchEntry(void){dispatch_async(dispatch_get_main_queue(),^{(void)[BMMacroTouchInjector isAvailable];});}
