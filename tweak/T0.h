#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
#import <mach/mach_time.h>
#import <dlfcn.h>
#import <unistd.h>
@implementation BMMacroTouchInjector
+ (BOOL)isAvailable { return NO; }
+ (BOOL)sendTapAtPoint:(CGPoint)point fromOverlayWindow:(UIWindow *)overlayWindow { (void)point; (void)overlayWindow; return NO; }
@end
