#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>

static BOOL isSettingEnabled(NSString *key) {
    return [[NSUserDefaults standardUserDefaults] boolForKey:key];
}

static NSInteger getSettingInt(NSString *key, NSInteger defaultVal) {
    if ([[NSUserDefaults standardUserDefaults] objectForKey:key] == nil) {
        return defaultVal;
    }
    return [[NSUserDefaults standardUserDefaults] integerForKey:key];
}

static float getSettingFloat(NSString *key, float defaultVal) {
    if ([[NSUserDefaults standardUserDefaults] objectForKey:key] == nil) {
        return defaultVal;
    }
    return [[NSUserDefaults standardUserDefaults] floatForKey:key];
}

static NSString *getSettingString(NSString *key, NSString *defaultVal) {
    NSString *val = [[NSUserDefaults standardUserDefaults] stringForKey:key];
    return val ? val : defaultVal;
}

@interface DeletedMessagesStorage : NSObject
+ (NSMutableSet<NSNumber *> *)deletedIds;
+ (void)markMessageAsDeleted:(int64_t)msgId;
+ (BOOL)isMessageDeleted:(int64_t)msgId;
+ (void)clearHistory;

+ (void)recordChatStartIfNeeded:(int64_t)peerId;
+ (NSTimeInterval)remainingAntiScamSecondsForPeer:(int64_t)peerId;

+ (UIColor *)deletedHighlightColor;
+ (NSString *)deletedIconSymbol;
+ (CGFloat)deletedBackgroundAlpha;
+ (UIFont *)customModFontWithSize:(CGFloat)size weight:(UIFontWeight)weight;
@end

@implementation DeletedMessagesStorage

+ (NSMutableSet<NSNumber *> *)deletedIds {
    static NSMutableSet<NSNumber *> *set = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        NSArray *saved = [[NSUserDefaults standardUserDefaults] arrayForKey:@"AyuMod_DeletedMsgIds"];
        set = saved ? [NSMutableSet setWithArray:saved] : [NSMutableSet set];
    });
    return set;
}

+ (void)markMessageAsDeleted:(int64_t)msgId {
    if (msgId <= 0) return;
    [[self deletedIds] addObject:@(msgId)];
    NSArray *allIds = [[self deletedIds] allObjects];
    if (allIds.count > 4000) {
        allIds = [allIds subarrayWithRange:NSMakeRange(allIds.count - 4000, 4000)];
    }
    [[NSUserDefaults standardUserDefaults] setObject:allIds forKey:@"AyuMod_DeletedMsgIds"];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

+ (BOOL)isMessageDeleted:(int64_t)msgId {
    return [[self deletedIds] containsObject:@(msgId)];
}

+ (void)clearHistory {
    [[self deletedIds] removeAllObjects];
    [[NSUserDefaults standardUserDefaults] removeObjectForKey:@"AyuMod_DeletedMsgIds"];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

+ (void)recordChatStartIfNeeded:(int64_t)peerId {
    if (peerId == 0) return;
    NSString *key = [NSString stringWithFormat:@"AyuMod_ChatStart_%lld", peerId];
    if ([[NSUserDefaults standardUserDefaults] doubleForKey:key] == 0) {
        [[NSUserDefaults standardUserDefaults] setDouble:[[NSDate date] timeIntervalSince1970] forKey:key];
        [[NSUserDefaults standardUserDefaults] synchronize];
    }
}

+ (NSTimeInterval)remainingAntiScamSecondsForPeer:(int64_t)peerId {
    if (!isSettingEnabled(@"AyuMod_AntiScam3Hours") || peerId == 0) return 0;
    NSString *key = [NSString stringWithFormat:@"AyuMod_ChatStart_%lld", peerId];
    NSTimeInterval start = [[NSUserDefaults standardUserDefaults] doubleForKey:key];
    if (start == 0) {
        [self recordChatStartIfNeeded:peerId];
        return 10800;
    }
    NSTimeInterval passed = [[NSDate date] timeIntervalSince1970] - start;
    NSTimeInterval left = 10800.0 - passed;
    return left > 0 ? left : 0;
}

+ (UIColor *)deletedHighlightColor {
    NSInteger idx = getSettingInt(@"AyuMod_DeletedColorIndex", 0);
    switch (idx) {
        case 1: return [UIColor systemOrangeColor];
        case 2: return [UIColor systemPurpleColor];
        case 3: return [UIColor systemPinkColor];
        case 4: return [UIColor systemMintColor];
        default: return [UIColor systemRedColor];
    }
}

+ (NSString *)deletedIconSymbol {
    NSInteger idx = getSettingInt(@"AyuMod_DeletedIconIndex", 0);
    switch (idx) {
        case 1: return @"👻";
        case 2: return @"⚠️";
        case 3: return @"👁";
        default: return @"🗑";
    }
}

+ (CGFloat)deletedBackgroundAlpha {
    return (CGFloat)getSettingFloat(@"AyuMod_DeletedAlpha", 0.18f);
}

+ (UIFont *)customModFontWithSize:(CGFloat)size weight:(UIFontWeight)weight {
    NSInteger fontIdx = getSettingInt(@"AyuMod_FontStyleIndex", 0);
    UIFont *base = [UIFont systemFontOfSize:size weight:weight];
    if (fontIdx == 1) {
        UIFontDescriptor *desc = [base.fontDescriptor fontDescriptorWithDesign:UIFontDescriptorSystemDesignRounded];
        return desc ? [UIFont fontWithDescriptor:desc size:size] : base;
    } else if (fontIdx == 2) {
        UIFontDescriptor *desc = [base.fontDescriptor fontDescriptorWithDesign:UIFontDescriptorSystemDesignMonospaced];
        return desc ? [UIFont fontWithDescriptor:desc size:size] : base;
    } else if (fontIdx == 3) {
        UIFontDescriptor *desc = [base.fontDescriptor fontDescriptorWithDesign:UIFontDescriptorSystemDesignSerif];
        return desc ? [UIFont fontWithDescriptor:desc size:size] : base;
    }
    return base;
}

@end

typedef NS_ENUM(NSInteger, ModItemType) {
    ModItemTypeSwitch,
    ModItemTypeSegment,
    ModItemTypeSlider,
    ModItemTypeAction
};

@interface ModSettingItem : NSObject
@property (nonatomic, strong) NSString *title;
@property (nonatomic, strong) NSString *subtitle;
@property (nonatomic, strong) NSString *iconName;
@property (nonatomic, strong) UIColor *iconBgColor;
@property (nonatomic, strong) NSString *defaultsKey;
@property (nonatomic, assign) ModItemType type;
@property (nonatomic, strong) NSArray<NSString *> *segmentTitles;

+ (instancetype)switchWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key;
+ (instancetype)segmentWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key options:(NSArray<NSString *> *)options;
+ (instancetype)sliderWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key;
+ (instancetype)actionWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key;
@end

@implementation ModSettingItem

+ (instancetype)switchWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key {
    ModSettingItem *item = [[ModSettingItem alloc] init];
    item.title = title;
    item.subtitle = subtitle;
    item.iconName = icon;
    item.iconBgColor = color;
    item.defaultsKey = key;
    item.type = ModItemTypeSwitch;
    return item;
}

+ (instancetype)segmentWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key options:(NSArray<NSString *> *)options {
    ModSettingItem *item = [self switchWithTitle:title subtitle:subtitle icon:icon color:color key:key];
    item.type = ModItemTypeSegment;
    item.segmentTitles = options;
    return item;
}

+ (instancetype)sliderWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key {
    ModSettingItem *item = [self switchWithTitle:title subtitle:subtitle icon:icon color:color key:key];
    item.type = ModItemTypeSlider;
    return item;
}

+ (instancetype)actionWithTitle:(NSString *)title subtitle:(NSString *)subtitle icon:(NSString *)icon color:(UIColor *)color key:(NSString *)key {
    ModSettingItem *item = [self switchWithTitle:title subtitle:subtitle icon:icon color:color key:key];
    item.type = ModItemTypeAction;
    return item;
}

@end
