#include "BM1.h"
- (UIView *)makeMainPageWithWidth:(CGFloat)width { (void)width; return nil; }
- (UIView *)makeBasicPageWithWidth:(CGFloat)width { (void)width; return nil; }
- (UIView *)makeDebugPageWithWidth:(CGFloat)width { (void)width; return nil; }
- (UIView *)makeKeysPageWithWidth:(CGFloat)width { (void)width; return nil; }
- (UIView *)makeAdvancedPageWithWidth:(CGFloat)width { (void)width; return nil; }
@end
__attribute__((constructor)) static void BMMacroCompileCheckEntry(void) {
    dispatch_async(dispatch_get_main_queue(), ^{
        (void)[BMMacroOverlayController sharedController];
    });
}
