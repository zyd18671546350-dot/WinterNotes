static void showAll(void) {
  NSMutableArray<Owner *> *active = [NSMutableArray new];
  NSScreen *screen = NSScreen.mainScreen;
  for (NSScreen *s in NSScreen.screens)
    if (NSPointInRect(NSEvent.mouseLocation, s.frame))
      screen = s;
  NSRect area = NSInsetRect(screen.visibleFrame, 12, 12);
  BOOL arrange = NO;
  for (Owner *c in cards) {
    if ([prefs boolForKey:[c->key stringByAppendingString:@"archive"]])
      continue;
    if ([prefs boolForKey:[c->key stringByAppendingString:@"hidden"]])
      continue;
    NSRect f = c->win.frame;
    if (!NSContainsRect(screen.visibleFrame, f))
      arrange = YES;
    for (Owner *other in active)
      if (NSIntersectsRect(other->win.frame, f))
        arrange = YES;
    [active addObject:c];
  }
  NSInteger n = active.count;
  if (!n)
    return;
  NSInteger cols = MIN(n, MAX(1, (NSInteger)floor((area.size.width + 12) / 382)));
  NSInteger rows = (n + cols - 1) / cols;
  while (rows * 157 > area.size.height && cols < n && (cols + 1) * 286 <= area.size.width) {
    cols++;
    rows = (n + cols - 1) / cols;
  }
  CGFloat w = MIN(370, MAX(274, (area.size.width + 12) / cols - 12)),
          h = MIN(274, MAX(145, (area.size.height + 12) / rows - 12));
  for (NSInteger i = 0; i < n; i++) {
    Owner *c = active[i];
    if (arrange) {
      CGFloat x = NSMaxX(area) - w - (i % cols) * (w + 12);
      CGFloat y =
          NSMinY(area) + (i / cols) * MIN(h + 12, (area.size.height - h) / MAX(1, rows - 1));
      [c->win setFrame:NSMakeRect(x, y, w, h) display:YES];
    }
    [c show];
  }
}
static void hideAll(void) {
  for (Owner *c in cards)
    if (c->win.visible) {
      [prefs setBool:YES forKey:[c->key stringByAppendingString:@"folded"]];
      [c->win orderOut:nil];
    }
}
static int cornerAt(NSRect a, NSPoint p) {
  CGFloat dx = NSMaxX(a) - p.x, dy = NSMaxY(a) - p.y;
  if (dx < 0 || dy < 0 || p.y < NSMinY(a))
    return 0;
  if (dx <= 8 && dy <= 8)
    return -1;
  return dx <= 4 && p.y < NSMinY(a) + 4 ? 1 : 0;
}
