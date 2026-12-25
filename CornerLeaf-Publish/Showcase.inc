// 为文档生成示例，所有数据都在测试进程的临时目录内。
[query setStringValue:@""];
NSArray *examples = @[
  @"周末的面包房\n买一条酸种面包，带上相机。", @"阅读摘记\n一页书，一杯咖啡。",
  @"散步路线\n从河边走到旧书店。",
  @"把灵感留在桌面\n- [x] 选一枚动态图标\n- [x] 把今天的清单钉在桌面\n- [ ] 去楼下晒十分钟太阳"
];
for (NSUInteger k = 0; k < cards.count; k++) {
  Owner *note = cards[k];
  note->editor.string = examples[k % 4];
  [note save];
  [prefs setObject:[NSDate.date dateByAddingTimeInterval:-(double)(cards.count - 1 - k) * 86400]
            forKey:[note->key stringByAppendingString:@"date"]];
}
Owner *demo = cards.lastObject;
[demo show];
[demo->win setContentSize:NSMakeSize(360, 174)];
[(WinterButton *)demo->win.contentView.subviews.firstObject applyDesign:1];
demo->editor.selectedRange = NSMakeRange(0, 0);
[browser all:nil];
visitNote(demo);
for (NSView *view in @[ demo->win.contentView, library.contentView ]) {
  [view layoutSubtreeIfNeeded];
  NSBitmapImageRep *buffer = [view bitmapImageRepForCachingDisplayInRect:view.bounds];
  [view cacheDisplayInRect:view.bounds toBitmapImageRep:buffer];
  [[buffer representationUsingType:NSBitmapImageFileTypePNG properties:@{}]
      writeToFile:[dir stringByAppendingPathComponent:view == library.contentView ? @"library.png"
                                                                                  : @"note.png"]
       atomically:YES];
}
for (int j = 0; j < 60; j++) {
  @autoreleasepool {
    NSBitmapImageRep *canvas =
        [[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL
                                                pixelsWide:1080
                                                pixelsHigh:180
                                             bitsPerSample:8
                                           samplesPerPixel:4
                                                  hasAlpha:YES
                                                  isPlanar:NO
                                            colorSpaceName:NSDeviceRGBColorSpace
                                               bytesPerRow:0
                                              bitsPerPixel:0];
    [NSGraphicsContext saveGraphicsState];
    NSGraphicsContext.currentContext = [NSGraphicsContext graphicsContextWithBitmapImageRep:canvas];
    [rgb(0x222432) setFill];
    NSRectFill(NSMakeRect(0, 0, 1080, 180));
    for (int k = 1; k <= 6; k++) {
      [NSGraphicsContext saveGraphicsState];
      NSAffineTransform *tr = [NSAffineTransform transform];
      [tr translateXBy:180 * (k - 1) yBy:180];
      [tr scaleXBy:6 yBy:-6];
      [tr concat];
      NSBezierPath *ring =
          [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(5.55, 5.55, 18.9, 18.9)];
      [NSColor.whiteColor setStroke];
      ring.lineWidth = 1.1;
      [ring stroke];
      portrait(k, j * M_PI / 30);
      [NSGraphicsContext restoreGraphicsState];
    }
    [NSGraphicsContext restoreGraphicsState];
    [[canvas representationUsingType:NSBitmapImageFileTypePNG properties:@{}]
        writeToFile:[dir stringByAppendingPathComponent:[NSString
                                                            stringWithFormat:@"frame%02d.png", j]]
         atomically:YES];
  }
}
