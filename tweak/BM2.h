#pragma mark Main page
- (UIButton *)menuRowWithTitle:(NSString *)title
detail:(NSString *)detail
glyph:(NSString *)glyph
width:(CGFloat)width
tag:(NSInteger)tag {
UIButton *row = [UIButton buttonWithType:UIButtonTypeCustom];
row.frame = CGRectMake(0, 0, width, 48);
row.backgroundColor = self.surface;
row.layer.cornerRadius = 14;
row.layer.borderWidth = 1;
row.layer.borderColor = self.line.CGColor;
row.tag = tag;
row.accessibilityLabel = [NSString stringWithFormat:@"%@，%@", title, detail];
[row addTarget:self action:@selector(openSectionFromButton:) forControlEvents:UIControlEventTouchUpInside];
UIView *iconBackground = [[UIView alloc] initWithFrame:CGRectMake(10, 8, 32, 32)];
iconBackground.backgroundColor = self.canvas;
iconBackground.layer.cornerRadius = 9;
iconBackground.userInteractionEnabled = NO;
[row addSubview:iconBackground];
UILabel *symbol = [self label:glyph size:17 weight:UIFontWeightSemibold color:self.accent];
symbol.frame = iconBackground.bounds;
symbol.textAlignment = NSTextAlignmentCenter;
[iconBackground addSubview:symbol];
UILabel *name = [self label:title size:13 weight:UIFontWeightSemibold color:self.ink];
name.frame = CGRectMake(52, 6, width - 100, 18);
[row addSubview:name];
UILabel *detailLabel = [self label:detail size:10 weight:UIFontWeightRegular color:self.muted];
detailLabel.frame = CGRectMake(52, 25, width - 100, 15);
[row addSubview:detailLabel];
UILabel *chevron = [self label:@"›" size:22 weight:UIFontWeightRegular color:self.muted];
chevron.frame = CGRectMake(width - 42, 9, 20, 28);
chevron.textAlignment = NSTextAlignmentCenter;
[row addSubview:chevron];
return row;
}
- (UIView *)makeMainPageWithWidth:(CGFloat)width {
UIView *page = [self pageWithWidth:width height:296.0];
NSArray<NSString *> *titles = @[@"基础设置", @"调试中心", @"键位管理", @"高级设置"];
NSArray<NSString *> *details = @[
@"点击键位大小、透明度与间隔",
@"布局编辑与位置管理",
@"查看和管理界面标记",
@"配置保存与恢复"
];
NSArray<NSString *> *glyphs = @[@"≡", @"⌖", @"▦", @"⚙"];
UIButton *runButton = [self actionButtonWithTitle:(self.running ? @"■ 停止点击" : @"▶ 开始点击")
action:@selector(runButtonTapped)
primary:YES];
if (self.running) {
runButton.backgroundColor = self.danger;
runButton.layer.borderColor = self.danger.CGColor;
}
runButton.frame = CGRectMake(0, 0, width, 48);
[page addSubview:runButton];
CGFloat y = 58.0;
for (NSUInteger index = 0; index < titles.count; index++) {
UIButton *row = [self menuRowWithTitle:titles[index]
detail:details[index]
glyph:glyphs[index]
width:width
tag:(NSInteger)(1000 + index)];
row.frame = CGRectMake(0, y, width, 48);
[page addSubview:row];
y += 54.0;
}
UILabel *footnote = [self label:@"白色悬浮控制 · 点击键位已连接"
size:10
weight:UIFontWeightRegular
color:self.muted];
footnote.frame = CGRectMake(6, y + 3, width - 12, 18);
[page addSubview:footnote];
return page;
}
#pragma mark Basic settings page
- (CGFloat)addSliderCardToPage:(UIView *)page
y:(CGFloat)y
width:(CGFloat)width
title:(NSString *)title
valueText:(NSString *)valueText
valueTag:(NSInteger)valueTag
sliderTag:(NSInteger)sliderTag
slider:(UISlider *)slider
action:(SEL)action {
UIView *card = [self card];
card.frame = CGRectMake(0, y, width, 78.0);
[page addSubview:card];
UILabel *name = [self label:title size:13 weight:UIFontWeightSemibold color:self.ink];
name.frame = CGRectMake(14, 8, width - 132, 18);
[card addSubview:name];
UILabel *value = [self label:valueText size:12 weight:UIFontWeightSemibold color:self.accent];
value.frame = CGRectMake(width - 110, 8, 96, 18);
value.textAlignment = NSTextAlignmentRight;
value.tag = valueTag;
[card addSubview:value];
slider.frame = CGRectMake(12, 34, width - 24, 30);
slider.tag = sliderTag;
slider.continuous = YES;
slider.minimumTrackTintColor = self.accent;
slider.maximumTrackTintColor = self.line;
slider.thumbTintColor = self.accent;
slider.accessibilityLabel = title;
[slider addTarget:self action:action forControlEvents:UIControlEventValueChanged];
[card addSubview:slider];
return y + 86.0;
}
- (UIView *)makeBasicPageWithWidth:(CGFloat)width {
UIView *page = [self pageWithWidth:width height:362.0];
UIView *modeCard = [self card];
modeCard.frame = CGRectMake(0, 0, width, 96.0);
[page addSubview:modeCard];
UILabel *modeTitle = [self label:@"宏模式" size:13 weight:UIFontWeightSemibold color:self.ink];
modeTitle.frame = CGRectMake(14, 10, width - 28, 18);
[modeCard addSubview:modeTitle];
UILabel *modeDetail = [self label:@"单点 / 循环 / 独立 · 控制点击顺序" size:10 weight:UIFontWeightRegular color:self.muted];
modeDetail.frame = CGRectMake(14, 29, width - 28, 15);
[modeCard addSubview:modeDetail];
UISegmentedControl *modeControl = [[UISegmentedControl alloc] initWithItems:@[@"单点", @"循环", @"独立"]];
modeControl.frame = CGRectMake(14, 52, width - 28, 32);
modeControl.selectedSegmentIndex = (NSInteger)self.configuration.mode;
modeControl.backgroundColor = self.canvas;
modeControl.selectedSegmentTintColor = self.surface;
[modeControl setTitleTextAttributes:@{
NSForegroundColorAttributeName: self.muted,
NSFontAttributeName: [UIFont systemFontOfSize:12 weight:UIFontWeightMedium]
} forState:UIControlStateNormal];
[modeControl setTitleTextAttributes:@{
NSForegroundColorAttributeName: self.ink,
NSFontAttributeName: [UIFont systemFontOfSize:12 weight:UIFontWeightSemibold]
} forState:UIControlStateSelected];
modeControl.accessibilityLabel = @"宏模式";
[modeControl addTarget:self action:@selector(modeChanged:) forControlEvents:UIControlEventValueChanged];
[modeCard addSubview:modeControl];
CGFloat y = 104.0;
UISlider *sizeSlider = [UISlider new];
sizeSlider.minimumValue = 24.0;
sizeSlider.maximumValue = 120.0;
sizeSlider.value = (float)self.configuration.clickSize;
y = [self addSliderCardToPage:page
y:y
width:width
title:@"点击键位大小"
valueText:[NSString stringWithFormat:@"%.0f pt", self.configuration.clickSize]
valueTag:kBMClickSizeSliderTag + kBMValueLabelTagOffset
sliderTag:kBMClickSizeSliderTag
slider:sizeSlider
action:@selector(clickSizeSliderChanged:)];
UISlider *opacitySlider = [UISlider new];
opacitySlider.minimumValue = 0.15f;
opacitySlider.maximumValue = 1.0f;
opacitySlider.value = (float)self.configuration.clickOpacity;
y = [self addSliderCardToPage:page
y:y
width:width
title:@"点击键位透明度"
valueText:[NSString stringWithFormat:@"%.0f%%", self.configuration.clickOpacity * 100.0]
valueTag:kBMClickOpacitySliderTag + kBMValueLabelTagOffset
sliderTag:kBMClickOpacitySliderTag
slider:opacitySlider
action:@selector(clickOpacitySliderChanged:)];
UISlider *intervalSlider = [UISlider new];
intervalSlider.minimumValue = 20.0;
intervalSlider.maximumValue = 2000.0;
intervalSlider.value = (float)self.configuration.intervalMs;
[self addSliderCardToPage:page
y:y
width:width
title:@"点击间隔"
valueText:[NSString stringWithFormat:@"%.0f ms", self.configuration.intervalMs]
valueTag:kBMIntervalSliderTag + kBMValueLabelTagOffset
sliderTag:kBMIntervalSliderTag
slider:intervalSlider
action:@selector(intervalSliderChanged:)];
return page;
}
- (void)updateValueLabelForSliderTag:(NSInteger)sliderTag text:(NSString *)text {
UILabel *valueLabel = [self.pageView viewWithTag:sliderTag + kBMValueLabelTagOffset];
if ([valueLabel isKindOfClass:UILabel.class]) valueLabel.text = text;
}
- (void)modeChanged:(UISegmentedControl *)sender {
NSInteger selected = MAX((NSInteger)BMMacroModeSingle,
MIN((NSInteger)BMMacroModeIndependent, sender.selectedSegmentIndex));
self.configuration.mode = (BMMacroMode)selected;
[self persistConfiguration];
}
- (void)clickSizeSliderChanged:(UISlider *)sender {
self.configuration.clickSize = round(sender.value);
[self updatePointMarkerFrames];
[self updateValueLabelForSliderTag:sender.tag
text:[NSString stringWithFormat:@"%.0f pt", self.configuration.clickSize]];
[self persistConfiguration];
}
- (void)clickOpacitySliderChanged:(UISlider *)sender {
self.configuration.clickOpacity = sender.value;
[self updatePointMarkerFrames];
[self updateValueLabelForSliderTag:sender.tag
text:[NSString stringWithFormat:@"%.0f%%", self.configuration.clickOpacity * 100.0]];
[self persistConfiguration];
}
- (void)intervalSliderChanged:(UISlider *)sender {
self.configuration.intervalMs = round(sender.value);
[self updateValueLabelForSliderTag:sender.tag
text:[NSString stringWithFormat:@"%.0f ms", self.configuration.intervalMs]];
[self persistConfiguration];
}
#pragma mark Debug center page
- (UIView *)makeDebugPageWithWidth:(CGFloat)width {
UIView *page = [self pageWithWidth:width height:254.0];
UIView *toggleCard = [self card];
toggleCard.frame = CGRectMake(0, 0, width, 64.0);
[page addSubview:toggleCard];
UILabel *toggleTitle = [self label:@"调试模式" size:13 weight:UIFontWeightSemibold color:self.ink];
toggleTitle.frame = CGRectMake(14, 10, width - 82, 18);
[toggleCard addSubview:toggleTitle];
UILabel *toggleDetail = [self label:@"显示并拖动点击键位标记" size:10 weight:UIFontWeightRegular color:self.muted];
toggleDetail.frame = CGRectMake(14, 31, width - 82, 15);
[toggleCard addSubview:toggleDetail];
UISwitch *debugSwitch = [UISwitch new];
debugSwitch.frame = CGRectMake(width - 65, 16, 51, 31);
debugSwitch.on = self.configuration.debugMode;
debugSwitch.onTintColor = self.accent;
debugSwitch.accessibilityLabel = @"调试模式";
[debugSwitch addTarget:self action:@selector(debugModeChanged:) forControlEvents:UIControlEventValueChanged];
[toggleCard addSubview:debugSwitch];
UIView *controlsCard = [self card];
controlsCard.frame = CGRectMake(0, 72, width, 106.0);
[page addSubview:controlsCard];
UILabel *pointCount = [self label:@"" size:13 weight:UIFontWeightSemibold color:self.ink];
pointCount.frame = CGRectMake(14, 10, width - 28, 18);
pointCount.tag = 1201;
[controlsCard addSubview:pointCount];
UILabel *pointHint = [self label:@"可在「键位管理」中启用或删除单个点击点"
size:10
weight:UIFontWeightRegular
color:self.muted];
pointHint.frame = CGRectMake(14, 31, width - 28, 15);
[controlsCard addSubview:pointHint];
CGFloat buttonWidth = (width - 38.0) / 2.0;
UIButton *addButton = [self actionButtonWithTitle:@"＋ 添加点" action:@selector(addPointTapped) primary:NO];
addButton.frame = CGRectMake(14, 58, buttonWidth, 36);
addButton.tag = 1202;
[controlsCard addSubview:addButton];
UIButton *removeButton = [self actionButtonWithTitle:@"删除末尾点" action:@selector(removeLastPointTapped) primary:NO];
removeButton.frame = CGRectMake(24 + buttonWidth, 58, buttonWidth, 36);
removeButton.tag = 1203;
[controlsCard addSubview:removeButton];
UIView *tipCard = [self card];
tipCard.frame = CGRectMake(0, 186, width, 68.0);
[page addSubview:tipCard];
UILabel *tip = [self label:@"调试模式可拖动蓝色点击键位；关闭调试后位置立即固定。"
size:11
weight:UIFontWeightRegular
color:self.muted];
tip.numberOfLines = 0;
tip.frame = CGRectMake(14, 12, width - 28, 44);
[tipCard addSubview:tip];
return page;
}
- (void)updateDebugControls {
if (self.currentSection != 1 || !self.pageView) return;
UILabel *pointCount = [self.pageView viewWithTag:1201];
UIButton *addButton = [self.pageView viewWithTag:1202];
UIButton *removeButton = [self.pageView viewWithTag:1203];
if ([pointCount isKindOfClass:UILabel.class]) {
pointCount.text = [NSString stringWithFormat:@"共 %lu 个点击点",
(unsigned long)self.configuration.points.count];
}
BOOL addEnabled = self.configuration.debugMode;
BOOL removeEnabled = self.configuration.debugMode && self.configuration.points.count > 1;
if ([addButton isKindOfClass:UIButton.class]) {
addButton.enabled = addEnabled;
addButton.alpha = addEnabled ? 1.0 : 0.40;
}
if ([removeButton isKindOfClass:UIButton.class]) {
removeButton.enabled = removeEnabled;
removeButton.alpha = removeEnabled ? 1.0 : 0.40;
}
}
- (void)debugModeChanged:(UISwitch *)sender {
if (sender.isOn) [self stopMacro];
self.configuration.debugMode = sender.isOn;
[self persistConfiguration];
[self updatePointMarkerFrames];
[self updateDebugControls];
}
#pragma mark Key management page
- (UIView *)makeKeysPageWithWidth:(CGFloat)width {
NSUInteger count = self.configuration.points.count;
CGFloat pageHeight = 72.0 + (CGFloat)count * 82.0;
UIView *page = [self pageWithWidth:width height:pageHeight];
UILabel *hint = [self label:@"点击键位按顺序保存，调试模式下可拖动标记"
size:11
weight:UIFontWeightRegular
color:self.muted];
hint.frame = CGRectMake(4, 0, width - 8, 16);
[page addSubview:hint];
CGFloat y = 24.0;
for (NSUInteger index = 0; index < count; index++) {
BMMacroPoint *point = self.configuration.points[index];
UIView *card = [self card];
card.frame = CGRectMake(0, y, width, 74.0);
[page addSubview:card];
UIView *badge = [[UIView alloc] initWithFrame:CGRectMake(12, 21, 32, 32)];
badge.backgroundColor = self.canvas;
badge.layer.cornerRadius = 16;
[card addSubview:badge];
UILabel *number = [self label:[NSString stringWithFormat:@"%lu", (unsigned long)index + 1]
size:12
weight:UIFontWeightBold
color:self.accent];
number.frame = badge.bounds;
number.textAlignment = NSTextAlignmentCenter;
[badge addSubview:number];
UILabel *name = [self label:[NSString stringWithFormat:@"点击点 %lu", (unsigned long)index + 1]
size:13
weight:UIFontWeightSemibold
color:self.ink];
name.frame = CGRectMake(54, 10, width - 128, 18);
[card addSubview:name];
UILabel *detail = [self label:[NSString stringWithFormat:@"x %.3f · y %.3f · %.0f ms",
point.x, point.y, point.intervalMs]
size:10
weight:UIFontWeightRegular
color:self.muted];
detail.frame = CGRectMake(54, 31, width - 128, 16);
[card addSubview:detail];
UISwitch *enabledSwitch = [UISwitch new];
enabledSwitch.frame = CGRectMake(width - 64, 9, 51, 31);
enabledSwitch.on = point.enabled;
enabledSwitch.onTintColor = self.accent;
enabledSwitch.tag = (NSInteger)(1300 + index);
enabledSwitch.accessibilityLabel = [NSString stringWithFormat:@"启用点击点 %lu", (unsigned long)index + 1];
[enabledSwitch addTarget:self action:@selector(pointEnabledChanged:) forControlEvents:UIControlEventValueChanged];
[card addSubview:enabledSwitch];
UIButton *deleteButton = [self smallButtonWithTitle:@"删除"
action:@selector(deletePointTapped:)
color:self.danger];
deleteButton.frame = CGRectMake(width - 74, 40, 60, 25);
deleteButton.tag = (NSInteger)(1400 + index);
deleteButton.enabled = count > 1;
deleteButton.alpha = count > 1 ? 1.0 : 0.35;
deleteButton.accessibilityLabel = [NSString stringWithFormat:@"删除点击点 %lu", (unsigned long)index + 1];
[card addSubview:deleteButton];
y += 82.0;
}
UIButton *addButton = [self actionButtonWithTitle:@"＋ 添加点击点" action:@selector(addPointTapped) primary:NO];
addButton.frame = CGRectMake(0, y + 4, width, 40);
addButton.enabled = count < kBMMaximumPointCount;
addButton.alpha = addButton.enabled ? 1.0 : 0.40;
[page addSubview:addButton];
return page;
}
- (void)pointEnabledChanged:(UISwitch *)sender {
NSInteger index = sender.tag - 1300;
if (index < 0 || index >= (NSInteger)self.configuration.points.count) return;
self.configuration.points[(NSUInteger)index].enabled = sender.isOn;
[self persistConfiguration];
[self updatePointMarkerFrames];
}
- (void)deletePointTapped:(UIButton *)sender {
NSInteger index = sender.tag - 1400;
if (self.configuration.points.count <= 1) return;
if (index < 0 || index >= (NSInteger)self.configuration.points.count) return;
[self.configuration.points removeObjectAtIndex:(NSUInteger)index];
[self persistConfiguration];
[self refreshPointViews];
[self reloadPageForCurrentSectionAnimated:NO];
[self layoutOverlayForce:YES];
}
#pragma mark Advanced configuration page
- (UIView *)makeAdvancedPageWithWidth:(CGFloat)width {
UIView *page = [self pageWithWidth:width height:296.0];
UIView *autoSaveCard = [self card];
autoSaveCard.frame = CGRectMake(0, 0, width, 64.0);
[page addSubview:autoSaveCard];
UILabel *autoSaveTitle = [self label:@"配置自动保存" size:13 weight:UIFontWeightSemibold color:self.ink];
autoSaveTitle.frame = CGRectMake(14, 10, width - 28, 18);
[autoSaveCard addSubview:autoSaveTitle];
UILabel *autoSaveDetail = [self label:@"所有更改立即写入应用偏好设置"
size:10
weight:UIFontWeightRegular
color:self.muted];
autoSaveDetail.frame = CGRectMake(14, 31, width - 28, 15);
[autoSaveCard addSubview:autoSaveDetail];
UIButton *saveButton = [self actionButtonWithTitle:@"保存当前配置" action:@selector(saveCurrentConfiguration) primary:YES];
saveButton.frame = CGRectMake(0, 72, width, 40);
[page addSubview:saveButton];
UIButton *positionButton = [self actionButtonWithTitle:@"重置悬浮球位置"
action:@selector(resetBallPosition)
primary:NO];
positionButton.frame = CGRectMake(0, 120, width, 40);
[page addSubview:positionButton];
UIButton *resetButton = [self actionButtonWithTitle:@"恢复默认配置"
action:@selector(confirmResetConfiguration)
primary:NO];
[resetButton setTitleColor:self.danger forState:UIControlStateNormal];
resetButton.layer.borderColor = [self.danger colorWithAlphaComponent:0.35].CGColor;
resetButton.frame = CGRectMake(0, 168, width, 40);
[page addSubview:resetButton];
UIView *aboutCard = [self card];
aboutCard.frame = CGRectMake(0, 220, width, 72.0);
[page addSubview:aboutCard];
UILabel *version = [self label:@"Ball Macro 0.4.0" size:12 weight:UIFontWeightSemibold color:self.ink];
version.frame = CGRectMake(14, 11, width - 28, 18);
[aboutCard addSubview:version];
UILabel *about = [self label:@"白色 UI · 配置版本 3\n点击键位与自动点击已启用"
size:10
weight:UIFontWeightRegular
color:self.muted];
about.numberOfLines = 2;
about.frame = CGRectMake(14, 30, width - 28, 34);
[aboutCard addSubview:about];
return page;
}
- (void)flashSubtitle:(NSString *)message {
if (!self.subtitleLabel) return;
self.subtitleLabel.text = message;
NSInteger section = self.currentSection;
__weak BMMacroOverlayController *weakSelf = self;
dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.4 * NSEC_PER_SEC)),
dispatch_get_main_queue(), ^{
if (weakSelf.currentSection == section) [weakSelf updateHeaderForCurrentSection];
});
}
- (void)saveCurrentConfiguration {
[self persistConfiguration];
[self flashSubtitle:@"配置已保存"];
}
- (void)resetBallPosition {
self.configuration.ballNormalizedX = 0.95;
self.configuration.ballNormalizedY = 0.58;
[self persistConfiguration];
[self layoutOverlayForce:YES];
[self flashSubtitle:@"悬浮球位置已重置"];
}
- (void)confirmResetConfiguration {
UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"恢复默认配置"
message:@"尺寸、透明度、间隔、悬浮球位置与点击点将恢复默认值。"
preferredStyle:UIAlertControllerStyleAlert];
[alert addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
__weak BMMacroOverlayController *weakSelf = self;
[alert addAction:[UIAlertAction actionWithTitle:@"恢复默认"
style:UIAlertActionStyleDestructive
handler:^(UIAlertAction *action) {
[weakSelf resetConfigurationToDefaults];
}]];
UIViewController *presenter = self.window.rootViewController;
if (!presenter || presenter.presentedViewController) return;
[presenter presentViewController:alert animated:YES completion:nil];
}
- (void)resetConfigurationToDefaults {
self.configuration = [BMMacroConfigurationStore resetConfiguration];
[self applyFloatingBallAppearance];
[self refreshPointViews];
[self layoutOverlayForce:YES];
[self reloadPageForCurrentSectionAnimated:NO];
[self flashSubtitle:@"已恢复默认配置"];
}
#pragma mark Panel visibility and animations
- (void)setPanelVisible:(BOOL)visible animated:(BOOL)animated {
if (self.panelVisible == visible) return;
if (!self.panel || !self.window) return;
if (visible && !self.window.hidden && self.panel.hidden == NO && self.panelVisible) return;
self.panelVisible = visible;
[self.panel.layer removeAllAnimations];
if (visible) {
if (self.currentSection != kBMMainSection) {
self.currentSection = kBMMainSection;
[self updateHeaderForCurrentSection];
[self layoutOverlayForce:YES];
[self reloadPageForCurrentSectionAnimated:NO];
} else {
[self layoutOverlayForce:YES];
}
self.panel.hidden = NO;
if (!animated || UIAccessibilityIsReduceMotionEnabled()) {
self.panel.alpha = 1;
self.panel.transform = CGAffineTransformIdentity;
return;
}
self.panel.alpha = 0;
self.panel.transform = CGAffineTransformMakeScale(0.94, 0.94);
[UIView animateWithDuration:0.28
delay:0
usingSpringWithDamping:0.82
initialSpringVelocity:0.35
options:UIViewAnimationOptionCurveEaseOut |
UIViewAnimationOptionBeginFromCurrentState
animations:^{
self.panel.alpha = 1;
self.panel.transform = CGAffineTransformIdentity;
} completion:nil];
} else {
if (!animated || UIAccessibilityIsReduceMotionEnabled()) {
self.panel.alpha = 0;
self.panel.transform = CGAffineTransformMakeScale(0.94, 0.94);
self.panel.hidden = YES;
return;
}
[UIView animateWithDuration:0.18
delay:0
options:UIViewAnimationOptionCurveEaseIn |
UIViewAnimationOptionBeginFromCurrentState
animations:^{
self.panel.alpha = 0;
self.panel.transform = CGAffineTransformMakeScale(0.96, 0.96);
} completion:^(BOOL finished) {
if (!self.panelVisible) {
self.panel.hidden = YES;
self.panel.transform = CGAffineTransformMakeScale(0.94, 0.94);
}
}];
}
}
- (void)togglePanel {
if (self.panelVisible) {
[self setPanelVisible:NO animated:YES];
} else {
if (self.running) [self stopMacro];
[self setPanelVisible:YES animated:YES];
}
[self animateBallBounce];
}
#pragma mark Auto click engine
- (void)runButtonTapped {
if (self.running) {
[self stopMacro];
} else {
[self startMacro];
}
}
- (void)startMacro {
if (self.running) return;
if (self.configuration.debugMode) {
[self flashSubtitle:@"请先退出调试模式"];
return;
}
BOOL hasEnabledPoint = NO;
for (BMMacroPoint *point in self.configuration.points) {
if (point.enabled) {
hasEnabledPoint = YES;
break;
}
}
if (!hasEnabledPoint) {
[self flashSubtitle:@"没有启用的点击键位"];
return;
}
if (![BMMacroTouchInjector isAvailable]) {
[self flashSubtitle:@"当前环境未启用点击注入"];
return;
}
self.running = YES;
[self startMacroTimer];
[self updateRunningAppearance];
[self setPanelVisible:NO animated:YES];
}
- (void)stopMacro {
if (!self.running && !self.macroTimer) return;
self.running = NO;
[self.macroTimer invalidate];
self.macroTimer = nil;
[self updateRunningAppearance];
}
- (void)startMacroTimer {
[self.macroTimer invalidate];
self.nextFireTime = 0;
self.cycleIndex = 0;
[self.independentNextFireTimes removeAllObjects];
for (NSUInteger index = 0; index < self.configuration.points.count; index++) {
[self.independentNextFireTimes addObject:@0];
}
self.macroTimer = [NSTimer timerWithTimeInterval:0.01
target:self
selector:@selector(macroTick)
userInfo:nil
repeats:YES];
[NSRunLoop.mainRunLoop addTimer:self.macroTimer forMode:NSRunLoopCommonModes];
}
- (void)macroTick {
if (!self.running || !self.window) return;
if (self.panelVisible || self.configuration.debugMode) {
[self stopMacro];
return;
}
NSMutableArray<NSNumber *> *enabledIndices = [NSMutableArray array];
for (NSUInteger index = 0; index < self.configuration.points.count; index++) {
if (self.configuration.points[index].enabled) {
[enabledIndices addObject:@(index)];
}
}
if (enabledIndices.count == 0) {
[self stopMacro];
return;
}
NSTimeInterval now = NSProcessInfo.processInfo.systemUptime;
NSTimeInterval fallbackInterval = MAX(0.02, self.configuration.intervalMs / 1000.0);
if (self.configuration.mode == BMMacroModeIndependent) {
while (self.independentNextFireTimes.count < self.configuration.points.count) {
[self.independentNextFireTimes addObject:@0];
}
for (NSNumber *number in enabledIndices) {
NSUInteger index = number.unsignedIntegerValue;
BMMacroPoint *point = self.configuration.points[index];
NSTimeInterval next = self.independentNextFireTimes[index].doubleValue;
if (now < next) continue;
self.independentNextFireTimes[index] = @(now + MAX(0.02, point.intervalMs / 1000.0));
if (![self tapPoint:point]) {
[self stopMacro];
return;
}
}
return;
}
if (now < self.nextFireTime) return;
self.nextFireTime = now + fallbackInterval;
NSNumber *selected = nil;
if (self.configuration.mode == BMMacroModeCycle) {
selected = enabledIndices[self.cycleIndex % enabledIndices.count];
self.cycleIndex++;
} else {
selected = enabledIndices.firstObject;
}
BMMacroPoint *point = self.configuration.points[selected.unsignedIntegerValue];
if (![self tapPoint:point]) [self stopMacro];
}
- (BOOL)tapPoint:(BMMacroPoint *)point {
if (!self.window || !point) return NO;
CGSize size = self.window.bounds.size;
if (size.width <= 1 || size.height <= 1) return NO;
CGPoint location = CGPointMake(point.x * size.width, point.y * size.height);
location.x = MIN(size.width - 1.0, MAX(1.0, location.x));
location.y = MIN(size.height - 1.0, MAX(1.0, location.y));
return [BMMacroTouchInjector sendTapAtPoint:location fromOverlayWindow:self.window];
}
#pragma mark Floating ball dragging
- (void)dragFloatingBall:(UIPanGestureRecognizer *)gesture {
if (!self.window) return;
CGPoint translation = [gesture translationInView:self.rootView];
CGPoint center = self.floatingBall.center;
center.x += translation.x;
center.y += translation.y;
[gesture setTranslation:CGPointZero inView:self.rootView];
CGRect limits = [self ballCenterLimits];
center.x = MIN(CGRectGetMaxX(limits), MAX(CGRectGetMinX(limits), center.x));
center.y = MIN(CGRectGetMaxY(limits), MAX(CGRectGetMinY(limits), center.y));
self.floatingBall.center = center;
if (gesture.state == UIGestureRecognizerStateEnded ||
gesture.state == UIGestureRecognizerStateCancelled ||
gesture.state == UIGestureRecognizerStateFailed) {
[self settleFloatingBall];
}
}
- (void)settleFloatingBall {
CGRect limits = [self ballCenterLimits];
CGPoint target = self.floatingBall.center;
if (CGRectGetWidth(limits) > 1.0) {
target.x = (target.x < CGRectGetMidX(limits)) ? CGRectGetMinX(limits) : CGRectGetMaxX(limits);
}
if (CGRectGetWidth(limits) > 0.5) {
self.configuration.ballNormalizedX = (target.x - CGRectGetMinX(limits)) / CGRectGetWidth(limits);
}
if (CGRectGetHeight(limits) > 0.5) {
self.configuration.ballNormalizedY = (target.y - CGRectGetMinY(limits)) / CGRectGetHeight(limits);
}
[self.configuration normalize];
[self persistConfiguration];
if (UIAccessibilityIsReduceMotionEnabled()) {
self.floatingBall.center = target;
[self layoutOverlayForce:YES];
return;
}
__weak BMMacroOverlayController *weakSelf = self;
[UIView animateWithDuration:0.22
delay:0
usingSpringWithDamping:0.86
initialSpringVelocity:0.25
options:UIViewAnimationOptionBeginFromCurrentState |
UIViewAnimationOptionAllowUserInteraction
animations:^{
weakSelf.floatingBall.center = target;
} completion:^(BOOL finished) {
[weakSelf layoutOverlayForce:YES];
}];
}
#pragma mark Macro point markers
- (void)applyMarkerAppearance:(UIView *)marker point:(BMMacroPoint *)point {
if (!marker || !point || !self.window) return;
CGSize screen = self.window.bounds.size;
CGFloat clickSize = self.configuration.clickSize;
CGFloat half = clickSize / 2.0;
marker.bounds = CGRectMake(0, 0, clickSize, clickSize);
marker.center = CGPointMake(MIN(screen.width - half, MAX(half, point.x * screen.width)),
MIN(screen.height - half, MAX(half, point.y * screen.height)));
marker.layer.cornerRadius = half;
marker.layer.shadowPath = [UIBezierPath bezierPathWithOvalInRect:marker.bounds].CGPath;
BOOL debugging = self.configuration.debugMode;
marker.layer.borderWidth = debugging ? 2.0 : 1.5;
marker.layer.borderColor = (debugging ? self.accent.CGColor
: [self.accent colorWithAlphaComponent:0.55].CGColor);
marker.layer.shadowOpacity = debugging ? 0.20 : 0.10;
marker.titleLabel.font = [UIFont systemFontOfSize:MAX(10.0, clickSize * 0.32)
weight:UIFontWeightBold];
if (debugging) {
marker.hidden = NO;
marker.userInteractionEnabled = YES;
marker.alpha = point.enabled ? MAX(0.78, self.configuration.clickOpacity) : 0.36;
} else {
marker.hidden = !point.enabled;
marker.userInteractionEnabled = NO;
marker.alpha = self.configuration.clickOpacity;
}
}
- (void)refreshPointViews {
for (UIView *view in self.pointViews) {
[view removeFromSuperview];
}
[self.pointViews removeAllObjects];
if (!self.window || !self.floatingBall) return;
NSArray<BMMacroPoint *> *points = [self.configuration.points copy];
for (NSUInteger index = 0; index < points.count; index++) {
BMMacroPoint *point = points[index];
UIButton *marker = [UIButton buttonWithType:UIButtonTypeCustom];
marker.backgroundColor = self.surface;
marker.layer.shadowColor = UIColor.blackColor.CGColor;
marker.layer.shadowRadius = 8;
marker.layer.shadowOffset = CGSizeMake(0, 3);
[marker setTitle:[NSString stringWithFormat:@"%lu", (unsigned long)index + 1]
forState:UIControlStateNormal];
[marker setTitleColor:self.accent forState:UIControlStateNormal];
marker.tag = (NSInteger)index;
marker.accessibilityLabel = [NSString stringWithFormat:@"点击键位 %lu", (unsigned long)index + 1];
[marker addGestureRecognizer:[[UIPanGestureRecognizer alloc] initWithTarget:self
action:@selector(dragPoint:)]];
[self.rootView insertSubview:marker belowSubview:self.floatingBall];
[self.pointViews addObject:marker];
[self applyMarkerAppearance:marker point:point];
}
}
- (void)updatePointMarkerFrames {
for (UIButton *marker in self.pointViews) {
NSInteger index = marker.tag;
if (index < 0 || index >= (NSInteger)self.configuration.points.count) {
marker.hidden = YES;
continue;
}
BMMacroPoint *point = self.configuration.points[(NSUInteger)index];
[self applyMarkerAppearance:marker point:point];
}
}
- (void)dragPoint:(UIPanGestureRecognizer *)gesture {
if (!self.configuration.debugMode) return;
UIView *marker = gesture.view;
if (!marker || !marker.superview) return;
CGFloat half = marker.bounds.size.width / 2.0;
CGPoint delta = [gesture translationInView:marker.superview];
CGSize size = marker.superview.bounds.size;
CGPoint center = marker.center;
center.x = MIN(size.width - half, MAX(half, center.x + delta.x));
center.y = MIN(size.height - half, MAX(half, center.y + delta.y));
marker.center = center;
[gesture setTranslation:CGPointZero inView:marker.superview];
NSInteger index = marker.tag;
if (index < 0 || index >= (NSInteger)self.configuration.points.count) return;
BMMacroPoint *point = self.configuration.points[(NSUInteger)index];
point.x = center.x / MAX(1.0, size.width);
point.y = center.y / MAX(1.0, size.height);
[point normalize];
if (gesture.state == UIGestureRecognizerStateEnded ||
gesture.state == UIGestureRecognizerStateCancelled) {
[self persistConfiguration];
if (self.currentSection == 2) {
[self reloadPageForCurrentSectionAnimated:NO];
}
}
}
#pragma mark Point mutations
- (void)appendPoint {
if (self.configuration.points.count >= kBMMaximumPointCount) return;
BMMacroPoint *point = [BMMacroPoint defaultPoint];
point.intervalMs = self.configuration.intervalMs;
NSUInteger count = self.configuration.points.count;
if (count > 0) {
CGFloat offsetX = 0.04 * (CGFloat)((NSInteger)(count % 3) - 1);
CGFloat offsetY = 0.04 * (CGFloat)((NSInteger)((count / 3) % 3) - 1);
point.x = MIN(0.9, MAX(0.1, 0.5 + offsetX));
point.y = MIN(0.9, MAX(0.1, 0.5 + offsetY));
}
[self.configuration.points addObject:point];
[self.configuration normalize];
}
- (void)addPointTapped {
if (self.currentSection == 1 && !self.configuration.debugMode) return;
if (self.configuration.points.count >= kBMMaximumPointCount) return;
[self appendPoint];
[self persistConfiguration];
[self refreshPointViews];
if (self.currentSection == 1) {
[self updateDebugControls];
} else if (self.currentSection == 2) {
[self reloadPageForCurrentSectionAnimated:NO];
}
[self layoutOverlayForce:YES];
}
- (void)removeLastPointTapped {
if (self.currentSection == 1 && !self.configuration.debugMode) return;
if (self.configuration.points.count <= 1) return;
[self.configuration.points removeLastObject];
[self persistConfiguration];
[self refreshPointViews];
[self updateDebugControls];
[self layoutOverlayForce:YES];
}
#pragma mark Persistence
- (void)persistConfiguration {
[self.configuration normalize];
[BMMacroConfigurationStore saveConfiguration:self.configuration];
}
@end
__attribute__((constructor)) static void BMMacroCompileCheckEntry(void){dispatch_async(dispatch_get_main_queue(),^{[[BMMacroOverlayController sharedController] start];});}
