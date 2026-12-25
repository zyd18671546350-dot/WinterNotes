static NSString *displayTitle(NSString *s) {
  return [[s stringByReplacingOccurrencesOfString:@"(?m)^(?:    )*[-*+] \\[ \\] "
                                       withString:@"○  "
                                          options:NSRegularExpressionSearch
                                            range:NSMakeRange(0, s.length)]
      stringByReplacingOccurrencesOfString:@"- [x] "
                                withString:@"✓  "];
}
static NSRegularExpression *checks(void) {
  static NSRegularExpression *re;
  if (!re)
    re = [NSRegularExpression regularExpressionWithPattern:@"(?m)^(?:    )*[-*+] \\[[ xX]\\] "
                                                   options:0
                                                     error:nil];
  return re;
}
@interface Paper : NSTextView
@property(weak) NSButton *sizeButton;
@property CGFloat inputSize;
@property BOOL boldMode;
- (void)format:(id)sender;
- (void)syncSize;
@end
static CGFloat bodySize(NSFont *f) { return f.pointSize >= 10 ? f.pointSize : 14; }
