- (NSInteger)design {
  NSNumber *n = [prefs objectForKey:self.designKey];
  return n && n.unsignedIntegerValue < badgeNames().count ? n.integerValue : badgeChoice();
}
- (void)applyDesign:(NSInteger)n {
  [prefs setInteger:n forKey:self.designKey];
  [self refreshBadge:nil];
}
- (void)nextDesign {
  [self applyDesign:(self.design + 1) % badgeNames().count];
}
- (void)changeBadge:(NSMenuItem *)item {
  [self applyDesign:item.tag];
}
- (void)refreshBadge:(NSNotification *)n {
  [self.snow invalidate];
  self.snow = nil;
  [self setNeedsDisplay:YES];
  if (!self.window)
    return;
  __weak WinterButton *weak = self;
  self.snow = [NSTimer
      scheduledTimerWithTimeInterval:1. / 15
                             repeats:YES
                               block:^(NSTimer *t) {
                                 WinterButton *b = weak;
                                 if (!b) {
                                   [t invalidate];
                                   return;
                                 }
                                 if (b.window.visible &&
                                     (b.window.occlusionState & NSWindowOcclusionStateVisible) &&
                                     !NSWorkspace.sharedWorkspace
                                          .accessibilityDisplayShouldReduceMotion)
                                   [b setNeedsDisplay:YES];
                               }];
  self.snow.tolerance = .012;
}
- (void)viewDidMoveToWindow {
  [super viewDidMoveToWindow];
  [self refreshBadge:nil];
}
- (NSMenu *)menuForEvent:(NSEvent *)e {
  return [self badgeMenu];
}
- (NSMenu *)badgeMenu {
  NSMenu *m = [NSMenu new];
  m.autoenablesItems = NO;
  [m addItemWithTitle:@"更换图标 · 仅此便签" action:nil keyEquivalent:@""].enabled = NO;
  for (NSInteger i = 0; i < badgeNames().count; i++) {
    NSMenuItem *a =
        [m addItemWithTitle:badgeNames()[i] action:@selector(changeBadge:) keyEquivalent:@""];
    a.tag = i;
    a.target = self;
    a.state = self.design == i;
    NSImage *im = [NSImage imageWithSize:NSMakeSize(24, 24)
                                 flipped:YES
                          drawingHandler:^BOOL(NSRect r) {
                            NSAffineTransform *t = [NSAffineTransform transform];
                            [t scaleBy:.8];
                            [t concat];
                            NSBezierPath *ring = [NSBezierPath
                                bezierPathWithOvalInRect:NSMakeRect(5.55, 5.55, 18.9, 18.9)];
                            ring.lineWidth = 1.1;
                            [NSColor.whiteColor setStroke];
                            [ring stroke];
                            if (i)
                              portrait((int)i, 0);
                            else {
                              [NSColor.whiteColor setFill];
                              for (int j = 0; j < 3; j++) {
                                NSBezierPath *tree = [NSBezierPath bezierPath];
                                [tree moveToPoint:NSMakePoint(15, 8.6 + j * 3)];
                                [tree lineToPoint:NSMakePoint(18 + j, 14 + j * 3)];
                                [tree lineToPoint:NSMakePoint(12 - j, 14 + j * 3)];
                                [tree fill];
                              }
                              NSRectFill(NSMakeRect(14, 19, 2, 5));
                            }
                            return YES;
                          }];
    im.template = YES;
    a.image = im;
  }
  return m;
}
- (void)rightMouseDown:(NSEvent *)e {
  [NSMenu popUpContextMenu:[self menuForEvent:e] withEvent:e forView:self];
}
- (void)mouseDown:(NSEvent *)e {
  if (e.modifierFlags & NSEventModifierFlagControl)
    [self rightMouseDown:e];
  else if (e.modifierFlags & NSEventModifierFlagOption)
    [self nextDesign];
  else
    [super mouseDown:e];
}
