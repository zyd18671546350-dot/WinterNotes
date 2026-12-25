static NSWindow *library;
static NSSearchField *query;
static NSTableView *table;
static NSTextView *reader;
static NSTextField *caption;
static NSButton *restore;
static NSMutableArray *results;
static Owner *selected;
static NSDate *stamp(Owner *c) {
  return [prefs objectForKey:[c->key stringByAppendingString:@"date"]]?:[NSFileManager.defaultManager attributesOfItemAtPath:c->path error:nil].fileModificationDate?:NSDate.distantPast;
}
static BOOL archived(Owner *c) {
  return [prefs boolForKey:[c->key stringByAppendingString:@"archive"]];
}
static NSString *clean(Owner *c) {
  return [displayTitle(c->editor.string)
      stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
}
static NSTextField *label(NSRect f, CGFloat size, BOOL bold) {
  NSTextField *l = [NSTextField labelWithString:@""];
  l.frame = f;
  l.font = [NSFont systemFontOfSize:size weight:bold ? NSFontWeightSemibold : NSFontWeightRegular];
  l.lineBreakMode = NSLineBreakByTruncatingTail;
  if (!bold)
    l.textColor = NSColor.secondaryLabelColor;
  return l;
}
static NSInteger scope;
static NSArray *folders;
static NSView *side;
static NSStackView *actions;
static NSButton *moveButton, *fileButton;
static BOOL changing;
static NSMutableArray *rows;
static NSColor *rgb(int n) {
  return [NSColor colorWithSRGBRed:(n >> 16) / 255.
                             green:((n >> 8) & 255) / 255.
                              blue:(n & 255) / 255.
                             alpha:1];
}
static NSView *block(NSView *p, NSRect f, int color, NSUInteger mask) {
  NSView *v = [[NSView alloc] initWithFrame:f];
  v.wantsLayer = YES;
  v.layer.backgroundColor = rgb(color).CGColor;
  v.autoresizingMask = mask;
  [p addSubview:v];
  return v;
}
static NSString *folder(Owner *c) {
  return [prefs stringForKey:[c->key stringByAppendingString:@"folder"]] ?: @"备忘录";
}
static BOOL matches(Owner *c, NSInteger i) {
  if (i == 0)
    return YES;
  if (i == 1)
    return archived(c);
  if (archived(c))
    return NO;
  if (i == 2)
    return ![prefs boolForKey:[c->key stringByAppendingString:@"hidden"]];
  if (i == 3)
    return [prefs boolForKey:[c->key stringByAppendingString:@"hidden"]];
  return [folder(c) isEqual:folders[i]];
}
static NSString *month(Owner *c) {
  NSDateFormatter *f = [NSDateFormatter new];
  f.dateFormat = @"yyyy年M月";
  return [f stringFromDate:stamp(c)];
}
@interface Archive : NSObject <NSTableViewDataSource, NSTableViewDelegate, NSSearchFieldDelegate,
                               NSWindowDelegate, NSTextViewDelegate>
- (void)refresh;
- (void)browse:(id)sender;
@end
static Archive *browser;
static NSButton *icon(NSView *v, NSString *symbol, NSString *tip, SEL sel, CGFloat x) {
  NSButton *b = [NSButton
      buttonWithImage:[NSImage imageWithSystemSymbolName:symbol accessibilityDescription:tip]
               target:browser
               action:sel];
  b.bordered = NO;
  b.toolTip = tip;
  b.contentTintColor = rgb(0xbcbec1);
  b.frame = NSMakeRect(x, 7, 32, 32);
  [v addSubview:b];
  return b;
}
@interface NoteRow : NSTableRowView
@end
@implementation NoteRow
- (void)drawSelectionInRect:(NSRect)rect {
  [rgb(0x414347) setFill];
  [[NSBezierPath bezierPathWithRoundedRect:NSInsetRect(self.bounds, 9, 1) xRadius:7 yRadius:7]
      fill];
}
@end
@implementation Archive
- (NSTableRowView *)tableView:(NSTableView *)view rowViewForRow:(NSInteger)i {
  return [NoteRow new];
}
- (NSInteger)numberOfRowsInTableView:(NSTableView *)t {
  return rows.count;
}
- (BOOL)tableView:(NSTableView *)t shouldSelectRow:(NSInteger)i {
  return [rows[i] isKindOfClass:Owner.class];
}
- (CGFloat)tableView:(NSTableView *)t heightOfRow:(NSInteger)i {
  return [rows[i] isKindOfClass:Owner.class] ? 70 : 33;
}
- (NSView *)tableView:(NSTableView *)t viewForTableColumn:(NSTableColumn *)col row:(NSInteger)i {
  NSView *v = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 194, 70)];
  if ([rows[i] isKindOfClass:NSString.class]) {
    NSTextField *l = label(NSMakeRect(16, 7, 165, 19), 13, YES);
    l.stringValue = rows[i];
    l.textColor = rgb(0xaeb1b6);
    [v addSubview:l];
    return v;
  }
  Owner *c = rows[i];
  NSArray *lines =
      [clean(c) componentsSeparatedByCharactersInSet:NSCharacterSet.newlineCharacterSet];
  NSString *title = [lines.firstObject
      stringByTrimmingCharactersInSet:[NSCharacterSet characterSetWithCharactersInString:@"#* "]];
  NSTextField *a = label(NSMakeRect(21, 43, 157, 19), 14, YES);
  a.stringValue = title.length ? title : @"空白便签";
  [v addSubview:a];
  NSTextField *b = label(NSMakeRect(21, 24, 157, 18), 12, NO);
  b.stringValue =
      [NSString stringWithFormat:@"%@   %@",
                                 [NSDateFormatter localizedStringFromDate:stamp(c)
                                                                dateStyle:NSDateFormatterShortStyle
                                                                timeStyle:NSDateFormatterNoStyle],
                                 lines.count > 1 ? lines[1] : @"无更多文本"];
  [v addSubview:b];
  NSTextField *d = label(NSMakeRect(39, 6, 135, 17), 12, NO);
  d.stringValue = archived(c) ? @"已归档" : folder(c);
  [v addSubview:d];
  NSImageView *iv = [NSImageView imageViewWithImage:[NSImage imageWithSystemSymbolName:@"folder"
                                                              accessibilityDescription:nil]];
  iv.frame = NSMakeRect(20, 8, 14, 13);
  iv.contentTintColor = NSColor.secondaryLabelColor;
  [v addSubview:iv];
  return v;
}
- (void)preview {
  NSInteger i = table.selectedRow;
  Owner *c = i >= 0 && i < rows.count && [rows[i] isKindOfClass:Owner.class] ? rows[i] : nil;
  BOOL reset = selected != c;
  selected = c;
  reader.editable = c != nil;
  restore.enabled = fileButton.enabled = moveButton.enabled = c != nil;
  for (NSButton *b in actions.arrangedSubviews)
    b.enabled = c != nil;
  if (c) {
    if (reset || ![reader.textStorage isEqualToAttributedString:c->editor.textStorage]) {
      [reader.undoManager removeAllActions];
      [reader.textStorage setAttributedString:c->editor.textStorage];
      style(reader);
      [reader scrollRangeToVisible:NSMakeRange(0, 0)];
    }
    caption.stringValue = [NSDateFormatter localizedStringFromDate:stamp(c)
                                                         dateStyle:NSDateFormatterLongStyle
                                                         timeStyle:NSDateFormatterShortStyle];
    restore.toolTip = archived(c) ? @"恢复到桌面" : @"在桌面打开";
    fileButton.image =
        [NSImage imageWithSystemSymbolName:archived(c) ? @"arrow.uturn.backward" : @"archivebox"
                  accessibilityDescription:nil];
    fileButton.toolTip = archived(c) ? @"取消归档" : @"归档";
  } else {
    reader.string = @"";
    caption.stringValue = query.stringValue.length ? @"没有匹配的便签" : @"这里还没有便签";
  }
}
- (void)tableViewSelectionDidChange:(NSNotification *)n {
  if (!changing)
    [self preview];
}
- (void)textDidChange:(NSNotification *)n {
  if (!selected || reader.hasMarkedText)
    return;
  style(reader);
  [selected->editor.textStorage setAttributedString:reader.textStorage];
  [selected save];
  [prefs setObject:NSDate.date forKey:[selected->key stringByAppendingString:@"date"]];
  if (!selected->saved)
    caption.stringValue = @"保存失败，请勿关闭窗口";
  if (table.selectedRow >= 0)
    [table reloadDataForRowIndexes:[NSIndexSet indexSetWithIndex:table.selectedRow]
                     columnIndexes:[NSIndexSet indexSetWithIndex:0]];
}
- (void)sidebar {
  for (NSView *v in side.subviews.copy)
    [v removeFromSuperview];
  CGFloat y = MAX(190, folders.count * 29 + 40);
  [side setFrameSize:NSMakeSize(184, MAX(y, side.enclosingScrollView.contentSize.height))];
  y = side.frame.size.height;
  NSTextField *l = label(NSMakeRect(16, y - 26, 150, 19), 12, YES);
  l.stringValue = @"我的 Mac";
  l.textColor = rgb(0xb8b8ba);
  [side addSubview:l];
  for (NSInteger i = 0; i < folders.count; i++) {
    NSInteger count = 0;
    for (Owner *c in cards)
      if (matches(c, i))
        count++;
    NSView *v =
        block(side, NSMakeRect(9, y - 58 - i * 29, 166, 28), i == scope ? 0x605b96 : 0x37383c, 0);
    v.layer.cornerRadius = 6;
    NSButton *b = [NSButton buttonWithTitle:[@"  " stringByAppendingString:folders[i]]
                                     target:self
                                     action:@selector(choose:)];
    b.bordered = NO;
    b.alignment = NSTextAlignmentLeft;
    b.font = [NSFont systemFontOfSize:13 weight:NSFontWeightMedium];
    b.image = [NSImage imageWithSystemSymbolName:i == 1   ? @"archivebox"
                                                 : i == 2 ? @"pin"
                                                 : i == 3 ? @"eye.slash"
                                                          : @"folder"
                        accessibilityDescription:nil];
    b.imagePosition = NSImageLeft;
    b.contentTintColor = i == scope ? NSColor.whiteColor : rgb(0xe4e4e6);
    b.frame = NSMakeRect(8, 1, 131, 26);
    b.tag = i;
    b.lineBreakMode = NSLineBreakByTruncatingTail;
    [v addSubview:b];
    NSTextField *num = label(NSMakeRect(132, 4, 26, 19), 13, NO);
    num.alignment = NSTextAlignmentRight;
    num.integerValue = count;
    num.textColor = i == scope ? NSColor.whiteColor : rgb(0xa9aaae);
    [v addSubview:num];
  }
}
- (void)refresh {
  changing = YES;
  results = [NSMutableArray new];
  rows = [NSMutableArray new];
  folders = [@[ @"全部便签", @"已归档", @"桌面卡片", @"已关闭", @"备忘录" ]
      arrayByAddingObjectsFromArray:[prefs arrayForKey:@"folders"] ?: @[]];
  for (Owner *c in cards)
    if (matches(c, scope) && (!query.stringValue.length ||
                              [c->editor.string localizedStandardContainsString:query.stringValue]))
      [results addObject:c];
  [results sortUsingComparator:^NSComparisonResult(Owner *a, Owner *b) {
    return [stamp(b) compare:stamp(a)];
  }];
  NSString *last = nil;
  for (Owner *c in results) {
    NSString *m = month(c);
    if (![m isEqual:last])
      [rows addObject:m];
    last = m;
    [rows addObject:c];
  }
  [self sidebar];
  [table reloadData];
  NSInteger i = selected ? [rows indexOfObject:selected] : NSNotFound;
  if (i == NSNotFound)
    i = 1;
  if (rows.count) {
    [table selectRowIndexes:[NSIndexSet indexSetWithIndex:i] byExtendingSelection:NO];
    [table scrollRowToVisible:i];
  } else
    [table deselectAll:nil];
  changing = NO;
  [self preview];
}
- (void)choose:(NSButton *)b {
  scope = b.tag;
  query.stringValue = @"";
  [self refresh];
}
- (void)controlTextDidChange:(NSNotification *)n {
  [self refresh];
}
- (void)bringBack:(id)sender {
  Owner *c = selected;
  if (!c)
    return;
  [c show];
  [library orderOut:nil];
  [self refresh];
}
- (void)file:(id)sender {
  if (!selected)
    return;
  if (archived(selected))
    [prefs setBool:NO forKey:[selected->key stringByAppendingString:@"archive"]];
  else
    [selected archive:nil];
  [self refresh];
}
- (void)move:(NSMenuItem *)i {
  if (selected) {
    [prefs setObject:i.title forKey:[selected->key stringByAppendingString:@"folder"]];
    [self refresh];
  }
}
- (void)moveMenu:(NSButton *)b {
  NSMenu *m = [NSMenu new];
  for (int i = 4; i < folders.count; i++)
    [m addItemWithTitle:folders[i] action:@selector(move:) keyEquivalent:@""].target = self;
  [m popUpMenuPositioningItem:nil atLocation:NSZeroPoint inView:b];
}
- (void)newFolder:(id)sender {
  NSAlert *a = [NSAlert new];
  a.messageText = @"新建文件夹";
  NSTextField *f = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 240, 25)];
  a.accessoryView = f;
  [a addButtonWithTitle:@"创建"];
  [a addButtonWithTitle:@"取消"];
  a.window.initialFirstResponder = f;
  [a beginSheetModalForWindow:library
            completionHandler:^(NSModalResponse r) {
              NSString *n = [f.stringValue
                  stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
              if (r != NSAlertFirstButtonReturn || !n.length)
                return;
              if ([folders containsObject:n]) {
                NSBeep();
                return;
              }
              [prefs setObject:[([prefs arrayForKey:@"folders"] ?: @[]) arrayByAddingObject:n]
                        forKey:@"folders"];
              scope = folders.count;
              query.stringValue = @"";
              [self refresh];
            }];
}
- (void)create:(id)sender {
  NSInteger count = cards.count;
  fresh();
  if (cards.count == count)
    return;
  Owner *c = cards.lastObject;
  if (scope >= 4)
    [prefs setObject:folders[scope] forKey:[c->key stringByAppendingString:@"folder"]];
  else
    scope = 0;
  [c hide:nil];
  query.stringValue = @"";
  selected = c;
  [self refresh];
  [library makeKeyAndOrderFront:nil];
  [library makeFirstResponder:reader];
}
- (void)windowDidBecomeKey:(NSNotification *)n {
  [self refresh];
}
- (void)windowDidResize:(NSNotification *)n {
  if (side)
    [self sidebar];
}
- (void)all:(id)sender {
  [self browse:self];
}
- (void)browse:(id)sender {
  scope = sender == self ? 0 : 1;
  if (!library) {
    library = [[NSWindow alloc]
        initWithContentRect:NSMakeRect(0, 0, 1000, 656)
                  styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                            NSWindowStyleMaskFullSizeContentView | NSWindowStyleMaskResizable |
                            NSWindowStyleMaskMiniaturizable
                    backing:NSBackingStoreBuffered
                      defer:NO];
    library.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
    library.titleVisibility = NSWindowTitleHidden;
    library.titlebarAppearsTransparent = YES;
    library.title = @"角笺 · CornerLeaf";
    library.movableByWindowBackground = YES;
    library.releasedWhenClosed = NO;
    library.minSize = NSMakeSize(840, 430);
    [library center];
    library.level = NSNormalWindowLevel;
    NSView *v = library.contentView;
    v.wantsLayer = YES;
    v.layer.backgroundColor = rgb(0x404145).CGColor;
    block(v, NSMakeRect(0, 0, 184, 656), 0x37383c, NSViewHeightSizable);
    block(v, NSMakeRect(185, 0, 200, 656), 0x292b2f, NSViewHeightSizable);
    block(v, NSMakeRect(386, 0, 614, 656), 0x202124, NSViewWidthSizable | NSViewHeightSizable);
    NSView *top =
        block(v, NSMakeRect(185, 610, 815, 46), 0x202124, NSViewWidthSizable | NSViewMinYMargin);
    block(top, NSMakeRect(0, 0, 200, 46), 0x292b2f, 0);
    block(top, NSMakeRect(200, 0, 1, 46), 0x404145, 0);
    block(top, NSMakeRect(201, 0, 614, 1), 0x303135, NSViewWidthSizable);
    NSScrollView *nav = [[NSScrollView alloc] initWithFrame:NSMakeRect(0, 39, 184, 571)];
    nav.autoresizingMask = NSViewHeightSizable;
    nav.drawsBackground = NO;
    nav.hasVerticalScroller = YES;
    nav.scrollerStyle = NSScrollerStyleOverlay;
    side = [[NSView alloc] initWithFrame:nav.bounds];
    nav.documentView = side;
    [v addSubview:nav];
    NSButton *add =
        [NSButton buttonWithTitle:@"⊕  新建文件夹" target:self action:@selector(newFolder:)];
    add.frame = NSMakeRect(10, 4, 132, 28);
    add.bordered = NO;
    add.alignment = NSTextAlignmentLeft;
    [v addSubview:add];
    query = [[NSSearchField alloc] initWithFrame:NSMakeRect(12, 9, 176, 27)];
    query.placeholderString = @"搜索便签";
    query.delegate = self;
    [top addSubview:query];
    icon(top, @"square.and.pencil", @"新建便签", @selector(create:), 216);
    moveButton = icon(top, @"folder", @"移动到文件夹", @selector(moveMenu:), 250);
    actions = tools(top, nil, NSMakeRect(421, 10, 174, 26));
    actions.autoresizingMask = NSViewMinXMargin | NSViewMaxXMargin;
    actions.translatesAutoresizingMaskIntoConstraints = NO;
    [NSLayoutConstraint activateConstraints:@[
      [actions.widthAnchor constraintEqualToConstant:174],
      [actions.heightAnchor constraintEqualToConstant:26],
      [actions.centerYAnchor constraintEqualToAnchor:top.centerYAnchor],
      [actions.centerXAnchor constraintEqualToAnchor:top.centerXAnchor constant:100.5]
    ]];
    fileButton = icon(top, @"archivebox", @"归档", @selector(file:), 733);
    fileButton.autoresizingMask = NSViewMinXMargin;
    restore = icon(top, @"rectangle.on.rectangle", @"在桌面打开", @selector(bringBack:), 767);
    restore.autoresizingMask = NSViewMinXMargin;
    NSScrollView *list = [[NSScrollView alloc] initWithFrame:NSMakeRect(185, 0, 200, 610)];
    list.autoresizingMask = NSViewHeightSizable;
    list.hasVerticalScroller = YES;
    list.scrollerStyle = NSScrollerStyleOverlay;
    list.backgroundColor = rgb(0x292b2f);
    list.drawsBackground = YES;
    table = [NSTableView new];
    table.headerView = nil;
    table.backgroundColor = NSColor.clearColor;
    table.style = NSTableViewStylePlain;
    table.intercellSpacing = NSMakeSize(0, 1);
    table.usesAlternatingRowBackgroundColors = NO;
    table.selectionHighlightStyle = NSTableViewSelectionHighlightStyleRegular;
    NSTableColumn *col = [[NSTableColumn alloc] initWithIdentifier:@"card"];
    col.width = 200;
    [table addTableColumn:col];
    table.delegate = self;
    table.dataSource = self;
    list.documentView = table;
    [v addSubview:list];
    caption = label(NSMakeRect(392, 583, 602, 18), 11.5, NO);
    caption.textColor = rgb(0x999a9e);
    caption.alignment = NSTextAlignmentCenter;
    caption.autoresizingMask = NSViewMinYMargin | NSViewWidthSizable;
    [v addSubview:caption];
    NSScrollView *page = [[NSScrollView alloc] initWithFrame:NSMakeRect(386, 0, 614, 578)];
    page.autoresizingMask = NSViewHeightSizable | NSViewWidthSizable;
    page.hasVerticalScroller = YES;
    page.autohidesScrollers = YES;
    page.scrollerStyle = NSScrollerStyleOverlay;
    page.drawsBackground = NO;
    reader = [[Paper alloc] initWithFrame:page.bounds];
    reader.richText = YES;
    reader.importsGraphics = YES;
    reader.allowsUndo = YES;
    reader.drawsBackground = NO;
    reader.autoresizingMask = NSViewWidthSizable;
    reader.verticallyResizable = YES;
    reader.textContainer.widthTracksTextView = YES;
    reader.textContainerInset = NSMakeSize(18, 8);
    reader.delegate = self;
    page.documentView = reader;
    [v addSubview:page];
    for (NSButton *b in actions.arrangedSubviews)
      b.target = reader;
    [(Paper *)reader bindSize:actions.arrangedSubviews.firstObject];
    library.delegate = self;
  }
  query.stringValue = @"";
  [self refresh];
  [library makeKeyAndOrderFront:nil];
  [NSApp activateIgnoringOtherApps:YES];
  [library makeFirstResponder:reader];
}
@end
