#import <UIKit/UIKit.h>
#import <objc/runtime.h>

static BOOL isSettingEnabled(NSString *key) {
    return [[NSUserDefaults standardUserDefaults] boolForKey:key];
}

@interface DeletedMessagesStorage : NSObject
+ (NSMutableSet<NSNumber *> *)deletedIds;
+ (void)markMessageAsDeleted:(int64_t)msgId;
+ (BOOL)isMessageDeleted:(int64_t)msgId;
+ (void)clearHistory;
@end

@implementation DeletedMessagesStorage

+ (NSMutableSet<NSNumber *> *)deletedIds {
    static NSMutableSet<NSNumber *> *set = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        NSArray *saved = [[NSUserDefaults standardUserDefaults] arrayForKey:@"CustomMod_DeletedMsgIds"];
        set = saved ? [NSMutableSet setWithArray:saved] : [NSMutableSet set];
    });
    return set;
}

+ (void)markMessageAsDeleted:(int64_t)msgId {
    if (msgId <= 0) return;
    [[self deletedIds] addObject:@(msgId)];
    NSArray *allIds = [[self deletedIds] allObjects];
    if (allIds.count > 3000) {
        allIds = [allIds subarrayWithRange:NSMakeRange(allIds.count - 3000, 3000)];
    }
    [[NSUserDefaults standardUserDefaults] setObject:allIds forKey:@"CustomMod_DeletedMsgIds"];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

+ (BOOL)isMessageDeleted:(int64_t)msgId {
    return [[self deletedIds] containsObject:@(msgId)];
}

+ (void)clearHistory {
    [[self deletedIds] removeAllObjects];
    [[NSUserDefaults standardUserDefaults] removeObjectForKey:@"CustomMod_DeletedMsgIds"];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

@end

@interface ModSettingItem : NSObject
@property (nonatomic, strong) NSString *title;
@property (nonatomic, strong) NSString *subtitle;
@property (nonatomic, strong) NSString *iconName;
@property (nonatomic, strong) UIColor *iconBgColor;
@property (nonatomic, strong) NSString *defaultsKey;
@property (nonatomic, assign) BOOL isActionButton;
+ (instancetype)itemWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key;
+ (instancetype)actionWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key;
@end

@implementation ModSettingItem

+ (instancetype)itemWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key {
    ModSettingItem *item = [[ModSettingItem alloc] init];
    item.title = title;
    item.subtitle = subtitle;
    item.iconName = icon;
    item.iconBgColor = color;
    item.defaultsKey = key;
    item.isActionButton = NO;
    return item;
}

+ (instancetype)actionWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key {
    ModSettingItem *item = [self itemWithTitle:title subtitle:subtitle icon:icon color:color key:key];
    item.isActionButton = YES;
    return item;
}

@end
