-(CGFloat)currentSize{
 if(self.inputSize&&!self.selectedRange.length)return self.inputSize;
 NSString*s=self.string;NSUInteger k=self.selectedRange.location;
 if(!s.length)return bodySize(self.typingAttributes[NSFontAttributeName]);
 if(k>=s.length)k=s.length-1;
 NSRange line=[s lineRangeForRange:NSMakeRange(k,0)];
 NSTextCheckingResult *head=listHead([s substringWithRange:line]);
 if(head)k=MAX(k,line.location+head.range.length);
 while(k<NSMaxRange(line)&&[self.textStorage attribute:@"NotesMarker" atIndex:k effectiveRange:NULL])k++;
 if(k>=NSMaxRange(line)||[s characterAtIndex:k]=='\n')return self.inputSize?:14;
 return bodySize([self.textStorage attribute:NSFontAttributeName atIndex:k effectiveRange:NULL]);
}
- (void)syncSize {
  self.sizeButton.title = [NSString stringWithFormat:@"%.0f", self.currentSize];
  NSRange line = [self.string
      lineRangeForRange:NSMakeRange(MIN(self.string.length, self.selectedRange.location), 0)];
  NSString *text = [self.string substringWithRange:line];
  NSInteger mode =
      [checks() firstMatchInString:text options:0 range:NSMakeRange(0, text.length)]    ? 5
      : [bullets() firstMatchInString:text options:0 range:NSMakeRange(0, text.length)] ? 3
      : [text rangeOfString:@"^ *(?:[0-9]+|[a-z]+)[.] " options:NSRegularExpressionSearch].length                            ? 4
                                                                                        : -1;
  for (FormatButton *b in ((NSStackView *)self.sizeButton.superview).arrangedSubviews) {
    BOOL on = b.tag == mode || (b.tag == 0 && self.boldMode);
    b.activeFormat = on;
    b.contentTintColor = on ? NSColor.labelColor : NSColor.secondaryLabelColor;
    [b setNeedsDisplay:YES];
  }
}
- (void)cursorChanged:(NSNotification *)n {
  self.inputSize = 0;
  [self syncSize];
}
- (void)bindSize:(NSButton *)b {
  self.insertionPointColor = NSColor.whiteColor;
  self.sizeButton = b;
  [self syncSize];
  [NSNotificationCenter.defaultCenter addObserver:self
                                         selector:@selector(cursorChanged:)
                                             name:NSTextViewDidChangeSelectionNotification
                                           object:self];
}
- (void)chooseSize:(NSMenuItem *)item {
  [self.window makeFirstResponder:self];
  NSRange r = self.selectedRange;
  if (!r.length) {
    self.inputSize = item.tag;
    self.typingAttributes = @{
      NSFontAttributeName : [NSFont systemFontOfSize:item.tag],
      NSForegroundColorAttributeName : NSColor.labelColor
    };
  } else {
    NSMutableAttributedString *a = [[self.textStorage attributedSubstringFromRange:r] mutableCopy];
    [a addAttribute:NSFontAttributeName
              value:[NSFont systemFontOfSize:item.tag]
              range:NSMakeRange(0, a.length)];
    if ([self shouldChangeTextInRange:r replacementString:nil]) {
      [self.textStorage replaceCharactersInRange:r withAttributedString:a];
      [self didChangeText];
      self.selectedRange = r;
    }
  }
  [self syncSize];
}
- (void)sizeMenu:(NSButton *)b {
  NSMenu *m = [NSMenu new];
  for (NSNumber *n in @[ @11, @12, @13, @14, @15, @16, @17, @18, @20, @22, @24, @28, @32, @36 ]) {
    NSMenuItem *i = [m addItemWithTitle:[NSString stringWithFormat:@"%@ pt", n]
                                 action:@selector(chooseSize:)
                          keyEquivalent:@""];
    i.tag = n.integerValue;
    i.target = self;
    i.state = i.tag == self.currentSize;
  }
  [m popUpMenuPositioningItem:nil atLocation:NSZeroPoint inView:b];
}
- (NSRect)circleRect:(NSUInteger)i {
  NSLayoutManager *lm = self.layoutManager;
  NSUInteger glyph = [lm glyphIndexForCharacterAtIndex:i];
  NSRect row = [lm lineFragmentRectForGlyphAtIndex:glyph effectiveRange:NULL];
  NSPoint origin = self.textContainerOrigin;
  return NSMakeRect(round(origin.x + NSMinX(row) + [lm locationForGlyphAtIndex:glyph].x) + 1,
                    round(origin.y + NSMidY(row) - 8), 16, 16);
}
- (void)drawRect:(NSRect)dirty {
  [super drawRect:dirty];
  for (NSTextCheckingResult *m in
       [bullets() matchesInString:self.string options:0 range:NSMakeRange(0, self.string.length)]) {
    NSRect r = [self circleRect:NSMaxRange(m.range)-2];
    [NSColor.labelColor setFill];
    NSBezierPath *dot=[NSBezierPath bezierPathWithOvalInRect:NSInsetRect(r,5.4,5.4)];
    if(((m.range.length-2)/4)%2){[NSColor.labelColor setStroke];dot.lineWidth=1;[dot stroke];}
    else [dot fill];
  }
  for (NSTextCheckingResult *m in
       [checks() matchesInString:self.string options:0 range:NSMakeRange(0, self.string.length)]) {
    NSRect r = [self circleRect:NSMaxRange(m.range)-6];
    if (!NSIntersectsRect(dirty, r))
      continue;
    BOOL done = [self.string characterAtIndex:NSMaxRange(m.range)-3] != ' ';
    NSBezierPath *ring = [NSBezierPath bezierPathWithOvalInRect:NSInsetRect(r, .8, .8)];
    if (done) {
      [NSColor.labelColor setFill];
      [ring fill];
      NSBezierPath *mark = [NSBezierPath bezierPath];
      mark.lineWidth = 1.8;
      mark.lineCapStyle = NSLineCapStyleRound;
      mark.lineJoinStyle = NSLineJoinStyleRound;
      [mark moveToPoint:NSMakePoint(r.origin.x + 4.5, r.origin.y + 8)];
      [mark lineToPoint:NSMakePoint(r.origin.x + 7, r.origin.y + 10.5)];
      [mark lineToPoint:NSMakePoint(r.origin.x + 11.7, r.origin.y + 5.5)];
      [NSColor.textBackgroundColor setStroke];
      [mark stroke];
    } else {
      [NSColor.labelColor setStroke];
      ring.lineWidth = 1.5;
      [ring stroke];
    }
  }
}
-(NSRect)taskHitRect:(NSTextCheckingResult*)m{
 return NSInsetRect([self circleRect:NSMaxRange(m.range)-6],-2,-2);
}
-(NSTextCheckingResult*)taskAt:(NSPoint)p{
 if(self.editable)for(NSTextCheckingResult*m in [checks() matchesInString:self.string options:0 range:NSMakeRange(0,self.string.length)])
 if(NSPointInRect(p,[self taskHitRect:m]))return m;
 return nil;
}
-(void)resetCursorRects{
 [super resetCursorRects];
 if(!self.editable)return;
 for(NSTextCheckingResult*m in [checks() matchesInString:self.string options:0 range:NSMakeRange(0,self.string.length)]){
 NSRect hit=NSIntersectionRect(self.visibleRect,[self taskHitRect:m]);
 if(!NSIsEmptyRect(hit))[self addCursorRect:hit cursor:NSCursor.pointingHandCursor];
 }
}
-(void)cursorUpdate:(NSEvent*)event{
 if([self taskAt:[self convertPoint:event.locationInWindow fromView:nil]])[NSCursor.pointingHandCursor set];
 else [super cursorUpdate:event];
}
-(BOOL)toggleAt:(NSPoint)p{
 NSTextCheckingResult*m=[self taskAt:p];
 if(m){
 NSRange sel=self.selectedRange;NSUInteger k=NSMaxRange(m.range)-3;
 [self insertText:[self.string characterAtIndex:k]==' '?@"x":@" " replacementRange:NSMakeRange(k,1)];self.selectedRange=sel;[self setNeedsDisplay:YES];return YES;
 }return NO;
}
-(void)mouseDown:(NSEvent*)e{
 if(self.editable&&[self toggleAt:[self convertPoint:e.locationInWindow fromView:nil]])return;
 [super mouseDown:e];
}
