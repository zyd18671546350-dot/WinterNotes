#include "Drawing.inc"
#include "Typography.inc"
static void style(NSTextView *v) {
  if (v.hasMarkedText)
    return;
  if (![v.layoutManager isKindOfClass:CleanLayout.class])
    [v.textContainer replaceLayoutManager:[CleanLayout new]];
  NSTextStorage *t = v.textStorage;
  NSString *s = t.string;
  [t beginEditing];
  NSDictionary *plain = @{
    NSFontAttributeName : [NSFont systemFontOfSize:14],
    NSForegroundColorAttributeName : NSColor.labelColor
  };
  NSRange all = NSMakeRange(0, s.length);
  [t removeAttribute:@"NotesMarker" range:all];
  [t enumerateAttribute:NSFontAttributeName
                inRange:all
                options:0
             usingBlock:^(NSFont *f, NSRange r, BOOL *stop) {
               [t addAttribute:NSFontAttributeName
                         value:(([[NSFontManager sharedFontManager] traitsOfFont:f] &
                                 NSBoldFontMask)
                                    ? [NSFont boldSystemFontOfSize:bodySize(f)]
                                    : [NSFont systemFontOfSize:bodySize(f)])
                         range:r];
             }];
  [t addAttribute:NSForegroundColorAttributeName value:NSColor.labelColor range:all];
  [t removeAttribute:NSBackgroundColorAttributeName range:all];
  NSArray *patterns = @[
    @"(?m)^(#{1,3}) .+$", @"(?m)^(?:[-*+] |[0-9]+[.] |• )(?:\\[[ xX]\\] )?",
    @"\\*\\*[^*\\n]+\\*\\*", @"`[^`\\n]+`", @"(?m)^> .+$"
  ];
  for (NSInteger i = 0; i < patterns.count; i++) {
    NSRegularExpression *re =
        [NSRegularExpression regularExpressionWithPattern:patterns[i] options:0 error:nil];
    for (NSTextCheckingResult *m in [re matchesInString:s options:0 range:all]) {
      NSRange r = m.range;
      if (i == 0 || i == 2)
        [t enumerateAttribute:NSFontAttributeName
                      inRange:r
                      options:0
                   usingBlock:^(NSFont *f, NSRange sub, BOOL *stop) {
                     CGFloat size = bodySize(f);
                     if (i == 0 && size == 14)
                       size = 26 - 2 * [m rangeAtIndex:1].length;
                     [t addAttribute:NSFontAttributeName
                               value:[NSFont boldSystemFontOfSize:size]
                               range:sub];
                   }];
      if (i == 4)
        [t addAttribute:NSForegroundColorAttributeName value:NSColor.systemTealColor range:r];
      if (i == 3) {
        [t addAttribute:NSFontAttributeName
                  value:[NSFont monospacedSystemFontOfSize:14 weight:NSFontWeightRegular]
                  range:r];
        [t addAttribute:NSBackgroundColorAttributeName value:NSColor.quaternaryLabelColor range:r];
      }
      if (i == 0 || i == 2 || i == 3) {
        NSUInteger n = i == 0 ? [m rangeAtIndex:1].length : i == 2 ? 2 : 1;
        NSDictionary *small = @{
          @"NotesMarker" : @YES,
          NSFontAttributeName : [NSFont systemFontOfSize:2],
          NSForegroundColorAttributeName : NSColor.tertiaryLabelColor
        };
        [t addAttributes:small range:NSMakeRange(r.location, n)];
        if (i)
          [t addAttributes:small range:NSMakeRange(NSMaxRange(r) - n, n)];
      }
    }
  }
  [t enumerateAttribute:NSAttachmentAttributeName
                inRange:all
                options:0
             usingBlock:^(id obj, NSRange range, BOOL *stop) {
               NSTextAttachment *a = obj;
               if (!a)
                 return;
               NSImage *im = [(NSTextAttachmentCell *)a.attachmentCell image];
               if (!im || im.size.width <= 0)
                 return;
               CGFloat scale = MIN(1, MIN(280 / im.size.width, 300 / MAX(1, im.size.height)));
               if (scale < 1) {
                 NSImage *thumb = [im copy];
                 thumb.size = NSMakeSize(im.size.width * scale, im.size.height * scale);
                 a.attachmentCell = [[NSTextAttachmentCell alloc] initImageCell:thumb];
               }
             }];
  for (NSTextCheckingResult *m in [bullets() matchesInString:s options:0 range:all]) {
    [t addAttributes:@{
      @"NotesMarker" : @YES,
      NSFontAttributeName : [NSFont monospacedSystemFontOfSize:16 weight:NSFontWeightRegular]
    }
               range:m.range];
  }
  for (NSTextCheckingResult *m in [checks() matchesInString:s options:0 range:all]) {
    [t addAttributes:@{
      @"NotesMarker" : @YES,
      NSForegroundColorAttributeName : NSColor.clearColor,
      NSFontAttributeName : [NSFont monospacedSystemFontOfSize:6.5 weight:NSFontWeightRegular]
    }
               range:m.range];
    if (NSMaxRange(m.range) == s.length || [s characterAtIndex:NSMaxRange(m.range)] == '\n') {
      [t addAttribute:NSFontAttributeName
                value:[NSFont systemFontOfSize:14]
                range:NSMakeRange(NSMaxRange(m.range) - 1, 1)];
    }
  }
  [t endEditing];
  Paper *paper = (Paper *)v;
  CGFloat sz =
      paper.inputSize ?: (s.length ? bodySize(v.typingAttributes[NSFontAttributeName]) : 14);
  v.typingAttributes = sz == 14 ? plain : @{
    NSFontAttributeName : [NSFont systemFontOfSize:sz],
    NSForegroundColorAttributeName : NSColor.labelColor
  };
  if (paper.boldMode)
    v.typingAttributes = @{
      NSFontAttributeName : [NSFont boldSystemFontOfSize:sz],
      NSForegroundColorAttributeName : NSColor.labelColor
    };
  [paper syncSize];
  [v setNeedsDisplay:YES];
}
@interface FormatButton : NSButton
@property BOOL activeFormat;
@end
@implementation FormatButton
- (void)drawRect:(NSRect)dirty {
  if (self.activeFormat) {
    CGFloat edge = MIN(24, MIN(NSWidth(self.bounds), NSHeight(self.bounds)));
    NSRect tile = NSMakeRect(round(NSMidX(self.bounds) - edge / 2),
                             round(NSMidY(self.bounds) - edge / 2), edge, edge);
    [[NSColor.labelColor colorWithAlphaComponent:.16] setFill];
    [[NSBezierPath bezierPathWithRoundedRect:tile xRadius:6 yRadius:6] fill];
  }
  [super drawRect:dirty];
}
@end
@implementation Paper
- (void)paste:(id)sender {
  NSPasteboard *p = NSPasteboard.generalPasteboard;
  if ([p availableTypeFromArray:@[ NSPasteboardTypePNG, NSPasteboardTypeTIFF ]]) {
    NSImage *img = [[NSImage alloc] initWithPasteboard:p];
    if (img && img.size.width > 0) {
      CGFloat scale = MIN(1, MIN(280 / img.size.width, 300 / MAX(1, img.size.height)));
      NSSize size = NSMakeSize(img.size.width * scale, img.size.height * scale);
      NSTextAttachment *a =
          [[NSTextAttachment alloc] initWithData:img.TIFFRepresentation ofType:@"public.tiff"];
      a.bounds = NSMakeRect(0, 0, size.width, size.height);
      NSImage *thumb = [img copy];
      thumb.size = size;
      a.attachmentCell = [[NSTextAttachmentCell alloc] initImageCell:thumb];
      [self insertText:[NSAttributedString attributedStringWithAttachment:a]
          replacementRange:self.selectedRange];
      return;
    }
  }
  NSString *s = [p stringForType:NSPasteboardTypeString];
  if (s)
    [self insertText:s replacementRange:self.selectedRange];
  else
    [super paste:sender];
}
- (void)insertNewline:(id)sender {
  NSRange sel = self.selectedRange;
  if (sel.length) {
    [super insertNewline:sender];
    return;
  }
  NSUInteger start = [self.string lineRangeForRange:sel].location;
  NSString *line = [self.string substringWithRange:NSMakeRange(start, sel.location - start)];
  NSRange r = [line rangeOfString:@"^([-*+] (\\[[ xX]\\] )?|[0-9]+[.] |• )"
                          options:NSRegularExpressionSearch];
  if (!r.length) {
    [super insertNewline:sender];
    return;
  }
  if (r.length == line.length) {
    [self insertText:@"" replacementRange:NSMakeRange(start, r.length)];
    return;
  }
  NSString *p = [line substringWithRange:r];
  if (p.integerValue > 0)
    p = [NSString stringWithFormat:@"%ld. ", (long)p.integerValue + 1];
  else if ([p containsString:@"["])
    p = @"- [ ] ";
  [self insertText:[@"\n" stringByAppendingString:p] replacementRange:sel];
}
- (void)format:(id)sender {
  [self.window makeFirstResponder:self];
  NSInteger i = [sender tag];
  NSRange r = self.selectedRange;
  if (i == 0) {
    if (!r.length) {
      self.boldMode = !self.boldMode;
      CGFloat z = self.currentSize;
      self.typingAttributes = @{
        NSFontAttributeName : self.boldMode ? [NSFont boldSystemFontOfSize:z]
                                            : [NSFont systemFontOfSize:z],
        NSForegroundColorAttributeName : NSColor.labelColor
      };
      [self syncSize];
      return;
    }
    NSMutableAttributedString *a = [[self.textStorage attributedSubstringFromRange:r] mutableCopy];
    BOOL isBold = NO;
    for (NSUInteger k = 0; k < a.length; k++) {
      if ([a attribute:@"NotesMarker" atIndex:k effectiveRange:NULL])
        continue;
      isBold = ([[NSFontManager sharedFontManager]
                    traitsOfFont:[a attribute:NSFontAttributeName atIndex:k effectiveRange:NULL]] &
                NSBoldFontMask) != 0;
      break;
    }
    [a enumerateAttribute:NSFontAttributeName
                  inRange:NSMakeRange(0, a.length)
                  options:0
               usingBlock:^(NSFont *f, NSRange sub, BOOL *stop) {
                 [a addAttribute:NSFontAttributeName
                           value:isBold ? [NSFont systemFontOfSize:bodySize(f)]
                                        : [NSFont boldSystemFontOfSize:bodySize(f)]
                           range:sub];
               }];
    if ([self shouldChangeTextInRange:r replacementString:nil]) {
      [self.textStorage replaceCharactersInRange:r withAttributedString:a];
      [self didChangeText];
      self.selectedRange = r;
    }
    return;
  }
  if (i < 2) {
    NSString *mark = i ? @"`" : @"**";
    NSString *body = [self.string substringWithRange:r];
    if (r.length && r.location >= mark.length &&
        NSMaxRange(r) + mark.length <= self.string.length &&
        [[self.string substringWithRange:NSMakeRange(r.location - mark.length, mark.length)]
            isEqual:mark] &&
        [[self.string substringWithRange:NSMakeRange(NSMaxRange(r), mark.length)] isEqual:mark]) {
      [self insertText:[self.textStorage attributedSubstringFromRange:r]
          replacementRange:NSMakeRange(r.location - mark.length, r.length + 2 * mark.length)];
      self.selectedRange = NSMakeRange(r.location - mark.length, body.length);
      return;
    }
    if (!body.length)
      body = i ? @"代码" : @"粗体";
    NSMutableAttributedString *wrapped = [[NSMutableAttributedString alloc] initWithString:mark];
    [wrapped appendAttributedString:r.length ? [self.textStorage attributedSubstringFromRange:r]
                                             : [[NSAttributedString alloc] initWithString:body]];
    [wrapped appendAttributedString:[[NSAttributedString alloc] initWithString:mark]];
    [self insertText:wrapped replacementRange:r];
    self.selectedRange = NSMakeRange(r.location + mark.length, body.length);
    return;
  }
  r = [self.string lineRangeForRange:r];
  NSString *s = [self.string substringWithRange:r];
  BOOL end = [s hasSuffix:@"\n"];
  if (end)
    s = [s substringToIndex:s.length - 1];
  NSMutableArray *lines = [[s componentsSeparatedByString:@"\n"] mutableCopy];
  NSMutableAttributedString *updated =
      [[self.textStorage attributedSubstringFromRange:r] mutableCopy];
  NSUInteger offset = 0;
  for (int j = 0; j < lines.count; j++) {
    NSString *prefix = i == 2   ? @"# "
                       : i == 3 ? @"- "
                       : i == 4 ? [NSString stringWithFormat:@"%d. ", j + 1]
                                : @"- [ ] ";
    NSString *line = lines[j];
    NSRange old = [line rangeOfString:@"^(#{1,3} |[-*+] (\\[[ xX]\\] )?|[0-9]+[.] )"
                              options:NSRegularExpressionSearch];
    NSString *replacement =
        old.length && [[line substringWithRange:old] isEqual:prefix] ? @"" : prefix;
    [updated replaceCharactersInRange:NSMakeRange(offset, old.length) withString:replacement];
    offset += line.length - old.length + replacement.length + 1;
  }
  [self insertText:updated replacementRange:r];
}
#include "Controls.inc"
- (NSMenu *)menuForEvent:(NSEvent *)e {
  NSMenu *m = [[super menuForEvent:e] copy] ?: [NSMenu new];
  NSArray *names = @[ @"粗体", @"行内代码", @"标题", @"项目列表", @"编号列表", @"待办列表" ];
  [m insertItem:NSMenuItem.separatorItem atIndex:0];
  for (int i = 5; i >= 0; i--) {
    NSMenuItem *a =
        [m insertItemWithTitle:names[i] action:@selector(format:) keyEquivalent:@"" atIndex:0];
    a.target = self;
    a.tag = i;
  }
  return m;
}
@end
@interface Tools : NSStackView
@end
@implementation Tools
- (void)layout {
  [super layout];
}
@end
static NSStackView *tools(NSView *parent, NSTextView *target, NSRect f) {
  NSStackView *bar = [[Tools alloc] initWithFrame:f];
  bar.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  bar.distribution = NSStackViewDistributionFillEqually;
  bar.spacing = 1;
  NSArray *names = @[ @"textformat.size", @"bold", @"list.bullet", @"list.number", @"checklist" ];
  NSArray *labels = @[ @"字号", @"加粗", @"项目列表", @"编号列表", @"待办清单" ];
  for (int i = 0; i < 5; i++) {
    NSImage *im = [[NSImage imageWithSystemSymbolName:names[i] accessibilityDescription:labels[i]]
        imageWithSymbolConfiguration:[NSImageSymbolConfiguration
                                         configurationWithPointSize:13
                                                             weight:NSFontWeightMedium]];
    FormatButton *b = [[FormatButton alloc] initWithFrame:NSMakeRect(0, 0, 30, 26)];
    b.image = im;
    b.imagePosition = NSImageOnly;
    b.title = @"";
    b.target = target;
    b.action = @selector(format:);
    [b.heightAnchor constraintEqualToConstant:26].active = YES;
    b.tag = [@[ @2, @0, @3, @4, @5 ][i] integerValue];
    b.bordered = NO;
    b.toolTip = labels[i];
    b.contentTintColor = NSColor.secondaryLabelColor;
    b.imageScaling = NSImageScaleProportionallyDown;
    if (!i) {
      b.image = nil;
      b.imagePosition = NSNoImage;
      b.title = @"14";
      b.alignment = NSTextAlignmentCenter;
      b.font = [NSFont systemFontOfSize:11 weight:NSFontWeightSemibold];
      b.action = @selector(sizeMenu:);
      [(Paper *)target bindSize:b];
    }
    [b setContentCompressionResistancePriority:100
                                forOrientation:NSLayoutConstraintOrientationHorizontal];
    [bar addArrangedSubview:b];
  }
  [parent addSubview:bar];
  return bar;
}
