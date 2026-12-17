#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>

#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
NS_ASSUME_NONNULL_BEGIN
@interface BMMacroPoint : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, assign) CGFloat x;
@property (nonatomic, assign) CGFloat y;
@property (nonatomic, assign) NSTimeInterval intervalMs;
@property (nonatomic, assign, getter=isEnabled) BOOL enabled;
+ (instancetype)defaultPoint;
- (void)normalize;
- (NSDictionary<NSString *, id> *)dictionaryRepresentation;
+ (nullable instancetype)pointWithDictionary:(NSDictionary *)dictionary;
@end
NS_ASSUME_NONNULL_END
#import <math.h>
static double BMFiniteDouble(NSDictionary *dictionary, NSString *key, double fallback) {
id value = dictionary[key];
if (![value isKindOfClass:NSNumber.class]) return fallback;
double number = [value doubleValue];
return isfinite(number) ? number : fallback;
}
@implementation BMMacroPoint
+ (BOOL)supportsSecureCoding {
return YES;
}
+ (instancetype)defaultPoint {
BMMacroPoint *point = [BMMacroPoint new];
point.x = 0.5;
point.y = 0.5;
point.intervalMs = 100.0;
point.enabled = YES;
return point;
}
- (instancetype)init {
if ((self = [super init])) {
_x = 0.5;
_y = 0.5;
_intervalMs = 100.0;
_enabled = YES;
}
return self;
}
- (id)copyWithZone:(NSZone *)zone {
BMMacroPoint *copy = [[BMMacroPoint allocWithZone:zone] init];
copy.x = self.x;
copy.y = self.y;
copy.intervalMs = self.intervalMs;
copy.enabled = self.enabled;
return copy;
}
- (void)encodeWithCoder:(NSCoder *)coder {
[coder encodeDouble:self.x forKey:@"x"];
[coder encodeDouble:self.y forKey:@"y"];
[coder encodeDouble:self.intervalMs forKey:@"intervalMs"];
[coder encodeBool:self.enabled forKey:@"enabled"];
}
- (instancetype)initWithCoder:(NSCoder *)coder {
if ((self = [super init])) {
_x = [coder containsValueForKey:@"x"] ? [coder decodeDoubleForKey:@"x"] : 0.5;
_y = [coder containsValueForKey:@"y"] ? [coder decodeDoubleForKey:@"y"] : 0.5;
_intervalMs = [coder containsValueForKey:@"intervalMs"] ? [coder decodeDoubleForKey:@"intervalMs"] : 100.0;
_enabled = [coder containsValueForKey:@"enabled"] ? [coder decodeBoolForKey:@"enabled"] : YES;
[self normalize];
}
return self;
}
- (void)normalize {
if (!isfinite((double)self.x)) self.x = 0.5;
if (!isfinite((double)self.y)) self.y = 0.5;
if (!isfinite(self.intervalMs)) self.intervalMs = 100.0;
self.x = MIN(1.0, MAX(0.0, self.x));
self.y = MIN(1.0, MAX(0.0, self.y));
self.intervalMs = MIN(5000.0, MAX(20.0, self.intervalMs));
}
- (NSDictionary<NSString *, id> *)dictionaryRepresentation {
return @{
@"x": @(self.x),
@"y": @(self.y),
@"intervalMs": @(self.intervalMs),
@"enabled": @(self.enabled)
};
}
+ (nullable instancetype)pointWithDictionary:(NSDictionary *)dictionary {
if (![dictionary isKindOfClass:NSDictionary.class]) return nil;
BMMacroPoint *point = [BMMacroPoint new];
point.x = BMFiniteDouble(dictionary, @"x", 0.5);
point.y = BMFiniteDouble(dictionary, @"y", 0.5);
point.intervalMs = BMFiniteDouble(dictionary, @"intervalMs", 100.0);
id enabled = dictionary[@"enabled"];
point.enabled = [enabled isKindOfClass:NSNumber.class] ? [enabled boolValue] : YES;
[point normalize];
return point;
}
@end
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
NS_ASSUME_NONNULL_BEGIN
typedef NS_ENUM(NSInteger, BMMacroMode) {
BMMacroModeSingle = 0,
BMMacroModeCycle = 1,
BMMacroModeIndependent = 2
};
@interface BMMacroConfiguration : NSObject <NSCopying>
@property (nonatomic, assign) CGFloat clickSize;
@property (nonatomic, assign) CGFloat clickOpacity;
@property (nonatomic, assign) NSTimeInterval intervalMs;
@property (nonatomic, assign) BMMacroMode mode;
@property (nonatomic, assign) BOOL debugMode;
@property (nonatomic, assign) CGFloat ballNormalizedX;
@property (nonatomic, assign) CGFloat ballNormalizedY;
@property (nonatomic, strong) NSMutableArray<BMMacroPoint *> *points;
+ (instancetype)defaultConfiguration;
- (void)normalize;
- (NSDictionary<NSString *, id> *)dictionaryRepresentation;
+ (nullable instancetype)configurationWithDictionary:(NSDictionary *)dictionary;
@end
@interface BMMacroConfigurationStore : NSObject
+ (BMMacroConfiguration *)loadConfiguration;
+ (void)saveConfiguration:(BMMacroConfiguration *)configuration;
+ (BMMacroConfiguration *)resetConfiguration;
@end
NS_ASSUME_NONNULL_END
#import <math.h>
static NSString *const kBMConfigurationDefaultsKey = @"bm.configuration.v3";
static NSString *const kBMConfigurationV2DefaultsKey = @"bm.configuration.v2";
static const NSInteger kBMConfigurationSchemaVersion = 3;
static const NSUInteger kBMMaximumPointCount = 24;
static NSArray<NSString *> *BMLegacyDefaultsKeys(void) {
return @[
@"bm.buttonSize",
@"bm.opacity",
@"bm.interval",
@"bm.mode",
@"bm.debugMode",
@"bm.points",
@"bm.positionX",
@"bm.positionY"
];
}
static double BMFiniteNumber(NSDictionary *dictionary, NSString *key, double fallback) {
id value = dictionary[key];
if (![value isKindOfClass:NSNumber.class]) return fallback;
double number = [value doubleValue];
return isfinite(number) ? number : fallback;
}
@implementation BMMacroConfiguration
+ (instancetype)defaultConfiguration {
BMMacroConfiguration *configuration = [BMMacroConfiguration new];
configuration.clickSize = 56.0;
configuration.clickOpacity = 0.78;
configuration.intervalMs = 100.0;
configuration.mode = BMMacroModeIndependent;
configuration.debugMode = NO;
configuration.ballNormalizedX = 0.95;
configuration.ballNormalizedY = 0.58;
BMMacroPoint *point = [BMMacroPoint defaultPoint];
point.intervalMs = configuration.intervalMs;
configuration.points = [NSMutableArray arrayWithObject:point];
return configuration;
}
- (instancetype)init {
if ((self = [super init])) {
_clickSize = 56.0;
_clickOpacity = 0.78;
_intervalMs = 100.0;
_mode = BMMacroModeIndependent;
_debugMode = NO;
_ballNormalizedX = 0.95;
_ballNormalizedY = 0.58;
_points = [NSMutableArray array];
}
return self;
}
- (id)copyWithZone:(NSZone *)zone {
BMMacroConfiguration *copy = [[BMMacroConfiguration allocWithZone:zone] init];
copy.clickSize = self.clickSize;
copy.clickOpacity = self.clickOpacity;
copy.intervalMs = self.intervalMs;
copy.mode = self.mode;
copy.debugMode = self.debugMode;
copy.ballNormalizedX = self.ballNormalizedX;
copy.ballNormalizedY = self.ballNormalizedY;
copy.points = [[NSMutableArray alloc] initWithArray:self.points copyItems:YES];
return copy;
}
- (void)normalize {
if (!isfinite((double)self.clickSize)) self.clickSize = 56.0;
if (!isfinite((double)self.clickOpacity)) self.clickOpacity = 0.78;
if (!isfinite(self.intervalMs)) self.intervalMs = 100.0;
if (!isfinite((double)self.ballNormalizedX)) self.ballNormalizedX = 0.95;
if (!isfinite((double)self.ballNormalizedY)) self.ballNormalizedY = 0.58;
self.clickSize = round(MIN(120.0, MAX(24.0, self.clickSize)));
self.clickOpacity = MIN(1.0, MAX(0.15, self.clickOpacity));
self.intervalMs = round(MIN(2000.0, MAX(20.0, self.intervalMs)));
self.mode = (BMMacroMode)MAX((NSInteger)BMMacroModeSingle,
MIN((NSInteger)BMMacroModeIndependent, (NSInteger)self.mode));
self.ballNormalizedX = MIN(1.0, MAX(0.0, self.ballNormalizedX));
self.ballNormalizedY = MIN(1.0, MAX(0.0, self.ballNormalizedY));
NSMutableArray<BMMacroPoint *> *validPoints = [NSMutableArray array];
for (id candidate in self.points) {
if (![candidate isKindOfClass:BMMacroPoint.class]) continue;
BMMacroPoint *point = candidate;
[point normalize];
[validPoints addObject:point];
if (validPoints.count >= kBMMaximumPointCount) break;
}
if (validPoints.count == 0) {
BMMacroPoint *point = [BMMacroPoint defaultPoint];
point.intervalMs = self.intervalMs;
[validPoints addObject:point];
}
self.points = validPoints;
}
- (NSDictionary<NSString *, id> *)dictionaryRepresentation {
NSMutableArray<NSDictionary<NSString *, id> *> *points = [NSMutableArray arrayWithCapacity:self.points.count];
for (BMMacroPoint *point in self.points) {
[points addObject:[point dictionaryRepresentation]];
}
return @{
@"version": @(kBMConfigurationSchemaVersion),
@"clickSize": @(self.clickSize),
@"clickOpacity": @(self.clickOpacity),
@"intervalMs": @(self.intervalMs),
@"mode": @((NSInteger)self.mode),
@"debugMode": @(self.debugMode),
@"ballNormalizedX": @(self.ballNormalizedX),
@"ballNormalizedY": @(self.ballNormalizedY),
@"points": points
};
}
+ (nullable instancetype)configurationWithDictionary:(NSDictionary *)dictionary {
if (![dictionary isKindOfClass:NSDictionary.class]) return nil;
BMMacroConfiguration *configuration = [self defaultConfiguration];
configuration.clickSize = BMFiniteNumber(dictionary, @"clickSize", 56.0);
configuration.clickOpacity = BMFiniteNumber(dictionary, @"clickOpacity", 0.78);
configuration.intervalMs = BMFiniteNumber(dictionary, @"intervalMs", 100.0);
configuration.mode = (BMMacroMode)BMFiniteNumber(dictionary, @"mode", BMMacroModeIndependent);
configuration.ballNormalizedX = BMFiniteNumber(dictionary, @"ballNormalizedX", 0.95);
configuration.ballNormalizedY = BMFiniteNumber(dictionary, @"ballNormalizedY", 0.58);
id debugMode = dictionary[@"debugMode"];
configuration.debugMode = [debugMode isKindOfClass:NSNumber.class] ? [debugMode boolValue] : NO;
id rawPoints = dictionary[@"points"];
if ([rawPoints isKindOfClass:NSArray.class]) {
NSMutableArray<BMMacroPoint *> *points = [NSMutableArray array];
for (id rawPoint in (NSArray *)rawPoints) {
if (![rawPoint isKindOfClass:NSDictionary.class]) continue;
BMMacroPoint *point = [BMMacroPoint pointWithDictionary:(NSDictionary *)rawPoint];
if (point) [points addObject:point];
}
if (points.count > 0) configuration.points = points;
}
[configuration normalize];
return configuration;
}
@end
@implementation BMMacroConfigurationStore
+ (nullable BMMacroConfiguration *)configurationFromDefaultsKey:(NSString *)key {
NSData *data = [NSUserDefaults.standardUserDefaults dataForKey:key];
if (data.length == 0) return nil;
id json = nil;
@try {
json = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
} @catch (__unused NSException *exception) {
json = nil;
}
if (![json isKindOfClass:NSDictionary.class]) return nil;
return [BMMacroConfiguration configurationWithDictionary:(NSDictionary *)json];
}
+ (BMMacroConfiguration *)loadConfiguration {
NSUserDefaults *defaults = NSUserDefaults.standardUserDefaults;
BMMacroConfiguration *current = [self configurationFromDefaultsKey:kBMConfigurationDefaultsKey];
if (current) return current;
BMMacroConfiguration *v2 = [self configurationFromDefaultsKey:kBMConfigurationV2DefaultsKey];
if (v2) {
[self saveConfiguration:v2];
return v2;
}
BMMacroConfiguration *migrated = [BMMacroConfiguration defaultConfiguration];
BOOL foundLegacyValue = NO;
if ([defaults objectForKey:@"bm.interval"]) {
migrated.intervalMs = [defaults doubleForKey:@"bm.interval"];
foundLegacyValue = YES;
}
if ([defaults objectForKey:@"bm.mode"]) {
migrated.mode = (BMMacroMode)[defaults integerForKey:@"bm.mode"];
foundLegacyValue = YES;
}
if ([defaults objectForKey:@"bm.debugMode"]) {
migrated.debugMode = [defaults boolForKey:@"bm.debugMode"];
foundLegacyValue = YES;
}
if ([defaults objectForKey:@"bm.positionX"] && [defaults objectForKey:@"bm.positionY"]) {
migrated.ballNormalizedX = [defaults doubleForKey:@"bm.positionX"];
migrated.ballNormalizedY = [defaults doubleForKey:@"bm.positionY"];
foundLegacyValue = YES;
}
NSData *legacyPointData = [defaults dataForKey:@"bm.points"];
if (legacyPointData.length > 0) {
NSArray *savedPoints = nil;
@try {
NSSet *classes = [NSSet setWithObjects:NSArray.class, BMMacroPoint.class, nil];
savedPoints = [NSKeyedUnarchiver unarchivedObjectOfClasses:classes
fromData:legacyPointData
error:nil];
} @catch (__unused NSException *exception) {
savedPoints = nil;
}
if ([savedPoints isKindOfClass:NSArray.class] && savedPoints.count > 0) {
NSMutableArray<BMMacroPoint *> *points = [NSMutableArray array];
for (id candidate in savedPoints) {
if ([candidate isKindOfClass:BMMacroPoint.class]) [points addObject:candidate];
}
if (points.count > 0) {
migrated.points = points;
foundLegacyValue = YES;
}
}
}
[migrated normalize];
if (foundLegacyValue) [self saveConfiguration:migrated];
return migrated;
}
+ (void)saveConfiguration:(BMMacroConfiguration *)configuration {
if (!configuration) return;
[configuration normalize];
NSData *data = nil;
@try {
data = [NSJSONSerialization dataWithJSONObject:[configuration dictionaryRepresentation]
options:0
error:nil];
} @catch (__unused NSException *exception) {
data = nil;
}
if (data.length == 0) return;
NSUserDefaults *defaults = NSUserDefaults.standardUserDefaults;
[defaults setObject:data forKey:kBMConfigurationDefaultsKey];
}
+ (BMMacroConfiguration *)resetConfiguration {
NSUserDefaults *defaults = NSUserDefaults.standardUserDefaults;
[defaults removeObjectForKey:kBMConfigurationDefaultsKey];
[defaults removeObjectForKey:kBMConfigurationV2DefaultsKey];
for (NSString *key in BMLegacyDefaultsKeys()) {
[defaults removeObjectForKey:key];
}
BMMacroConfiguration *configuration = [BMMacroConfiguration defaultConfiguration];
[self saveConfiguration:configuration];
return configuration;
}
@end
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
#pragma mark - Private IOHID event types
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
#pragma mark - Private UIKit touch selectors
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
[windows sortUsingComparator:^NSComparisonResult(UIWindow *left, UIWindow *right) {
if (left.isKeyWindow != right.isKeyWindow) {
return left.isKeyWindow ? NSOrderedAscending : NSOrderedDescending;
}
if (left.windowLevel != right.windowLevel) {
return left.windowLevel > right.windowLevel ? NSOrderedAscending : NSOrderedDescending;
}
CGFloat leftArea = CGRectGetWidth(left.bounds) * CGRectGetHeight(left.bounds);
CGFloat rightArea = CGRectGetWidth(right.bounds) * CGRectGetHeight(right.bounds);
if (leftArea == rightArea) return NSOrderedSame;
return leftArea > rightArea ? NSOrderedAscending : NSOrderedDescending;
}];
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
#import <UIKit/UIKit.h>
NS_ASSUME_NONNULL_BEGIN
@interface BMMacroOverlayController : NSObject
+ (instancetype)sharedController;
- (void)start;
@end
NS_ASSUME_NONNULL_END
#import <math.h>
static const CGFloat kBMPanelDefaultWidth = 330.0;
static const CGFloat kBMPanelHorizontalInset = 14.0;
static const CGFloat kBMPanelVerticalInset = 12.0;
static const CGFloat kBMHeaderHeight = 66.0;
static const CGFloat kBMContentTop = 86.0;
static const CGFloat kBMPanelBottomInset = 10.0;
static const NSUInteger kBMMaximumPointCount2 = 24;
static const CGFloat kBMFloatingBallSize = 58.0;
static const NSInteger kBMMainSection = -1;
static const NSInteger kBMClickSizeSliderTag = 1001;
static const NSInteger kBMClickOpacitySliderTag = 1002;
static const NSInteger kBMIntervalSliderTag = 1003;
static const NSInteger kBMValueLabelTagOffset = 100;
@class BMMacroOverlayController;
@interface BMMacroOverlayController (BMLayoutCallbacks)
- (void)overlayLayoutDidChange;
- (void)sceneGeometryChanged:(NSNotification *)notification;
@end
#pragma mark - Passthrough window and rotation-aware root controller
@interface BMMacroOverlayWindow : UIWindow
@property (nonatomic, weak) BMMacroOverlayController *overlayController;
@end
@implementation BMMacroOverlayWindow
- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
if (self.hidden || self.alpha <= 0.01 || !self.userInteractionEnabled) return nil;
UIView *hit = [super hitTest:point withEvent:event];
if (hit == self || hit == self.rootViewController.view) return nil;
return hit;
}
- (void)layoutSubviews {
[super layoutSubviews];
[self.overlayController overlayLayoutDidChange];
}
@end
@interface BMMacroOverlayViewController : UIViewController
@property (nonatomic, weak) BMMacroOverlayController *overlayController;
@end
@implementation BMMacroOverlayViewController
- (void)viewDidLayoutSubviews {
[super viewDidLayoutSubviews];
[self.overlayController overlayLayoutDidChange];
}
- (void)viewWillTransitionToSize:(CGSize)size
withTransitionCoordinator:(id<UIViewControllerTransitionCoordinator>)coordinator {
[super viewWillTransitionToSize:size withTransitionCoordinator:coordinator];
__weak BMMacroOverlayViewController *weakSelf = self;
[coordinator animateAlongsideTransition:nil completion:^(id<UIViewControllerTransitionCoordinatorContext> context) {
dispatch_async(dispatch_get_main_queue(), ^{
[weakSelf.overlayController overlayLayoutDidChange];
});
}];
}
@end
#pragma mark - Overlay controller
@interface BMMacroOverlayController ()
@property (nonatomic, strong) BMMacroConfiguration *configuration;
@property (nonatomic, strong) BMMacroOverlayWindow *window;
@property (nonatomic, strong) UIView *rootView;
@property (nonatomic, strong) UIButton *floatingBall;
@property (nonatomic, strong) UIView *ballSurface;
@property (nonatomic, strong) UILabel *ballLabel;
@property (nonatomic, strong) UIView *panel;
@property (nonatomic, strong) UIView *headerCard;
@property (nonatomic, strong) UIButton *backButton;
@property (nonatomic, strong) UIButton *closeButton;
@property (nonatomic, strong) UILabel *titleLabel;
@property (nonatomic, strong) UILabel *subtitleLabel;
@property (nonatomic, strong) UIScrollView *scrollView;
@property (nonatomic, strong) UIView *contentHost;
@property (nonatomic, strong, nullable) UIView *pageView;
@property (nonatomic, strong) NSMutableArray<UIView *> *pointViews;
@property (nonatomic, assign) BOOL panelVisible;
@property (nonatomic, assign) NSInteger currentSection;
@property (nonatomic, assign) CGSize lastLayoutSize;
@property (nonatomic, assign) UIEdgeInsets lastSafeInsets;
@property (nonatomic, assign) CGFloat lastPanelWidth;
@property (nonatomic, assign) BOOL running;
@property (nonatomic, strong, nullable) NSTimer *macroTimer;
@property (nonatomic, assign) NSTimeInterval nextFireTime;
@property (nonatomic, assign) NSUInteger cycleIndex;
@property (nonatomic, strong) NSMutableArray<NSNumber *> *independentNextFireTimes;
- (void)updateHeaderForCurrentSection;
- (void)layoutPanelChrome;
- (void)layoutOverlayForce:(BOOL)force;
- (void)reloadPageForCurrentSectionAnimated:(BOOL)animated;
- (UIView *)makePageForCurrentSectionWithWidth:(CGFloat)width;
- (UIView *)makeMainPageWithWidth:(CGFloat)width;
- (UIView *)makeBasicPageWithWidth:(CGFloat)width;
- (UIView *)makeDebugPageWithWidth:(CGFloat)width;
- (UIView *)makeKeysPageWithWidth:(CGFloat)width;
- (UIView *)makeAdvancedPageWithWidth:(CGFloat)width;
- (void)setPanelVisible:(BOOL)visible animated:(BOOL)animated;
- (void)settleFloatingBall;
- (void)resetConfigurationToDefaults;
- (void)persistConfiguration;
- (void)applyFloatingBallAppearance;
- (void)updateRunningAppearance;
- (void)runButtonTapped;
- (void)startMacro;
- (void)stopMacro;
- (void)startMacroTimer;
- (void)macroTick;
- (BOOL)tapPoint:(BMMacroPoint *)point;
- (void)applyMarkerAppearance:(UIView *)marker point:(BMMacroPoint *)point;
- (void)refreshPointViews;
- (void)updatePointMarkerFrames;
- (void)updateDebugControls;
- (void)flashSubtitle:(NSString *)message;
- (void)appendPoint;
@end
@implementation BMMacroOverlayController
+ (instancetype)sharedController {
static BMMacroOverlayController *instance;
static dispatch_once_t onceToken;
dispatch_once(&onceToken, ^{
instance = [[BMMacroOverlayController alloc] init];
});
return instance;
}
- (instancetype)init {
if ((self = [super init])) {
_configuration = [BMMacroConfigurationStore loadConfiguration];
_currentSection = kBMMainSection;
_pointViews = [NSMutableArray array];
_lastLayoutSize = CGSizeZero;
_lastSafeInsets = UIEdgeInsetsZero;
_lastPanelWidth = 0;
_independentNextFireTimes = [NSMutableArray array];
NSNotificationCenter *center = NSNotificationCenter.defaultCenter;
[center addObserver:self
selector:@selector(appDidBecomeActive)
name:UIApplicationDidBecomeActiveNotification
object:nil];
[center addObserver:self
selector:@selector(appWillResignActive)
name:UIApplicationWillResignActiveNotification
object:nil];
[center addObserver:self
selector:@selector(sceneGeometryChanged:)
name:UIDeviceOrientationDidChangeNotification
object:nil];
}
return self;
}
- (void)dealloc {
[self.macroTimer invalidate];
[NSNotificationCenter.defaultCenter removeObserver:self];
}
#pragma mark Lifecycle
- (UIWindowScene *)activeWindowScene {
UIWindowScene *fallback = nil;
for (UIScene *scene in UIApplication.sharedApplication.connectedScenes) {
if (![scene isKindOfClass:UIWindowScene.class]) continue;
if (scene.activationState == UISceneActivationStateForegroundActive) {
return (UIWindowScene *)scene;
}
if (!fallback && scene.activationState != UISceneActivationStateBackground) {
fallback = (UIWindowScene *)scene;
}
}
return fallback;
}
- (void)start {
if (![NSThread isMainThread]) {
__weak BMMacroOverlayController *weakSelf = self;
dispatch_async(dispatch_get_main_queue(), ^{
[weakSelf start];
});
return;
}
if (self.window) {
self.window.hidden = NO;
[self layoutOverlayForce:YES];
return;
}
UIWindowScene *scene = [self activeWindowScene];
if (!scene) return;
self.window = [[BMMacroOverlayWindow alloc] initWithWindowScene:scene];
self.window.overlayController = self;
self.window.frame = scene.coordinateSpace.bounds;
self.window.windowLevel = UIWindowLevelAlert + 1;
self.window.backgroundColor = UIColor.clearColor;
self.window.opaque = NO;
BMMacroOverlayViewController *rootController = [BMMacroOverlayViewController new];
rootController.overlayController = self;
self.window.rootViewController = rootController;
self.rootView = rootController.view;
self.rootView.backgroundColor = UIColor.clearColor;
[self buildFloatingBall];
[self buildPanel];
[self applyFloatingBallAppearance];
[self updateHeaderForCurrentSection];
self.window.hidden = NO;
[self.window layoutIfNeeded];
[self layoutOverlayForce:YES];
[self reloadPageForCurrentSectionAnimated:NO];
[self refreshPointViews];
}
- (void)appDidBecomeActive {
if (!self.window) {
[self start];
return;
}
self.window.hidden = NO;
[self layoutOverlayForce:YES];
}
- (void)appWillResignActive {
[self stopMacro];
[self setPanelVisible:NO animated:NO];
self.window.hidden = YES;
}
- (void)overlayLayoutDidChange {
[self layoutOverlayForce:NO];
}
- (void)sceneGeometryChanged:(NSNotification *)notification {
if (![NSThread isMainThread]) {
__weak BMMacroOverlayController *weakSelf = self;
dispatch_async(dispatch_get_main_queue(), ^{
[weakSelf sceneGeometryChanged:notification];
});
return;
}
if (!self.window) return;
UIWindowScene *scene = self.window.windowScene;
if (scene) {
CGRect sceneBounds = scene.coordinateSpace.bounds;
if (sceneBounds.size.width > 1 && sceneBounds.size.height > 1 &&
!CGRectEqualToRect(self.window.bounds, sceneBounds)) {
self.window.frame = sceneBounds;
}
}
__weak BMMacroOverlayController *weakSelf = self;
dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.05 * NSEC_PER_SEC)),
dispatch_get_main_queue(), ^{
[weakSelf layoutOverlayForce:YES];
});
}
#pragma mark Palette and small helpers
- (UIColor *)ink { return [UIColor colorWithWhite:0.12 alpha:1.0]; }
- (UIColor *)muted { return [UIColor colorWithWhite:0.48 alpha:1.0]; }
- (UIColor *)line { return [UIColor colorWithWhite:0.91 alpha:1.0]; }
- (UIColor *)surface { return UIColor.whiteColor; }
- (UIColor *)canvas { return [UIColor colorWithWhite:0.965 alpha:1.0]; }
- (UIColor *)accent { return [UIColor colorWithRed:0.24 green:0.43 blue:0.78 alpha:1.0]; }
- (UIColor *)danger { return [UIColor colorWithRed:0.78 green:0.24 blue:0.21 alpha:1.0]; }
- (UILabel *)label:(NSString *)text size:(CGFloat)size weight:(UIFontWeight)weight color:(UIColor *)color {
UILabel *label = [UILabel new];
label.text = text;
label.font = [UIFont systemFontOfSize:size weight:weight];
label.textColor = color;
label.backgroundColor = UIColor.clearColor;
return label;
}
- (UIView *)card {
UIView *view = [UIView new];
view.backgroundColor = self.surface;
view.layer.cornerRadius = 14;
view.layer.borderWidth = 1;
view.layer.borderColor = self.line.CGColor;
return view;
}
- (UIButton *)actionButtonWithTitle:(NSString *)title action:(SEL)action primary:(BOOL)primary {
UIButton *button = [UIButton buttonWithType:UIButtonTypeCustom];
[button setTitle:title forState:UIControlStateNormal];
[button setTitleColor:(primary ? UIColor.whiteColor : self.accent) forState:UIControlStateNormal];
button.titleLabel.font = [UIFont systemFontOfSize:13 weight:UIFontWeightSemibold];
button.backgroundColor = primary ? self.accent : self.surface;
button.layer.cornerRadius = 10;
button.layer.borderWidth = 1;
button.layer.borderColor = (primary ? self.accent.CGColor : self.line.CGColor);
[button addTarget:self action:action forControlEvents:UIControlEventTouchUpInside];
return button;
}
- (UIButton *)smallButtonWithTitle:(NSString *)title action:(SEL)action color:(UIColor *)color {
UIButton *button = [UIButton buttonWithType:UIButtonTypeCustom];
[button setTitle:title forState:UIControlStateNormal];
[button setTitleColor:color forState:UIControlStateNormal];
button.titleLabel.font = [UIFont systemFontOfSize:11 weight:UIFontWeightSemibold];
button.backgroundColor = self.surface;
button.layer.cornerRadius = 8;
button.layer.borderWidth = 1;
button.layer.borderColor = self.line.CGColor;
[button addTarget:self action:action forControlEvents:UIControlEventTouchUpInside];
return button;
}
- (UIView *)pageWithWidth:(CGFloat)width height:(CGFloat)height {
UIView *page = [UIView new];
page.frame = CGRectMake(0, 0, width, height);
page.backgroundColor = UIColor.clearColor;
return page;
}
#pragma mark Floating ball
- (void)buildFloatingBall {
self.floatingBall = [UIButton buttonWithType:UIButtonTypeCustom];
self.floatingBall.backgroundColor = UIColor.clearColor;
self.floatingBall.exclusiveTouch = YES;
self.floatingBall.accessibilityLabel = @"Ball Macro 菜单";
self.floatingBall.accessibilityHint = @"点按打开设置，拖动调整位置";
self.ballSurface = [UIView new];
self.ballSurface.userInteractionEnabled = NO;
self.ballSurface.backgroundColor = self.surface;
self.ballSurface.layer.borderWidth = 1;
self.ballSurface.layer.borderColor = self.line.CGColor;
self.ballSurface.layer.shadowColor = UIColor.blackColor.CGColor;
self.ballSurface.layer.shadowOpacity = 0.14;
self.ballSurface.layer.shadowRadius = 12;
self.ballSurface.layer.shadowOffset = CGSizeMake(0, 4);
[self.floatingBall addSubview:self.ballSurface];
self.ballLabel = [self label:@"BM" size:15 weight:UIFontWeightBold color:self.accent];
self.ballLabel.textAlignment = NSTextAlignmentCenter;
self.ballLabel.userInteractionEnabled = NO;
[self.ballSurface addSubview:self.ballLabel];
[self.rootView addSubview:self.floatingBall];
UITapGestureRecognizer *tap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(togglePanel)];
UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(dragFloatingBall:)];
pan.maximumNumberOfTouches = 1;
[tap requireGestureRecognizerToFail:pan];
[self.floatingBall addGestureRecognizer:tap];
[self.floatingBall addGestureRecognizer:pan];
if (!UIAccessibilityIsReduceMotionEnabled()) {
self.ballSurface.transform = CGAffineTransformIdentity;
[UIView animateWithDuration:1.35
delay:0
options:UIViewAnimationOptionRepeat |
UIViewAnimationOptionAutoreverse |
UIViewAnimationOptionAllowUserInteraction |
UIViewAnimationOptionCurveEaseInOut
animations:^{
self.ballSurface.transform = CGAffineTransformMakeScale(1.045, 1.045);
} completion:nil];
}
}
- (void)applyFloatingBallAppearance {
CGFloat size = kBMFloatingBallSize;
self.floatingBall.bounds = CGRectMake(0, 0, size, size);
self.ballSurface.bounds = CGRectMake(0, 0, size, size);
self.ballSurface.center = CGPointMake(size / 2.0, size / 2.0);
self.ballSurface.layer.cornerRadius = size / 2.0;
self.ballSurface.layer.shadowPath = [UIBezierPath bezierPathWithOvalInRect:self.ballSurface.bounds].CGPath;
self.ballSurface.layer.shadowRadius = 12.0;
self.ballSurface.layer.shadowOffset = CGSizeMake(0, 4);
self.ballLabel.frame = self.ballSurface.bounds;
self.ballLabel.font = [UIFont systemFontOfSize:15 weight:UIFontWeightBold];
self.floatingBall.alpha = 1.0;
[self updateRunningAppearance];
}
- (void)updateRunningAppearance {
if (self.running) {
self.ballSurface.backgroundColor = self.accent;
self.ballLabel.text = @"■";
self.ballLabel.textColor = UIColor.whiteColor;
self.floatingBall.accessibilityLabel = @"Ball Macro 正在点击，点按停止";
} else {
self.ballSurface.backgroundColor = self.surface;
self.ballLabel.text = @"BM";
self.ballLabel.textColor = self.accent;
self.floatingBall.accessibilityLabel = @"Ball Macro 菜单";
}
}
- (void)animateBallBounce {
if (UIAccessibilityIsReduceMotionEnabled()) return;
[UIView animateKeyframesWithDuration:0.30
delay:0
options:UIViewKeyframeAnimationOptionAllowUserInteraction |
UIViewKeyframeAnimationOptionBeginFromCurrentState
animations:^{
[UIView addKeyframeWithRelativeStartTime:0.0
relativeDuration:0.45
animations:^{
self.floatingBall.transform = CGAffineTransformMakeScale(0.93, 0.93);
}];
[UIView addKeyframeWithRelativeStartTime:0.45
relativeDuration:0.55
animations:^{
self.floatingBall.transform = CGAffineTransformIdentity;
}];
} completion:^(BOOL finished) {
self.floatingBall.transform = CGAffineTransformIdentity;
}];
}
#pragma mark Panel construction
- (void)buildPanel {
self.panel = [UIView new];
self.panel.backgroundColor = self.canvas;
self.panel.layer.cornerRadius = 22;
self.panel.layer.shadowColor = UIColor.blackColor.CGColor;
self.panel.layer.shadowOpacity = 0.16;
self.panel.layer.shadowRadius = 24;
self.panel.layer.shadowOffset = CGSizeMake(0, 10);
self.panel.alpha = 0;
self.panel.transform = CGAffineTransformMakeScale(0.94, 0.94);
self.panel.hidden = YES;
[self.rootView addSubview:self.panel];
self.headerCard = [self card];
[self.panel addSubview:self.headerCard];
self.backButton = [UIButton buttonWithType:UIButtonTypeSystem];
[self.backButton setTitle:@"‹" forState:UIControlStateNormal];
[self.backButton setTitleColor:self.muted forState:UIControlStateNormal];
self.backButton.titleLabel.font = [UIFont systemFontOfSize:28 weight:UIFontWeightRegular];
self.backButton.hidden = YES;
self.backButton.accessibilityLabel = @"返回";
[self.backButton addTarget:self action:@selector(navigateBack) forControlEvents:UIControlEventTouchUpInside];
[self.headerCard addSubview:self.backButton];
self.titleLabel = [self label:@"BALL MACRO" size:16 weight:UIFontWeightBold color:self.ink];
[self.headerCard addSubview:self.titleLabel];
self.subtitleLabel = [self label:@"悬浮控制面板" size:11 weight:UIFontWeightRegular color:self.muted];
[self.headerCard addSubview:self.subtitleLabel];
self.closeButton = [UIButton buttonWithType:UIButtonTypeSystem];
[self.closeButton setTitle:@"×" forState:UIControlStateNormal];
[self.closeButton setTitleColor:self.muted forState:UIControlStateNormal];
self.closeButton.titleLabel.font = [UIFont systemFontOfSize:25 weight:UIFontWeightRegular];
self.closeButton.accessibilityLabel = @"关闭菜单";
[self.closeButton addTarget:self action:@selector(togglePanel) forControlEvents:UIControlEventTouchUpInside];
[self.headerCard addSubview:self.closeButton];
self.scrollView = [UIScrollView new];
self.scrollView.backgroundColor = UIColor.clearColor;
self.scrollView.showsHorizontalScrollIndicator = NO;
self.scrollView.showsVerticalScrollIndicator = YES;
self.scrollView.alwaysBounceVertical = YES;
self.scrollView.alwaysBounceHorizontal = NO;
self.scrollView.delaysContentTouches = NO;
[self.panel addSubview:self.scrollView];
self.contentHost = [UIView new];
self.contentHost.backgroundColor = UIColor.clearColor;
[self.scrollView addSubview:self.contentHost];
}
- (void)updateHeaderForCurrentSection {
NSArray<NSString *> *titles = @[@"基础设置", @"调试中心", @"键位管理", @"高级设置"];
NSArray<NSString *> *details = @[
@"点击键位大小、透明度与间隔",
@"布局编辑与位置管理",
@"查看和管理界面标记",
@"配置保存与恢复"
];
if (self.currentSection < 0 || self.currentSection >= (NSInteger)titles.count) {
self.titleLabel.text = @"BALL MACRO";
self.subtitleLabel.text = @"悬浮控制面板";
self.backButton.hidden = YES;
} else {
self.titleLabel.text = titles[(NSUInteger)self.currentSection];
self.subtitleLabel.text = details[(NSUInteger)self.currentSection];
self.backButton.hidden = NO;
}
}
- (CGFloat)preferredPanelHeightForSection:(NSInteger)section {
switch (section) {
case 0: return 458.0; // basic settings
case 1: return 350.0; // debug center
case 2: {             // point list, grows with the number of points
CGFloat contentHeight = 72.0 + (CGFloat)self.configuration.points.count * 82.0;
return MAX(300.0, MIN(520.0, contentHeight + 96.0));
}
case 3: return 392.0; // configuration management
default: return 392.0;
}
}
- (CGRect)ballCenterLimits {
if (!self.window || !self.floatingBall) return CGRectZero;
CGSize size = self.window.bounds.size;
UIEdgeInsets safe = self.window.safeAreaInsets;
CGFloat half = self.floatingBall.bounds.size.width / 2.0;
const CGFloat margin = 6.0;
CGFloat minX = safe.left + half + margin;
CGFloat maxX = size.width - safe.right - half - margin;
if (maxX < minX) {
minX = size.width / 2.0;
maxX = minX;
}
CGFloat minY = safe.top + half + margin;
CGFloat maxY = size.height - safe.bottom - half - margin;
if (maxY < minY) {
minY = size.height / 2.0;
maxY = minY;
}
return CGRectMake(minX, minY, MAX(0, maxX - minX), MAX(0, maxY - minY));
}
- (CGPoint)ballCenterFromConfiguration {
CGRect limits = [self ballCenterLimits];
CGFloat nx = MIN(1.0, MAX(0.0, self.configuration.ballNormalizedX));
CGFloat ny = MIN(1.0, MAX(0.0, self.configuration.ballNormalizedY));
return CGPointMake(CGRectGetMinX(limits) + nx * CGRectGetWidth(limits),
CGRectGetMinY(limits) + ny * CGRectGetHeight(limits));
}
- (void)layoutPanelChrome {
if (!self.panel) return;
CGFloat width = self.panel.bounds.size.width;
CGFloat height = self.panel.bounds.size.height;
CGFloat headerWidth = MAX(100.0, width - 20.0);
self.headerCard.frame = CGRectMake(10, 10, headerWidth, kBMHeaderHeight);
BOOL showingDetail = self.currentSection >= 0;
CGFloat titleX = showingDetail ? 42.0 : 16.0;
self.backButton.frame = CGRectMake(8, 15, 34, 36);
self.titleLabel.frame = CGRectMake(titleX, 12, MAX(40.0, headerWidth - titleX - 52.0), 22);
self.subtitleLabel.frame = CGRectMake(titleX, 36, MAX(40.0, headerWidth - titleX - 52.0), 16);
self.closeButton.frame = CGRectMake(headerWidth - 50, 15, 38, 36);
CGFloat contentHeight = MAX(0, height - kBMContentTop - kBMPanelBottomInset);
self.scrollView.frame = CGRectMake(10, kBMContentTop, MAX(100.0, width - 20.0), contentHeight);
}
- (void)layoutOverlayForce:(BOOL)force {
if (![NSThread isMainThread]) {
__weak BMMacroOverlayController *weakSelf = self;
dispatch_async(dispatch_get_main_queue(), ^{
[weakSelf layoutOverlayForce:force];
});
return;
}
if (!self.window || !self.rootView || !self.floatingBall || !self.panel) return;
CGSize size = self.window.bounds.size;
if (size.width <= 1 || size.height <= 1) return;
UIEdgeInsets safe = self.window.safeAreaInsets;
if (!force &&
CGSizeEqualToSize(size, self.lastLayoutSize) &&
UIEdgeInsetsEqualToEdgeInsets(safe, self.lastSafeInsets)) {
return;
}
self.lastLayoutSize = size;
self.lastSafeInsets = safe;
CGPoint ballCenter = [self ballCenterFromConfiguration];
self.floatingBall.center = ballCenter;
CGFloat panelWidth = MIN(kBMPanelDefaultWidth, MAX(220.0, size.width - 28.0));
CGFloat topLimit = safe.top + kBMPanelVerticalInset;
CGFloat bottomLimit = safe.bottom + kBMPanelVerticalInset;
CGFloat availableHeight = MAX(200.0, size.height - topLimit - bottomLimit);
CGFloat panelHeight = MIN([self preferredPanelHeightForSection:self.currentSection], availableHeight);
CGFloat minX = safe.left + kBMPanelHorizontalInset;
CGFloat maxX = size.width - safe.right - kBMPanelHorizontalInset - panelWidth;
CGFloat panelX = (minX <= maxX) ? MIN(maxX, MAX(minX, ballCenter.x - panelWidth / 2.0))
: (size.width - panelWidth) / 2.0;
CGFloat ballHalf = self.floatingBall.bounds.size.width / 2.0;
const CGFloat gap = 18.0;
CGFloat spaceAbove = ballCenter.y - ballHalf - gap - topLimit;
CGFloat spaceBelow = (size.height - bottomLimit) - (ballCenter.y + ballHalf + gap);
BOOL placeAbove = (spaceAbove >= panelHeight) || (spaceAbove >= spaceBelow);
CGFloat panelY = placeAbove ? (ballCenter.y - ballHalf - gap - panelHeight)
: (ballCenter.y + ballHalf + gap);
CGFloat minY = topLimit;
CGFloat maxY = MAX(minY, size.height - bottomLimit - panelHeight);
panelY = MIN(maxY, MAX(minY, panelY));
BOOL widthChanged = (self.lastPanelWidth <= 0 || fabs(panelWidth - self.lastPanelWidth) > 0.5);
self.lastPanelWidth = panelWidth;
self.panel.bounds = CGRectMake(0, 0, panelWidth, panelHeight);
self.panel.center = CGPointMake(panelX + panelWidth / 2.0, panelY + panelHeight / 2.0);
[self layoutPanelChrome];
if (widthChanged && self.pageView) {
[self reloadPageForCurrentSectionAnimated:NO];
}
[self updatePointMarkerFrames];
}
#pragma mark Page transitions
- (UIView *)makePageForCurrentSectionWithWidth:(CGFloat)width {
switch (self.currentSection) {
case 0: return [self makeBasicPageWithWidth:width];
case 1: return [self makeDebugPageWithWidth:width];
case 2: return [self makeKeysPageWithWidth:width];
case 3: return [self makeAdvancedPageWithWidth:width];
default: return [self makeMainPageWithWidth:width];
}
}
- (void)reloadPageForCurrentSectionAnimated:(BOOL)animated {
CGFloat contentWidth = self.scrollView.bounds.size.width;
if (contentWidth <= 1) return;
UIView *newPage = [self makePageForCurrentSectionWithWidth:contentWidth];
if (!newPage) return;
CGFloat pageHeight = newPage.bounds.size.height;
self.contentHost.frame = CGRectMake(0, 0, contentWidth, pageHeight);
self.scrollView.contentSize = CGSizeMake(contentWidth, pageHeight);
newPage.frame = CGRectMake(0, 0, contentWidth, pageHeight);
UIView *oldPage = self.pageView;
[self.scrollView setContentOffset:CGPointZero animated:NO];
if (!oldPage || !animated || UIAccessibilityIsReduceMotionEnabled()) {
[oldPage removeFromSuperview];
[self.contentHost addSubview:newPage];
newPage.alpha = 1;
newPage.transform = CGAffineTransformIdentity;
self.pageView = newPage;
return;
}
CGFloat direction = (self.currentSection < 0) ? -1.0 : 1.0;
newPage.alpha = 0;
newPage.transform = CGAffineTransformMakeTranslation(direction * 14.0, 0);
oldPage.userInteractionEnabled = NO;
[self.contentHost addSubview:newPage];
self.pageView = newPage;
[UIView animateWithDuration:0.22
delay:0
options:UIViewAnimationOptionCurveEaseOut
animations:^{
oldPage.alpha = 0;
oldPage.transform = CGAffineTransformMakeTranslation(-direction * 10.0, 0);
newPage.alpha = 1;
newPage.transform = CGAffineTransformIdentity;
} completion:^(BOOL finished) {
[oldPage removeFromSuperview];
oldPage.alpha = 1;
oldPage.transform = CGAffineTransformIdentity;
oldPage.userInteractionEnabled = YES;
}];
}
- (void)showSection:(NSInteger)section animated:(BOOL)animated {
if (section < kBMMainSection || section > 3) return;
if (section == self.currentSection) return;
self.currentSection = section;
[self updateHeaderForCurrentSection];
[self layoutOverlayForce:YES];
[self reloadPageForCurrentSectionAnimated:animated];
}
- (void)openSectionFromButton:(UIButton *)sender {
NSInteger section = sender.tag - 1000;
[self showSection:section animated:YES];
}
- (void)navigateBack {
[self showSection:kBMMainSection animated:YES];
}
