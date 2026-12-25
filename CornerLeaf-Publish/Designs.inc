static NSArray *badgeNames(void) {
  return @[
    @"圣诞树 · 飘雪", @"电弧机甲", @"掌火人", @"发芽精灵", @"浮游水母", @"观星员", @"日月轨道"
  ];
}
static NSInteger badgeChoice(void) { return 0; }
static void oval(NSBezierPath *p, double x, double y, double w, double h) {
  [p appendBezierPathWithOvalInRect:NSMakeRect(x - w / 2, y - h / 2, w, h)];
}
