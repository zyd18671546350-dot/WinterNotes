@interface CleanLayout : NSLayoutManager
@end
@implementation CleanLayout
- (void)drawGlyphsForGlyphRange:(NSRange)range atPoint:(NSPoint)point {
  NSUInteger start = range.location;
  for (NSUInteger i = start; i < NSMaxRange(range); i++) {
    NSUInteger k = [self characterIndexForGlyphAtIndex:i];
    if (k >= self.textStorage.length ||
        ![self.textStorage attribute:@"NotesMarker" atIndex:k effectiveRange:NULL])
      continue;
    if (i > start)
      [super drawGlyphsForGlyphRange:NSMakeRange(start, i - start) atPoint:point];
    start = i + 1;
  }
  if (start < NSMaxRange(range))
    [super drawGlyphsForGlyphRange:NSMakeRange(start, NSMaxRange(range) - start) atPoint:point];
}
@end
static NSRegularExpression *bullets(void) {
  static NSRegularExpression *r;
  if (!r)
    r = [NSRegularExpression regularExpressionWithPattern:@"(?m)^(?:    )*[-*+•] (?!\\[[ xX]\\] )"
                                                  options:0
                                                    error:nil];
  return r;
}
#include "Designs.inc"
#include "Motion.inc"
@interface WinterButton : NSButton
@property NSTimer *snow;
@property(copy) NSString *designKey;
@end
@implementation WinterButton
#include "Picker.inc"
- (void)drawRect:(NSRect)dirty {
  [NSGraphicsContext saveGraphicsState];
  NSAffineTransform *tr = [NSAffineTransform transform];
  if (!self.isFlipped) {
    [tr translateXBy:0 yBy:30];
    [tr scaleXBy:1 yBy:-1];
  }
  if (self.highlighted) {
    [tr translateXBy:1.5 yBy:1.5];
    [tr scaleBy:.9];
  }
  [tr concat];
  NSBezierPath *ring = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(5.55, 5.55, 18.9, 18.9)];
  [NSColor.whiteColor setStroke];
  ring.lineWidth = 1.1;
  [ring stroke];
  if (self.design) {
    portrait((int)self.design, NSWorkspace.sharedWorkspace.accessibilityDisplayShouldReduceMotion
                                   ? 0
                                   : NSProcessInfo.processInfo.systemUptime);
    [NSGraphicsContext restoreGraphicsState];
    return;
  }
  NSPoint points[] = {{15, 9.8},     {17.65, 13.6}, {16.45, 13.6}, {18.65, 16.6},
                      {17.15, 16.6}, {19.6, 19.8},  {10.4, 19.8},  {12.85, 16.6},
                      {11.35, 16.6}, {13.55, 13.6}, {12.35, 13.6}};
  NSBezierPath *tree = [NSBezierPath bezierPath];
  tree.lineWidth = 1.05;
  tree.lineJoinStyle = NSLineJoinStyleRound;
  tree.lineCapStyle = NSLineCapStyleRound;
  [tree moveToPoint:points[0]];
  for (int i = 1; i < 11; i++)
    [tree lineToPoint:points[i]];
  [tree closePath];
  [NSColor.whiteColor setFill];
  [tree fill];
  [tree stroke];
  NSBezierPath *trunk = [NSBezierPath bezierPath];
  [trunk moveToPoint:NSMakePoint(13.95, 19.4)];
  [trunk lineToPoint:NSMakePoint(16.05, 19.4)];
  [trunk curveToPoint:NSMakePoint(16.85, 24.28)
        controlPoint1:NSMakePoint(16.05, 21.6)
        controlPoint2:NSMakePoint(16.15, 23.4)];
  [trunk lineToPoint:NSMakePoint(13.15, 24.28)];
  [trunk curveToPoint:NSMakePoint(13.95, 19.4)
        controlPoint1:NSMakePoint(13.85, 23.4)
        controlPoint2:NSMakePoint(13.95, 21.6)];
  [trunk closePath];
  [trunk fill];
  [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(6.6, 6.6, 16.8, 16.8)] addClip];
  double t = NSWorkspace.sharedWorkspace.accessibilityDisplayShouldReduceMotion
                 ? 0
                 : NSProcessInfo.processInfo.systemUptime;
  for (int i = 0; i < 6; i++) {
    double u = fmod(t * (.16 + .012 * (i % 3)) + i * .417 + .07, 1);
    double x = 15 + (i % 2 ? 1 : -1) * (3.2 + 3.5 * u + .45 * sin(t * 1.35 + i)),
           y = 6.8 + 13.9 * u;
    double alpha = MIN(1, MIN(u, 1 - u) * 6);
    NSColor *white = [NSColor.whiteColor colorWithAlphaComponent:alpha];
    [white set];
    if (i % 3 == 0) {
      NSBezierPath *flake = [NSBezierPath bezierPath];
      flake.lineWidth = .58;
      flake.lineCapStyle = NSLineCapStyleRound;
      for (int j = 0; j < 3; j++) {
        double a = j * M_PI / 3 + t * .22, dx = cos(a) * 1.04, dy = sin(a) * 1.04;
        [flake moveToPoint:NSMakePoint(x - dx, y - dy)];
        [flake lineToPoint:NSMakePoint(x + dx, y + dy)];
      }
      [flake stroke];
    } else
      [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(x - .53, y - .53, 1.06, 1.06)] fill];
  }
  [NSGraphicsContext restoreGraphicsState];
}
@end
