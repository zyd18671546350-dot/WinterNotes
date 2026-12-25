fresh();
fresh();
Owner *c = cards.lastObject;
[c->editor insertText:@"# 标题\n**测试**\n- 清单" replacementRange:NSMakeRange(0, 0)];
if (!c->saved ||
    [[c->editor.textStorage attribute:NSFontAttributeName atIndex:2 effectiveRange:NULL]
        pointSize] < 20)
  return 3;
[c->editor
          insertText:[NSAttributedString attributedStringWithAttachment:
                                             [[NSTextAttachment alloc]
                                                 initWithData:[NSImage imageNamed:NSImageNameFolder]
                                                                  .TIFFRepresentation
                                                       ofType:@"public.tiff"]]
    replacementRange:c->editor.selectedRange];
[c save];
Owner *copy = [Owner new];
[copy setup:c->key];
if (!copy->editor.textStorage.containsAttachments)
  return 4;
copy->editor.selectedRange = NSMakeRange(0, copy->editor.string.length);
NSButton *bullets = [NSButton new];
bullets.tag = 3;
[(Paper *)copy->editor format:bullets];
if (!copy->editor.textStorage.containsAttachments)
  return 26;
[c archive:nil];
[cards.firstObject archive:nil];
[browser browse:nil];
if (results.count != 2)
  return 5;
query.stringValue = @"清单";
[browser refresh];
if (results.count != 1 || selected != c || !reader.textStorage.containsAttachments ||
    c->win.visible)
  return 6;
[browser bringBack:nil];
if (!c->win.visible || archived(c))
  return 7;
fresh();
Owner *second = cards.lastObject;
hideAll();
[second->win setFrame:c->win.frame display:NO];
showAll();
Owner *old = cards.firstObject;
if (!c->win.visible || !second->win.visible || old->win.visible ||
    NSIntersectsRect(c->win.frame, second->win.frame))
  return 8;
[c hide:nil];
hideAll();
showAll();
if (c->win.visible || !second->win.visible)
  return 16;
[second hide:nil];
NSUInteger total = cards.count;
showAll();
if (c->win.visible || second->win.visible || cards.count != total)
  return 17;
[c openCard:nil];
[second openCard:nil];
hideAll();
showAll();
NSRect r = NSMakeRect(-1400, 0, 1400, 900);
if (cornerAt(r, NSMakePoint(-1, 899)) != -1 || cornerAt(r, NSMakePoint(-1, 0)) != 1 ||
    cornerAt(r, NSMakePoint(-500, 0)))
  return 10;
for (NSScreen *screen in NSScreen.screens) {
  NSRect a = screen.frame;
  for (int x = 0; x <= 8; x++)
    for (int y = 0; y <= 8; y++)
      if (cornerAt(a, NSMakePoint(NSMaxX(a) - x, NSMaxY(a) - y)) != -1)
        return 14;
  if (cornerAt(a, NSMakePoint(NSMaxX(a) - 10, NSMaxY(a))) ||
      cornerAt(a, NSMakePoint(NSMaxX(a) - 1, NSMinY(a))) != 1)
    return 15;
  printf("screen passed 81 top points + outside + bottom\n");
}
[browser all:nil];
[browser create:nil];
Owner *test = selected;
if ([test->editor.typingAttributes[NSFontAttributeName] pointSize] != 14 ||
    [reader.typingAttributes[NSFontAttributeName] pointSize] != 14)
  return 41;
[reader insertText:@"示例" replacementRange:NSMakeRange(0, 0)];
if ([[test->editor.textStorage attribute:NSFontAttributeName atIndex:0 effectiveRange:NULL]
        pointSize] != 14)
  return 42;
if (![test->editor.string isEqual:@"示例"])
  return 18;
[test show];
[test->win.contentView layoutSubtreeIfNeeded];
NSStackView *bar = (id)test->win.contentView.subviews.lastObject;
if (bar.arrangedSubviews.count != 5)
  return 19;
[test->win setContentSize:NSMakeSize(274, 160)];
[test->win.contentView layoutSubtreeIfNeeded];
for (NSNumber *width in @[ @325, @370, @500, @274 ]) {
  CGFloat w = width.doubleValue;
  [test->win setContentSize:NSMakeSize(w, 180)];
  [test->win.contentView layoutSubtreeIfNeeded];

  if (NSMaxX(bar.frame) > w - 78 || NSMinX(bar.frame) < 41 ||
      fabs(NSMaxX(bar.frame) - w + 82) > 1 || fabs(NSMidX(test->pin.frame) - w + 49) > 1)
    return 27;
}
NSArray *expect = @[ @"# 示例", @"示例", @"- 示例", @"1. 示例", @"- [ ] 示例" ];
for (int ii = 1; ii < 5; ii++) {
  NSButton *btn = bar.arrangedSubviews[ii];
  if (!btn.image || btn.frame.size.width < 10)
    return 20;
  [test->editor insertText:@"示例" replacementRange:NSMakeRange(0, test->editor.string.length)];
  test->editor.selectedRange = NSMakeRange(0, 2);
  [btn performClick:nil];
  if (![test->editor.string isEqual:expect[ii]])
    return 21 + ii;
}
Paper *paper = (Paper *)test->editor;
[test->win setContentSize:NSMakeSize(370, 220)];
[paper insertText:@"- [ ] 整理会议记录\n- [ ] 确认下周安排"
    replacementRange:NSMakeRange(0, paper.string.length)];
NSRect circle = [paper circleRect:0];
NSPoint point = NSMakePoint(NSMidX(circle), NSMidY(circle));
if (![paper toggleAt:point] || ![paper.string hasPrefix:@"- [x] "])
  return 31;
if (![paper toggleAt:point] || ![paper.string hasPrefix:@"- [ ] "])
  return 32;
[paper toggleAt:point];
paper.selectedRange = NSMakeRange(6, 6);
NSMenuItem *sizeItem = [NSMenuItem new];
sizeItem.tag = 20;
[paper chooseSize:sizeItem];
Owner *reloaded = [Owner new];
[reloaded setup:test->key];
if ([[reloaded->editor.textStorage attribute:NSFontAttributeName atIndex:6 effectiveRange:NULL]
        pointSize] != 20 ||
    ![reloaded->editor.string hasPrefix:@"- [x] "])
  return 33;
paper.selectedRange = NSMakeRange(7, 0);
[paper syncSize];
[paper insertText:@"- [ ] **确认下周安排**\n- 整理会议记录\n- [x] 完成初稿"
    replacementRange:NSMakeRange(0, paper.string.length)];
paper.selectedRange = NSMakeRange(0, paper.string.length);
[test show];
[test->win makeFirstResponder:paper];
for (NSView *v in @[ test->win.contentView, library.contentView ]) {
  [v layoutSubtreeIfNeeded];
  NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
  [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
  [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}]
      writeToFile:[dir stringByAppendingPathComponent:v == library.contentView ? @"library.png"
                                                                               : @"card.png"]
       atomically:YES];
}
[test show];
paper.selectedRange = NSMakeRange(paper.string.length, 0);
sizeItem.tag = 24;
[paper chooseSize:sizeItem];
[paper insertText:@"新" replacementRange:paper.selectedRange];
if ([[paper.textStorage attribute:NSFontAttributeName
                          atIndex:paper.string.length - 1
                   effectiveRange:NULL] pointSize] != 24)
  return 34;
[paper insertText:@"" replacementRange:NSMakeRange(0, paper.string.length)];
paper.selectedRange = NSMakeRange(0, 0);
[bar.arrangedSubviews[1] performClick:nil];
if (paper.string.length)
  return 35;
[paper insertText:@"内容" replacementRange:paper.selectedRange];
if (![paper.string isEqual:@"内容"] ||
    !([[NSFontManager sharedFontManager]
          traitsOfFont:[paper.textStorage attribute:NSFontAttributeName
                                            atIndex:0
                                     effectiveRange:NULL]] &
      NSBoldFontMask))
  return 36;
[bar.arrangedSubviews[1] performClick:nil];
[bar.arrangedSubviews[2] performClick:nil];
[paper insertNewline:nil];
if (![paper.string hasSuffix:@"\n- "])
  return 37;
[paper insertNewline:nil];
if (![paper.string hasSuffix:@"\n"])
  return 38;
if ([paper.sizeButton.title containsString:@"⌄"] || paper.sizeButton.action != @selector(sizeMenu:))
  return 54;
for (NSNumber *width in @[ @840, @1240, @1000 ]) {
  [library setContentSize:NSMakeSize(width.doubleValue, 656)];
  [library.contentView layoutSubtreeIfNeeded];
  if (NSMinX(actions.frame) < NSMaxX(moveButton.frame) + 8 ||
      NSMaxX(actions.frame) > NSMinX(fileButton.frame) - 8)
    return 55;
}
[test archive:nil];
[library orderOut:nil];
[browser browse:nil];
query.stringValue = @"no result";
[browser refresh];
[(NSButton *)c->win.contentView.subviews.firstObject performClick:nil];
if (library.level != NSNormalWindowLevel || c->win.level != NSFloatingWindowLevel)
  return 65;
if (!library.visible || selected != c || scope != 0 || query.stringValue.length ||
    ![reader.string isEqual:c->editor.string])
  return 51;
[second manage:nil];
if (selected != second || ![reader.string isEqual:second->editor.string])
  return 52;
rebuild();
if (menu.numberOfItems != 5)
  return 53;
WinterButton *badge = (id)c->win.contentView.subviews.firstObject;
WinterButton *other = (id)second->win.contentView.subviews.firstObject;
NSInteger original = other.design;
[badge nextDesign];
if (badge.design != (original + 1) % badgeNames().count || other.design != original)
  return 63;
NSMenu *picker = [badge badgeMenu];
if (picker.numberOfItems != badgeNames().count + 1)
  return 61;
for (int j = (int)badgeNames().count - 1; j >= 0; j--) {
  [picker performActionForItemAtIndex:j + 1];
  if (badge.design != j || other.design != original ||
      ![[[badge badgeMenu] itemAtIndex:j + 1] state] || ((badge.snow != nil) != YES))
    return 62;
  WinterButton *again = [WinterButton new];
  again.designKey = badge.designKey;
  if (again.design != j)
    return 64;
  NSBitmapImageRep *rep = [badge bitmapImageRepForCachingDisplayInRect:badge.bounds];
  [badge cacheDisplayInRect:badge.bounds toBitmapImageRep:rep];
  [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}]
      writeToFile:[dir stringByAppendingPathComponent:[NSString stringWithFormat:@"%d.png", j]]
       atomically:YES];
}
for (int j = 0; j < 3; j++) {
  hideAll();
  if (c->win.visible || second->win.visible)
    return 11;
  showAll();
  if (!c->win.visible || !second->win.visible || old->win.visible)
    return 12;
}
for(Paper *v in @[paper,reader]){
 if(v==reader){[browser all:nil];[library makeFirstResponder:v];}
 else [test show];
 [v insertText:@"1. 父项\n2. " replacementRange:NSMakeRange(0,v.string.length)];
 [v doCommandBySelector:@selector(insertTab:)];
 if(![v.string isEqual:@"1. 父项\n    a. "])return 71;
 [v insertText:@"子项" replacementRange:v.selectedRange];
 [v insertNewline:nil];if(![v.string hasSuffix:@"\n    b. "])return 72;
 [v doCommandBySelector:@selector(insertBacktab:)];
 if(![v.string hasSuffix:@"\n2. "])return 73;
 [v insertText:@"- 买菜\n- 青菜\n- 豆腐" replacementRange:NSMakeRange(0,v.string.length)];
 v.selectedRange=NSMakeRange(5,v.string.length-5);[v insertTab:nil];
 if(![v.string isEqual:@"- 买菜\n    - 青菜\n    - 豆腐"])return 74;
 [v insertBacktab:nil];if(![v.string isEqual:@"- 买菜\n- 青菜\n- 豆腐"])return 75;
 [v insertText:@"- [ ] 备忘" replacementRange:NSMakeRange(0,v.string.length)];[v insertTab:nil];
 NSRect task=[v circleRect:4];if(![v toggleAt:NSMakePoint(NSMidX(task),NSMidY(task))]||![v.string isEqual:@"    - [x] 备忘"])return 76;
 [v insertNewline:nil];if(![v.string hasSuffix:@"\n    - [ ] "])return 77;
 [v insertNewline:nil];if(![v.string hasSuffix:@"\n- [ ] "])return 78;
 [v insertText:@"1. 基础\n2. 任意文字\n3. 末项" replacementRange:NSMakeRange(0,v.string.length)];
 NSRange word=[v.string rangeOfString:@"任意文字"];
 [v.textStorage addAttribute:NSFontAttributeName value:[NSFont boldSystemFontOfSize:21] range:word];
 [v didChangeText];
 v.selectedRange=NSMakeRange(word.location+1,2);
 NSRange oldSelection=v.selectedRange;NSString *before=v.string.copy;
 [v.undoManager removeAllActions];[v insertTab:nil];
 if(![[v.string substringWithRange:v.selectedRange]isEqual:@"意文"])return 81;
 NSFont *font=[v.textStorage attribute:NSFontAttributeName atIndex:v.selectedRange.location effectiveRange:NULL];
 if(font.pointSize!=21||!([[NSFontManager sharedFontManager]traitsOfFont:font]&NSBoldFontMask))return 82;
 [v.undoManager undo];
 if(!NSEqualRanges(v.selectedRange,oldSelection)||![v.string isEqual:before])return 83;
 [v.undoManager redo];[v insertBacktab:nil];
 if(!NSEqualRanges(v.selectedRange,oldSelection)||![v.string isEqual:before])return 84;
 v.selectedRange=NSMakeRange(word.location,0);[v insertTab:nil];[v deleteBackward:nil];
 if(![v.string isEqual:before]||v.selectedRange.location!=word.location)return 85;
 if(![v.insertionPointColor isEqual:NSColor.whiteColor])return 86;
 v.selectedRange=NSMakeRange(NSMaxRange(word),0);
 NSMenuItem*big=[NSMenuItem new];big.tag=20;[v chooseSize:big];[v insertTab:nil];
 [v insertText:@"新" replacementRange:v.selectedRange];
 if([[v.textStorage attribute:NSFontAttributeName atIndex:v.selectedRange.location-1 effectiveRange:NULL] pointSize]!=20)return 87;
 [v insertText:@"- " replacementRange:NSMakeRange(0,v.string.length)];
 [v chooseSize:big];[v insertTab:nil];
 if(v.currentSize!=20)return 88;
 [v insertText:@"一" replacementRange:v.selectedRange];
 [v insertNewline:nil];[v insertTab:nil];[v insertText:@"二" replacementRange:v.selectedRange];
 if([[v.textStorage attribute:NSFontAttributeName atIndex:v.selectedRange.location-1 effectiveRange:NULL] pointSize]!=20)return 89;
 for(NSString *prefix in @[@"- ",@"    - ",@"1. ",@"    - [ ] ",@"- [x] "]){
 [v insertText:[prefix stringByAppendingString:@"小 me 书 Context"] replacementRange:NSMakeRange(0,v.string.length)];
 for(NSNumber *n in @[@14,@20,@16]){
 v.selectedRange=NSMakeRange(0,v.string.length);big.tag=n.integerValue;[v chooseSize:big];[v syncSize];
 if(v.currentSize!=big.tag||v.sizeButton.title.integerValue!=big.tag)return 90;
 }
 NSRect box=[v circleRect:prefix.length-([prefix containsString:@"["]?6:2)];
 NSPoint mid=NSMakePoint(NSMidX(box),NSMidY(box));
 if(([v taskAt:mid]!=nil)!=[prefix containsString:@"["])return 91;
 mid.x+=18;if([v taskAt:mid])return 92;
 }

}
if (getenv("CORNERLEAF_PREVIEW")) {
#include "Showcase.inc"
}
return 0;
