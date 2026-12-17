#import <UIKit/UIKit.h>

__attribute__((constructor)) static void BMMacroProbeEntry(void) {
    dispatch_async(dispatch_get_main_queue(), ^{
        (void)UIApplication.sharedApplication;
    });
}
