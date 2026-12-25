#import <Cocoa/Cocoa.h>
static NSMutableArray *cards;
static NSString *dir;
static NSMenu *menu;
static NSStatusItem *status;
static NSUserDefaults *prefs;
static void rebuild(void);
static void visitNote(id card);
#include "Editor.inc"
@interface Owner : NSObject <NSTextViewDelegate, NSWindowDelegate> {
@public
  NSWindow *win;
  NSTextView *editor;
  NSString *path;
  NSButton *pin;
  BOOL saved;
  NSString *key;
}
- (void)show;
@end
@implementation Owner
- (void)save {
  style(editor);
  NSData *d =
      [editor.textStorage dataFromRange:NSMakeRange(0, editor.string.length)
                     documentAttributes:@{NSDocumentTypeDocumentAttribute : NSRTFDTextDocumentType}
                                  error:nil];
  saved = d && [d writeToFile:[path stringByAppendingString:@".rich"] atomically:YES];
  if (saved)
    [editor.string writeToFile:path atomically:YES encoding:NSUTF8StringEncoding error:nil];
  if (saved) [prefs setObject:NSDate.date forKey:[key stringByAppendingString:@"date"]];
  [win setDocumentEdited:!saved];
}

- (void)textDidChange:(NSNotification *)n {
  [self save];
}
- (BOOL)windowShouldClose:(id)sender {
  if (!saved)
    [self save];
  if (!saved)
    NSBeep();
  return saved;
}
- (void)hide:(id)sender {
  [win performClose:nil];
}
- (void)toggle:(id)sender {
  BOOL on = win.level != NSFloatingWindowLevel;
  win.level = on ? NSFloatingWindowLevel : NSNormalWindowLevel;
  pin.image = [NSImage imageWithSystemSymbolName:on ? @"pin.fill" : @"pin"
                        accessibilityDescription:@"置顶"];
  pin.contentTintColor = on ? NSColor.whiteColor : NSColor.secondaryLabelColor;
  [prefs setBool:!on forKey:[key stringByAppendingString:@"off"]];
}
- (void)windowWillClose:(NSNotification *)n {
  [prefs setBool:YES forKey:[key stringByAppendingString:@"hidden"]];
}
- (void)manage:(NSButton *)b {
  visitNote(self);
}
- (void)openCard:(id)sender {
  [self show];
}
- (void)archive:(id)sender {
  if (![self windowShouldClose:win])
    return;
  [prefs setObject:NSDate.date forKey:[key stringByAppendingString:@"date"]];
  [win close];
  [prefs setBool:YES forKey:[key stringByAppendingString:@"archive"]];
}
- (void)windowDidBecomeKey:(NSNotification *)n {
  [prefs setObject:key forKey:@"last"];
}
- (void)show {
  [prefs setBool:NO forKey:[key stringByAppendingString:@"archive"]];
  [prefs setBool:NO forKey:[key stringByAppendingString:@"folded"]];
  [prefs setBool:NO forKey:[key stringByAppendingString:@"hidden"]];
  [prefs setObject:key forKey:@"last"];
  [NSApp activateIgnoringOtherApps:YES];
  [win makeKeyAndOrderFront:nil];
  [win makeFirstResponder:editor];
}
- (void)setup:(NSString *)name {
  Owner *owner = self;
  key = name;
  saved = YES;
  path = [dir stringByAppendingPathComponent:name];
  NSRect r = NSScreen.mainScreen.visibleFrame;
  win = [[NSWindow alloc]
      initWithContentRect:NSMakeRect(NSMaxX(r) - 400 - 26 * (cards.count % 8),
                                     NSMinY(r) + 50 + 26 * (cards.count % 8), 370, 274)
                styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskFullSizeContentView |
                          NSWindowStyleMaskClosable | NSWindowStyleMaskResizable
                  backing:NSBackingStoreBuffered
                    defer:NO];
  win.delegate = owner;
  win.releasedWhenClosed = NO;
  win.titleVisibility = NSWindowTitleHidden;
  win.titlebarAppearsTransparent = YES;
  win.movableByWindowBackground = YES;
  win.minSize = NSMakeSize(274, 145);
  win.collectionBehavior =
      NSWindowCollectionBehaviorMoveToActiveSpace | NSWindowCollectionBehaviorFullScreenAuxiliary;
  for (int i = 0; i < 3; i++)
    [win standardWindowButton:i].hidden = YES;
  [win setFrameAutosaveName:[key isEqual:@"note.txt"] ? @"CornerMemoFrame" : key];
  NSVisualEffectView *bg = [[NSVisualEffectView alloc] initWithFrame:win.contentView.bounds];
  bg.material = NSVisualEffectMaterialPopover;
  bg.state = NSVisualEffectStateActive;
  win.contentView = bg;
  CGFloat w = bg.bounds.size.width, h = bg.bounds.size.height;
  NSButton *title = [[WinterButton alloc] initWithFrame:NSMakeRect(0, 0, 30, 30)];
  ((WinterButton *)title).designKey = [key stringByAppendingString:@".design"];
  title.target = self;
  title.action = @selector(manage:);
  title.title = @"";
  [title setAccessibilityLabel:@"WinterNotes管理便签"];
  title.bordered = NO;
  title.alignment = NSTextAlignmentLeft;
  title.toolTip = @"单击管理便签 · 右键选图标 · ⌥ 单击切换下一款";
  title.font = [NSFont systemFontOfSize:14 weight:NSFontWeightSemibold];
  title.frame = NSMakeRect(9, h - 35, 30, 30);
  title.autoresizingMask = NSViewMinYMargin;
  [bg addSubview:title];
  for (int i = 0; i < 2; i++) {
    NSButton *b =
        [NSButton buttonWithImage:[NSImage imageWithSystemSymbolName:i ? @"xmark" : @"pin"
                                            accessibilityDescription:i ? @"收起" : @"置顶"]
                           target:owner
                           action:i ? @selector(hide:) : @selector(toggle:)];
    b.bordered = NO;
    b.frame = NSMakeRect(w - 62 + i * 26, h - 33, 26, 26);
    b.autoresizingMask = NSViewMinXMargin | NSViewMinYMargin;
    b.toolTip = i ? @"关闭，点击菜单中的标题可重新打开" : @"切换置顶";
    [bg addSubview:b];
    if (!i)
      pin = b;
  }
  BOOL off = [prefs boolForKey:[key stringByAppendingString:@"off"]];
  [owner toggle:nil];
  if (off)
    [owner toggle:nil];
  NSScrollView *s = [[NSScrollView alloc] initWithFrame:NSMakeRect(14, 14, w - 28, h - 59)];
  s.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
  s.drawsBackground = NO;
  s.hasVerticalScroller = YES;
  s.autohidesScrollers = YES;
  editor =
      [[Paper alloc] initWithFrame:NSMakeRect(0, 0, s.contentSize.width, s.contentSize.height)];
  editor.richText = YES;
  editor.importsGraphics = YES;
  editor.automaticDashSubstitutionEnabled = NO;
  editor.automaticQuoteSubstitutionEnabled = NO;
  editor.drawsBackground = NO;
  editor.font = [NSFont systemFontOfSize:14];
  editor.textColor = NSColor.labelColor;
  editor.allowsUndo = YES;
  editor.autoresizingMask = NSViewWidthSizable;
  editor.verticallyResizable = YES;
  editor.textContainer.widthTracksTextView = YES;
  editor.string =
      [NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:nil] ?: @"";
  NSData *d = [NSData dataWithContentsOfFile:[path stringByAppendingString:@".rich"]];
  if (d) {
    NSAttributedString *a = [[NSAttributedString alloc] initWithRTFD:d documentAttributes:nil];
    if (a)
      [editor.textStorage setAttributedString:a];
  }
  style(editor);
  editor.delegate = owner;
  s.documentView = editor;
  [bg addSubview:s];
  NSView *divider = [[NSView alloc] initWithFrame:NSMakeRect(w - 70, h - 27, 1, 14)];
  divider.wantsLayer = YES;
  divider.layer.backgroundColor = [NSColor.whiteColor colorWithAlphaComponent:.22].CGColor;
  divider.layer.cornerRadius = .5;
  divider.autoresizingMask = NSViewMinXMargin | NSViewMinYMargin;
  [bg addSubview:divider];
  NSStackView *bar = tools(bg, editor, NSMakeRect(w - 234, h - 33, 152, 26));
  bar.translatesAutoresizingMaskIntoConstraints = NO;
  NSLayoutConstraint *preferred = [bar.widthAnchor constraintEqualToConstant:152];
  preferred.priority = 490;
  [NSLayoutConstraint activateConstraints:@[
    preferred,
    [bar.leadingAnchor constraintGreaterThanOrEqualToAnchor:bg.leadingAnchor constant:42],
    [bar.trailingAnchor constraintEqualToAnchor:bg.trailingAnchor constant:-82],
    [bar.topAnchor constraintEqualToAnchor:bg.topAnchor constant:7],
    [bar.heightAnchor constraintEqualToConstant:26]
  ]];
}
@end
static Owner *loadCard(NSString *k) {
  Owner *c = [Owner new];
  [c setup:k];
  [cards addObject:c];
  return c;
}
static void fresh(void) {
  NSString *k = [NSString stringWithFormat:@"card-%@.txt", NSUUID.UUID.UUIDString];
  if ([@"" writeToFile:[dir stringByAppendingPathComponent:k]
            atomically:YES
              encoding:NSUTF8StringEncoding
                 error:nil])
    [loadCard(k) show];
  else
    NSBeep();
}
#include "Corners.inc"
#include "Library.inc"
static void visitNote(id card) {
  Owner *c = card;
  if (c)
    [prefs setObject:c->key forKey:@"last"];
  [browser all:nil];
  if (c) {
    NSInteger row = [rows indexOfObject:c];
    if (row != NSNotFound) {
      [table selectRowIndexes:[NSIndexSet indexSetWithIndex:row] byExtendingSelection:NO];
      [table scrollRowToVisible:row];
      [library makeFirstResponder:reader];
    }
  }
  [library makeKeyAndOrderFront:nil];
}
@interface Manager : NSObject <NSMenuDelegate>
@end
@implementation Manager
- (void)fold:(id)sender {
  hideAll();
}
- (void)allCards:(id)sender {
  showAll();
}
- (void)add:(id)sender {
  fresh();
}
- (void)jump:(NSStatusBarButton *)button {
  if (NSApp.currentEvent.type == NSEventTypeRightMouseUp ||
      NSApp.currentEvent.modifierFlags & NSEventModifierFlagControl) {
    rebuild();
    [menu popUpMenuPositioningItem:nil
                        atLocation:NSMakePoint(0, NSMaxY(button.bounds))
                            inView:button];
    return;
  }
  visitNote(nil);
}
@end
static Manager *manager;
static void rebuild(void) {
  [menu removeAllItems];
  [menu addItemWithTitle:@"新建便签" action:@selector(add:) keyEquivalent:@""].target = manager;
  [menu addItemWithTitle:@"显示卡片" action:@selector(allCards:) keyEquivalent:@""].target =
      manager;
  [menu addItemWithTitle:@"收起卡片" action:@selector(fold:) keyEquivalent:@""].target = manager;
  [menu addItem:NSMenuItem.separatorItem];
  [menu addItemWithTitle:@"退出WinterNotes" action:@selector(terminate:) keyEquivalent:@""].target = NSApp;
}
int main(int argc, char **argv) {
  @autoreleasepool {
    [NSApplication sharedApplication];
    [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
    dir = [NSHomeDirectory()
        stringByAppendingPathComponent:@"Library/Application Support/CornerLeaf"];
    prefs = NSUserDefaults.standardUserDefaults;
    cards = [NSMutableArray new];
    menu = [NSMenu new];
    manager = [Manager new];
    browser = [Archive new];
    menu.delegate = manager;
    if (argc == 3 && !strcmp(argv[1], "--test")) {
      dir = [NSString stringWithUTF8String:argv[2]];
      prefs = [[NSUserDefaults alloc] initWithSuiteName:@"org.cornerleaf.fixture"];
#include "Tests.inc"
    }
    if (![NSFileManager.defaultManager createDirectoryAtPath:dir
                                 withIntermediateDirectories:YES
                                                  attributes:@{
                                                    NSFilePosixPermissions : @0700
                                                  }
                                                       error:nil])
      return 1;
    if ([NSRunningApplication runningApplicationsWithBundleIdentifier:@"org.cornerleaf.desktop"]
            .count > 1)
      return 0;
    [NSEvent
        addLocalMonitorForEventsMatchingMask:NSEventMaskKeyDown
                                     handler:^NSEvent *(NSEvent *e) {
                                       if (!(e.modifierFlags & NSEventModifierFlagCommand) ||
                                           !NSApp.keyWindow)
                                         return e;
                                       NSString *k = e.charactersIgnoringModifiers.lowercaseString;
                                       if ([k isEqual:@"b"] && [NSApp.keyWindow.firstResponder
                                                                   isKindOfClass:Paper.class]) {
                                         [(Paper *)NSApp.keyWindow.firstResponder format:nil];
                                         return nil;
                                       }
                                       if ([k isEqual:@"n"]) {
                                         if (library && NSApp.keyWindow == library)
                                           [browser create:nil];
                                         else
                                           fresh();
                                         return nil;
                                       }
                                       if ([k isEqual:@"w"]) {
                                         [NSApp.keyWindow performClose:nil];
                                         return nil;
                                       }
                                       NSDictionary *map = @{
                                         @"c" : @"copy:",
                                         @"v" : @"paste:",
                                         @"x" : @"cut:",
                                         @"a" : @"selectAll:",
                                         @"z" : (e.modifierFlags & NSEventModifierFlagShift)
                                             ? @"redo:"
                                             : @"undo:"
                                       };
                                       if (map[k] && [NSApp sendAction:NSSelectorFromString(map[k])
                                                                    to:nil
                                                                  from:nil])
                                         return nil;
                                       return e;
                                     }];
    status = [NSStatusBar.systemStatusBar statusItemWithLength:NSSquareStatusItemLength];
    status.button.image = [NSImage imageWithSystemSymbolName:@"square.stack"
                                    accessibilityDescription:@"WinterNotes"];
    status.button.toolTip = @"WinterNotes · 单击管理，右键快捷操作";
    status.button.target = manager;
    status.button.action = @selector(jump:);
    [status.button sendActionOn:NSEventMaskLeftMouseUp | NSEventMaskRightMouseUp];
    loadCard(@"note.txt");
    for (NSString *k in [NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:nil])
      if ([k hasPrefix:@"card-"] && [k hasSuffix:@".txt"])
        loadCard(k);
    for (Owner *c in cards)
      if (![prefs boolForKey:[c->key stringByAppendingString:@"folded"]] &&
          ![prefs boolForKey:[c->key stringByAppendingString:@"hidden"]] &&
          ![prefs boolForKey:[c->key stringByAppendingString:@"archive"]])
        [c->win orderFront:nil];
    [NSTimer scheduledTimerWithTimeInterval:.1
                                    repeats:YES
                                      block:^(NSTimer *t) {
                                        static int count = 0, last = 0;
                                        NSPoint p = NSEvent.mouseLocation;
                                        int hit = 0;
                                        for (NSScreen *s in NSScreen.screens) {
                                          NSRect a = s.frame;
                                          hit = cornerAt(a, p);
                                          if (hit)
                                            break;
                                        }
                                        if (last != hit) {
                                          count = 0;
                                          last = hit;
                                        }
                                        if (!hit || NSEvent.pressedMouseButtons)
                                          count = 0;
                                        else if (count < 4 && ++count == 4) {
                                          if (hit < 0)
                                            hideAll();
                                          else
                                            showAll();
                                        }
                                      }];
    [NSApp run];
  }
  return 0;
}
