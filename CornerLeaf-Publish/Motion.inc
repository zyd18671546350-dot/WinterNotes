// Monochrome, 30-point design space. Each character is clipped to the inner ring.
static void dot(double x, double y, double r) {
  [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(x - r, y - r, 2 * r, 2 * r)] fill];
}
static void stroke(NSBezierPath *p, double width) {
  p.lineWidth = width;
  p.lineCapStyle = NSLineCapStyleRound;
  p.lineJoinStyle = NSLineJoinStyleRound;
  [p stroke];
}
static void ray(double x, double y, double a, double b, double w) {
  NSBezierPath *p = [NSBezierPath bezierPath];
  [p moveToPoint:NSMakePoint(x, y)];
  [p lineToPoint:NSMakePoint(a, b)];
  stroke(p, w);
}
static void sparkle(double x, double y, double r) {
  ray(x - r, y, x + r, y, .72);
  ray(x, y - r, x, y + r, .72);
}
static void portrait(int kind, double t) {
  [NSGraphicsContext saveGraphicsState];
  [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(5.6, 5.6, 18.8, 18.8)] addClip];
  [NSColor.whiteColor set];
  double beat = sin(3 * t), b = sin(2 * t) * .55, blink = fmod(t, 4.6) > 4.43 ? .24 : 1.36;
  NSBezierPath *p = [NSBezierPath bezierPath];
  p.windingRule = NSWindingRuleEvenOdd;
  if (kind == 1) { // Dynamo: capacitor chest, aerial and alternating discharges
    ray(15, 11 + b, 15 + beat, 8 + b, 1);
    dot(15 + beat, 8 + b, 1);
    [p appendBezierPathWithRoundedRect:NSMakeRect(9.9, 10 + b, 10.2, 7.8) xRadius:2.4 yRadius:2.4];
    [p appendBezierPathWithRoundedRect:NSMakeRect(11.15, 11.6 + b, 7.7, 4.5)
                               xRadius:1.6
                               yRadius:1.6];
    [p fill];
    for (int d = -1; d <= 1; d += 2) {
      ray(15 + d * 1.65, 13.15 + b, 15 + d * 1.65, 13.15 + b + blink, 1.14);
      double y = 11.5 + d * sin(5 * t), x = 15 + d * 7;
      NSBezierPath *z = [NSBezierPath bezierPath];
      [z moveToPoint:NSMakePoint(x, y)];
      [z lineToPoint:NSMakePoint(x - d * 1.3, y + 2.7)];
      [z lineToPoint:NSMakePoint(x + d * .9, y + 2.3)];
      [z lineToPoint:NSMakePoint(x - d * .5, y + 5.6)];
      stroke(z, .84);
      dot(15 + d * 5, 19.9 + d * b, 1.12);
    }
    NSBezierPath *q =
        [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(11, 18.7 + b, 8, 6) xRadius:2 yRadius:2];
    q.windingRule = NSWindingRuleEvenOdd;
    [q appendBezierPathWithRect:NSMakeRect(13, 20.1 + b, 4, 1)];
    [q fill];
  } else if (kind == 2) { // Lantern keeper: pointed hood, open sleeves and two dancing flames
    [p moveToPoint:NSMakePoint(10, 16 + b)];
    [p curveToPoint:NSMakePoint(17.7 + beat, 7.4)
        controlPoint1:NSMakePoint(10, 12)
        controlPoint2:NSMakePoint(12, 8)];
    [p curveToPoint:NSMakePoint(20, 16 + b)
        controlPoint1:NSMakePoint(15, 10)
        controlPoint2:NSMakePoint(20, 11)];
    [p curveToPoint:NSMakePoint(10, 16 + b)
        controlPoint1:NSMakePoint(20, 19.7)
        controlPoint2:NSMakePoint(10, 19.7)];
    [p closePath];
    oval(p, 15, 14.9 + b, 7.3, 4.9);
    [p fill];
    for (int d = -1; d <= 1; d += 2) {
      ray(15 + 1.55 * d, 14.45 + b, 15 + 1.55 * d, 14.45 + b + .75 * blink, 1);
      ray(15 + 2 * d, 21, 15 + 5.7 * d, 17.8 + d * b, 1.9);
      double x = 15 + d * 6.58, y = 15.8 + d * b;
      NSBezierPath *f = [NSBezierPath bezierPath];
      [f moveToPoint:NSMakePoint(x, y - 4.9 + beat * d * .85)];
      [f curveToPoint:NSMakePoint(x, y)
          controlPoint1:NSMakePoint(x - 3, y - 1.3)
          controlPoint2:NSMakePoint(x - 1, y)];
      [f curveToPoint:NSMakePoint(x, y - 4.9 + beat * d * .85)
          controlPoint1:NSMakePoint(x + 2.5, y - .2)
          controlPoint2:NSMakePoint(x + .7 * sin(7 * t), y - 3.2)];
      [f fill];
    }
    [NSBezierPath fillRect:NSMakeRect(12.3, 19.3 + b, 5.4, 5)];
  } else if (kind == 3) { // Bloom: a watering can sprout
    ray(15, 13 + b, 15 + beat, 9.5 + b, 1);
    for (int d = -1; d <= 1; d += 2) {
      double x = 15 + beat, y = 10 + b;
      NSBezierPath *l = [NSBezierPath bezierPath];
      [l moveToPoint:NSMakePoint(x, y)];
      [l curveToPoint:NSMakePoint(x + 4.3 * d, y - 1.5 + d * b)
          controlPoint1:NSMakePoint(x + d, y - 2.3)
          controlPoint2:NSMakePoint(x + 3 * d, y - 2.2)];
      [l curveToPoint:NSMakePoint(x, y)
          controlPoint1:NSMakePoint(x + 3 * d, y + .7)
          controlPoint2:NSMakePoint(x + d, y + 1)];
      [l fill];
      sparkle(15 + 7 * d, 14 + d * beat, 1 + d * .36 * beat);
    }
    [p appendBezierPathWithRoundedRect:NSMakeRect(9.6, 12 + b, 10.8, 7.4) xRadius:3.5 yRadius:3.5];
    for (int d = -1; d <= 1; d += 2)
      oval(p, 15 + 2 * d, 15.4 + b, 1.2, blink);
    [p fill];
    ray(11, 20.6 + b, 19, 20.6 + b, 1.4);
    [NSBezierPath fillRect:NSMakeRect(12, 21.6 + b, 6, 3)];
  } else if (kind == 4) { // Drifting jellyfish
    double x = 15 + sin(t);
    [p moveToPoint:NSMakePoint(x - 6, 16 + b)];
    [p curveToPoint:NSMakePoint(x + 6, 16 + b)
        controlPoint1:NSMakePoint(x - 6, 6 + b)
        controlPoint2:NSMakePoint(x + 6, 6 + b)];
    [p closePath];
    for (int d = -1; d <= 1; d += 2) {
      oval(p, x + d * 2, 13.5 + b, 1.3, blink);
      dot(15 + d * 7, 18 - fmod(t * 2 + 3 * d + 6, 8), .62);
    }
    [p fill];
    for (int j = -2; j <= 2; j++) {
      double a = x + 2.2 * j, u = sin(3 * t + j);
      NSBezierPath *q = [NSBezierPath bezierPath];
      [q moveToPoint:NSMakePoint(a, 16 + b)];
      [q curveToPoint:NSMakePoint(a + u, 22 - abs(j) + b)
          controlPoint1:NSMakePoint(a + u * 2, 18 + b)
          controlPoint2:NSMakePoint(a - u, 19 + b)];
      stroke(q, 1.1);
    }
  } else if (kind == 5) { // Stargazer
    oval(p, 15, 14 + b, 12, 12);
    oval(p, 15, 14 + b, 9.6, 9.6);
    [p fill];
    oval(p = [NSBezierPath bezierPath], 15, 14 + b, 7.8, 5.1);
    p.windingRule = NSWindingRuleEvenOdd;
    for (int d = -1; d <= 1; d += 2) {
      oval(p, 15 + 1.65 * d + beat * .55, 14 + b, 1.2, blink);
      ray(15 + 6 * d, 13 + b, 15 + 6 * d, 15 + b, 1.7);
    }
    [p fill];
    ray(12, 22 + b, 18, 22 + b, 3.1);
    sparkle(15 + 7 * cos(t * 1.6), 15 + 6 * sin(t * 1.6), 1.23);
  } else { // Clockwork sun and orbiting moon
    oval(p, 15, 15, 7.9, 7.9);
    oval(p, 15, 15, 4.6, 4.6);
    [p fill];
    dot(15, 15, 1.05);
    for (int j = 0; j < 8; j++) {
      double a = t * .5 + j * M_PI / 4;
      ray(15 + 5.4 * cos(a), 15 + 5.4 * sin(a), 15 + 6.6 * cos(a), 15 + 6.6 * sin(a), .95);
    }
    dot(15 + 8 * cos(2 * t), 15 + 8 * sin(2 * t), 1.28);
  }
  [NSGraphicsContext restoreGraphicsState];
}
