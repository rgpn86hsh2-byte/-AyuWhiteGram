#import "StorageAndModel.h"

@interface CustomModSettingsController : UITableViewController
@property (nonatomic, strong) NSArray *sections;
@property (nonatomic, strong) NSArray *sectionHeaders;
@end

@implementation CustomModSettingsController
- (instancetype)init {
    return [super initWithStyle:UITableViewStyleInsetGrouped];
}
- (void)viewDidLoad {
    [super viewDidLoad];
    self.title = @"AyuWhiteGram";
    self.navigationController.navigationBar.prefersLargeTitles = YES;
    self.navigationItem.rightBarButtonItem = [[UIBarButtonItem alloc]
        initWithBarButtonSystemItem:UIBarButtonSystemItemClose
        target:self action:@selector(closeMenu)];
    self.sectionHeaders = @[
        @"Режим Призрака", @"Анти-удаление",
        @"Звёзды и Подарки", @"Оформление", @"Комфорт"
    ];
    NSInteger st = getSettingInt(@"AyuMod_LocalStars", 5000);
    NSString *stSub = [NSString stringWithFormat:@"Баланс: %ld \u2605", (long)st];
    self.sections = @[
        @[
            [ModSettingItem switchWithTitle:@"Не читать сообщения"
                subtitle:@"Скрывает две галочки" icon:@"eye.slash.fill"
                color:[UIColor systemIndigoColor] key:@"CustomMod_GhostRead"],
            [ModSettingItem switchWithTitle:@"Скрыть время захода"
                subtitle:@"Скрывает статус В сети" icon:@"clock.badge.xmark.fill"
                color:[UIColor systemPurpleColor] key:@"CustomMod_GhostOnline"],
            [ModSettingItem switchWithTitle:@"Скрыть действия"
                subtitle:@"Текст, ГС, видео и файлы" icon:@"ellipsis.bubble.fill"
                color:[UIColor systemTealColor] key:@"CustomMod_HideTyping"],
            [ModSettingItem switchWithTitle:@"Анонимные истории"
                subtitle:@"Скрыть просмотр сторис" icon:@"circle.dashed"
                color:[UIColor systemPinkColor] key:@"CustomMod_GhostStories"]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Анти-удаление"
                subtitle:@"Сохраняет удалённые чаты" icon:@"trash.slash.fill"
                color:[UIColor systemOrangeColor] key:@"CustomMod_AntiDelete"],
            [ModSettingItem segmentWithTitle:@"Цвет удалённых"
                subtitle:nil icon:@"paintpalette.fill"
                color:[UIColor systemRedColor] key:@"AyuMod_DeletedColorIndex"
                options:@[@"Красн.", @"Оранж.", @"Фиол.", @"Розов.", @"Мятн."]],
            [ModSettingItem segmentWithTitle:@"Иконка удалённых"
                subtitle:nil icon:@"sparkles"
                color:[UIColor systemYellowColor] key:@"AyuMod_DeletedIconIndex"
                options:@[@"\U0001F5D1", @"\U0001F47B", @"\u26A0\uFE0F", @"\U0001F441"]],
            [ModSettingItem sliderWithTitle:@"Прозрачность фона"
                subtitle:@"Подсветка удалённых" icon:@"slider.horizontal.3"
                color:[UIColor systemGrayColor] key:@"AyuMod_DeletedAlpha"]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Локальные Звёзды"
                subtitle:@"Баланс звёзд в профиле" icon:@"star.fill"
                color:[UIColor systemYellowColor] key:@"AyuMod_EnableLocalStars"],
            [ModSettingItem actionWithTitle:@"Задать баланс звёзд"
                subtitle:stSub icon:@"plus.circle.fill"
                color:[UIColor systemOrangeColor] key:@"Action_SetStars"],
            [ModSettingItem switchWithTitle:@"Анти-скам таймер (3 ч.)"
                subtitle:@"Запрет подарков до 3 ч. чата" icon:@"lock.shield.fill"
                color:[UIColor systemGreenColor] key:@"AyuMod_AntiScam3Hours"]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Бейдж AYUWHITEGRAM"
                subtitle:@"Плашка вверху экрана" icon:@"capsule.fill"
                color:[UIColor systemGreenColor] key:@"AyuMod_TopBadge"],
            [ModSettingItem switchWithTitle:@"Падающий снег"
                subtitle:@"Снежинки по всему экрану" icon:@"snowflake"
                color:[UIColor systemCyanColor] key:@"AyuMod_Snowfall"],
            [ModSettingItem switchWithTitle:@"Прозрачная тема"
                subtitle:@"Эффект стекла в чатах" icon:@"square.on.square.dashed"
                color:[UIColor systemBlueColor] key:@"AyuMod_GlassTheme"],
            [ModSettingItem switchWithTitle:@"Визуальный Premium"
                subtitle:@"Звёздочка у имени" icon:@"crown.fill"
                color:[UIColor systemPurpleColor] key:@"AyuMod_VisualPremium"],
            [ModSettingItem segmentWithTitle:@"Шрифт интерфейса"
                subtitle:nil icon:@"textformat"
                color:[UIColor systemIndigoColor] key:@"AyuMod_FontStyleIndex"
                options:@[@"Обычный", @"Округлый", @"Хакер", @"Классика"]]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Без рекламы"
                subtitle:@"Убирает посты в каналах" icon:@"nosign"
                color:[UIColor systemRedColor] key:@"CustomMod_NoAds"],
            [ModSettingItem switchWithTitle:@"Разрешить скриншоты"
                subtitle:@"Снимает запрет записи" icon:@"camera.viewfinder"
                color:[UIColor systemGreenColor] key:@"CustomMod_AllowScreenshots"],
            [ModSettingItem switchWithTitle:@"Подтверждение звонков"
                subtitle:@"Спрашивать перед звонком" icon:@"phone.badge.checkmark"
                color:[UIColor systemBlueColor] key:@"CustomMod_ConfirmCalls"],
            [ModSettingItem actionWithTitle:@"Очистить базу удалённых"
                subtitle:@"Сбросить кэш сообщений" icon:@"arrow.counterclockwise"
                color:[UIColor systemGrayColor] key:@"Action_ClearDeleted"]
        ]
    ];
}
- (void)closeMenu {
    [self dismissViewControllerAnimated:YES completion:^{
        [[NSNotificationCenter defaultCenter]
            postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
    }];
}
- (NSInteger)numberOfSectionsInTableView:(UITableView *)tv {
    return self.sections.count;
}
- (NSInteger)tableView:(UITableView *)tv numberOfRowsInSection:(NSInteger)s {
    return [self.sections[s] count];
}
- (NSString *)tableView:(UITableView *)tv titleForHeaderInSection:(NSInteger)s {
    return self.sectionHeaders[s];
}
- (CGFloat)tableView:(UITableView *)tv heightForRowAtIndexPath:(NSIndexPath *)ip {
    ModSettingItem *item = self.sections[ip.section][ip.row];
    if (item.type == ModItemTypeSegment) return 84.0;
    if (item.type == ModItemTypeSlider) return 74.0;
    return 56.0;
}
- (UITableViewCell *)tableView:(UITableView *)tv cellForRowAtIndexPath:(NSIndexPath *)ip {
    NSString *cid = [NSString stringWithFormat:@"C_%ld_%ld", (long)ip.section, (long)ip.row];
    UITableViewCell *cell = [tv dequeueReusableCellWithIdentifier:cid];
    if (!cell) cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:cid];
    for (UIView *v in cell.contentView.subviews) if (v.tag >= 9000) [v removeFromSuperview];
    ModSettingItem *item = self.sections[ip.section][ip.row];
    cell.textLabel.text = item.title;
    cell.textLabel.font = [DeletedMessagesStorage customModFontWithSize:15 weight:UIFontWeightSemibold];
    cell.detailTextLabel.text = item.subtitle;
    cell.detailTextLabel.textColor = [UIColor secondaryLabelColor];
    cell.accessoryView = nil;
    cell.accessoryType = UITableViewCellAccessoryNone;
    cell.selectionStyle = UITableViewCellSelectionStyleNone;
    if (item.type == ModItemTypeSwitch) {
        UISwitch *sw = [[UISwitch alloc] init];
        sw.on = isSettingEnabled(item.defaultsKey);
        sw.tag = ip.section * 100 + ip.row;
        [sw addTarget:self action:@selector(switchChanged:) forControlEvents:UIControlEventValueChanged];
        cell.accessoryView = sw;
    } else if (item.type == ModItemTypeAction) {
        cell.accessoryType = UITableViewCellAccessoryDisclosureIndicator;
        cell.selectionStyle = UITableViewCellSelectionStyleDefault;
    } else if (item.type == ModItemTypeSegment) {
        UISegmentedControl *seg = [[UISegmentedControl alloc] initWithItems:item.segmentTitles];
        seg.frame = CGRectMake(16, 42, tv.bounds.size.width - 64, 32);
        seg.selectedSegmentIndex = getSettingInt(item.defaultsKey, 0);
        seg.tag = 9000 + ip.section * 100 + ip.row;
        [seg addTarget:self action:@selector(segmentChanged:) forControlEvents:UIControlEventValueChanged];
        [cell.contentView addSubview:seg];
    } else if (item.type == ModItemTypeSlider) {
        UISlider *sl = [[UISlider alloc] initWithFrame:CGRectMake(56, 40, tv.bounds.size.width - 104, 28)];
        sl.minimumValue = 0.05f; sl.maximumValue = 0.65f;
        sl.value = getSettingFloat(item.defaultsKey, 0.18f);
        sl.tag = 9000 + ip.section * 100 + ip.row;
        [sl addTarget:self action:@selector(sliderChanged:) forControlEvents:UIControlEventValueChanged];
        [cell.contentView addSubview:sl];
    }
    return cell;
}
- (void)tableView:(UITableView *)tv didSelectRowAtIndexPath:(NSIndexPath *)ip {
    [tv deselectRowAtIndexPath:ip animated:YES];
    ModSettingItem *item = self.sections[ip.section][ip.row];
    if ([item.defaultsKey isEqualToString:@"Action_ClearDeleted"]) {
        [DeletedMessagesStorage clearHistory];
        UIAlertController *ok = [UIAlertController alertControllerWithTitle:@"Готово" message:@"База очищена." preferredStyle:UIAlertControllerStyleAlert];
        [ok addAction:[UIAlertAction actionWithTitle:@"ОК" style:UIAlertActionStyleDefault handler:nil]];
        [self presentViewController:ok animated:YES completion:nil];
    } else if ([item.defaultsKey isEqualToString:@"Action_SetStars"]) {
        UIAlertController *al = [UIAlertController alertControllerWithTitle:@"Локальные Звёзды" message:@"Введите баланс:" preferredStyle:UIAlertControllerStyleAlert];
        [al addTextFieldWithConfigurationHandler:^(UITextField *tf) {
            tf.keyboardType = UIKeyboardTypeNumberPad;
            tf.text = [NSString stringWithFormat:@"%ld", (long)getSettingInt(@"AyuMod_LocalStars", 5000)];
        }];
        [al addAction:[UIAlertAction actionWithTitle:@"Отмена" style:UIAlertActionStyleCancel handler:nil]];
        [al addAction:[UIAlertAction actionWithTitle:@"Сохранить" style:UIAlertActionStyleDefault handler:^(UIAlertAction *a) {
            [[NSUserDefaults standardUserDefaults] setInteger:[al.textFields.firstObject.text integerValue] forKey:@"AyuMod_LocalStars"];
            [[NSUserDefaults standardUserDefaults] synchronize];
            [self viewDidLoad]; [self.tableView reloadData];
        }]];
        [self presentViewController:al animated:YES completion:nil];
    }
}
- (void)switchChanged:(UISwitch *)s {
    ModSettingItem *item = self.sections[s.tag / 100][s.tag % 100];
    [[[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight] impactOccurred];
    [[NSUserDefaults standardUserDefaults] setBool:s.isOn forKey:item.defaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
    [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
}
- (void)segmentChanged:(UISegmentedControl *)s {
    NSInteger raw = s.tag - 9000;
    ModSettingItem *item = self.sections[raw / 100][raw % 100];
    [[NSUserDefaults standardUserDefaults] setInteger:s.selectedSegmentIndex forKey:item.defaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
    [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
    if ([item.defaultsKey isEqualToString:@"AyuMod_FontStyleIndex"]) [self.tableView reloadData];
}
- (void)sliderChanged:(UISlider *)s {
    NSInteger raw = s.tag - 9000;
    ModSettingItem *item = self.sections[raw / 100][raw % 100];
    [[NSUserDefaults standardUserDefaults] setFloat:s.value forKey:item.defaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
}
+ (void)presentFromTopMostController {
    UIWindow *kw = nil;
    for (UIWindowScene *sc in [UIApplication sharedApplication].connectedScenes) {
        if (sc.activationState == UISceneActivationStateForegroundActive) {
            for (UIWindow *w in sc.windows) if (w.isKeyWindow) { kw = w; break; }
        }
    }
    if (!kw) return;
    UIViewController *top = kw.rootViewController;
    while (top.presentedViewController) top = top.presentedViewController;
    if ([top isKindOfClass:[UINavigationController class]] && [((UINavigationController *)top).topViewController isKindOfClass:[CustomModSettingsController class]]) return;
    UINavigationController *nav = [[UINavigationController alloc] initWithRootViewController:[[CustomModSettingsController alloc] init]];
    nav.modalPresentationStyle = UIModalPresentationPageSheet;
    [top presentViewController:nav animated:YES completion:nil];
}
@end
static UIWindow *getActiveKeyWindow(void) {
    for (UIWindowScene *sc in [UIApplication sharedApplication].connectedScenes) {
        if (sc.activationState == UISceneActivationStateForegroundActive) {
            for (UIWindow *w in sc.windows) if (w.isKeyWindow) return w;
            return sc.windows.firstObject;
        }
    }
    return nil;
}
static UIImage *createSnowflakeImage(void) {
    UIGraphicsBeginImageContextWithOptions(CGSizeMake(16, 16), NO, 0.0);
    [@"\u2744" drawInRect:CGRectMake(0, 0, 16, 16) withAttributes:@{
        NSFontAttributeName: [UIFont systemFontOfSize:13],
        NSForegroundColorAttributeName: [UIColor colorWithWhite:1.0 alpha:0.9]
    }];
    UIImage *img = UIGraphicsGetImageFromCurrentImageContext();
    UIGraphicsEndImageContext();
    return img;
}
static void updateVisualOverlaysForWindow(UIWindow *window) {
    if (!window) return;
    CALayer *oldSnow = nil;
    for (CALayer *layer in window.layer.sublayers) {
        if ([layer.name isEqualToString:@"AyuWhiteGramSnowLayer"]) {
            oldSnow = layer; break;
        }
    }
    if (isSettingEnabled(@"AyuMod_Snowfall")) {
        if (!oldSnow) {
            CAEmitterLayer *snow = [CAEmitterLayer layer];
            snow.name = @"AyuWhiteGramSnowLayer";
            snow.emitterPosition = CGPointMake(window.bounds.size.width / 2.0, -20);
            snow.emitterSize = CGSizeMake(window.bounds.size.width, 1);
            snow.emitterShape = kCAEmitterLayerLine;
            CAEmitterCell *flake = [CAEmitterCell emitterCell];
            flake.contents = (id)createSnowflakeImage().CGImage;
            flake.birthRate = 18.0; flake.lifetime = 12.0;
            flake.velocity = 55.0; flake.velocityRange = 25.0;
            flake.yAcceleration = 8.0; flake.emissionLongitude = M_PI;
            flake.emissionRange = M_PI_4; flake.spin = 0.5; flake.spinRange = 1.2;
            flake.scale = 0.65; flake.scaleRange = 0.35; flake.alphaSpeed = -0.05;
            snow.emitterCells = @[flake];
            [window.layer addSublayer:snow];
        }
    } else if (oldSnow) [oldSnow removeFromSuperlayer];
    UIView *oldBadge = [window viewWithTag:887766];
    if (isSettingEnabled(@"AyuMod_TopBadge")) {
        if (!oldBadge) {
            CGFloat topInset = window.safeAreaInsets.top > 20 ? 11 : 2;
            UIButton *badge = [UIButton buttonWithType:UIButtonTypeSystem];
            badge.tag = 887766;
            badge.frame = CGRectMake((window.bounds.size.width - 134) / 2.0, topInset, 134, 20);
            badge.backgroundColor = [UIColor colorWithRed:0.68 green:0.96 blue:0.74 alpha:0.95];
            badge.layer.cornerRadius = 10;
            [badge setTitle:@"AYUWHITEGRAM" forState:UIControlStateNormal];
            [badge setTitleColor:[UIColor colorWithRed:0.06 green:0.22 blue:0.10 alpha:1.0] forState:UIControlStateNormal];
            badge.titleLabel.font = [UIFont systemFontOfSize:10 weight:UIFontWeightBlack];
            [badge addTarget:[CustomModSettingsController class] action:@selector(presentFromTopMostController) forControlEvents:UIControlEventTouchUpInside];
            [window addSubview:badge];
        }
        [window bringSubviewToFront:[window viewWithTag:887766]];
    } else if (oldBadge) [oldBadge removeFromSuperview];
}
%hook UIWindow
- (void)makeKeyAndVisible {
    %orig;
    BOOL hasGesture = NO;
    for (UIGestureRecognizer *gr in self.gestureRecognizers) {
        if ([gr.name isEqualToString:@"CustomModMenuGesture"]) {
            hasGesture = YES; break;
        }
    }
    if (!hasGesture) {
        UILongPressGestureRecognizer *lp = [[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(handleCustomModGesture:)];
        lp.numberOfTouchesRequired = 2; lp.minimumPressDuration = 0.6; lp.name = @"CustomModMenuGesture";
        [self addGestureRecognizer:lp];
        [[NSNotificationCenter defaultCenter] addObserverForName:@"AyuWhiteGramSettingsChanged" object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification *n) {
            updateVisualOverlaysForWindow(self);
        }];
    }
    updateVisualOverlaysForWindow(self);
}
%new
- (void)handleCustomModGesture:(UILongPressGestureRecognizer *)s {
    if (s.state == UIGestureRecognizerStateBegan) {
        [[[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleMedium] impactOccurred];
        [CustomModSettingsController presentFromTopMostController];
    }
}
%end
%hook MTRequest
- (void)setPayload:(NSData *)p metadata:(id)m shortMetadata:(id)sm responseParser:(id)rp {
    if (m) {
        NSString *md = [m description];
        if (isSettingEnabled(@"CustomMod_GhostRead") && ([md containsString:@"readHistory"] || [md containsString:@"readMessageContents"] || [md containsString:@"readMentions"] || [md containsString:@"readReactions"])) return;
        if (isSettingEnabled(@"CustomMod_GhostOnline") && [md containsString:@"updateStatus"] && [md containsString:@"offline: false"]) return;
        if (isSettingEnabled(@"CustomMod_HideTyping") && ([md containsString:@"setTyping"] || [md containsString:@"SendMessageTypingAction"] || [md containsString:@"SendMessageRecordAudioAction"] || [md containsString:@"SendMessageRecordVideoAction"] || [md containsString:@"SendMessageUploadDocumentAction"] || [md containsString:@"SendMessageUploadPhotoAction"])) return;
        if (isSettingEnabled(@"CustomMod_GhostStories") && ([md containsString:@"readStories"] || [md containsString:@"incrementStoryViews"])) return;
        if (isSettingEnabled(@"CustomMod_NoAds") && [md containsString:@"getSponsoredMessages"]) return;
        if ([md containsString:@"sendStarGift"] || [md containsString:@"payments.sendPaymentForm"]) {
            NSTimeInterval left = [DeletedMessagesStorage remainingAntiScamSecondsForPeer:999999];
            if (left > 0) {
                NSInteger hrs = (NSInteger)left / 3600, mins = ((NSInteger)left % 3600) / 60;
                dispatch_async(dispatch_get_main_queue(), ^{
                    NSString *msg = [NSString stringWithFormat:@"Отправлять подарки можно через %ld ч. %ld мин. общения.", (long)hrs, (long)mins];
                    UIAlertController *al = [UIAlertController alertControllerWithTitle:@"Анти-скам защита" message:msg preferredStyle:UIAlertControllerStyleAlert];
                    [al addAction:[UIAlertAction actionWithTitle:@"Понятно" style:UIAlertActionStyleDefault handler:nil]];
                    UIViewController *top = getActiveKeyWindow().rootViewController;
                    while (top.presentedViewController) top = top.presentedViewController;
                    [top presentViewController:al animated:YES completion:nil];
                });
                return;
            }
        }
        if (isSettingEnabled(@"CustomMod_ConfirmCalls") && [md containsString:@"requestCall"]) {
            dispatch_async(dispatch_get_main_queue(), ^{
                UIAlertController *al = [UIAlertController alertControllerWithTitle:@"Подтверждение звонка" message:@"Вы действительно хотите позвонить?" preferredStyle:UIAlertControllerStyleAlert];
                [al addAction:[UIAlertAction actionWithTitle:@"Отмена" style:UIAlertActionStyleCancel handler:nil]];
                UIViewController *top = getActiveKeyWindow().rootViewController;
                while (top.presentedViewController) top = top.presentedViewController;
                [top presentViewController:al animated:YES completion:nil];
            });
            return;
        }
    }
    %orig;
}
%end
%hook MTProto
- (void)receivedMessage:(id)msg {
    if (msg) {
        NSString *d = [msg description];
        if ([d containsString:@"updateNewMessage"] || [d containsString:@"updateShortMessage"]) [DeletedMessagesStorage recordChatStartIfNeeded:999999];
        if (isSettingEnabled(@"CustomMod_AntiDelete") && ([d containsString:@"updateDeleteMessages"] || [d containsString:@"updateDeleteChannelMessages"])) {
            NSRegularExpression *rx = [NSRegularExpression regularExpressionWithPattern:@"messages:\\s*\\[([0-9,\\s]+)\\]" options:0 error:nil];
            NSTextCheckingResult *mt = [rx firstMatchInString:d options:0 range:NSMakeRange(0, d.length)];
            if (mt && mt.numberOfRanges > 1) {
                for (NSString *raw in [[d substringWithRange:[mt rangeAtIndex:1]] componentsSeparatedByString:@","]) {
                    [DeletedMessagesStorage markMessageAsDeleted:[[raw stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]] longLongValue]];
                }
            }
            return;
        }
    }
    %orig;
}
%end
%hook UILabel
- (void)setText:(NSString *)t {
    if (t && t.length > 0) {
        if (isSettingEnabled(@"CustomMod_AntiDelete") && t.length == 5 && [t characterAtIndex:2] == ':') {
            UIView *sv = self.superview;
            while (sv) {
                if ([NSStringFromClass([sv class]) containsString:@"ChatMessageItemView"]) {
                    @try {
                        id item = [sv valueForKey:@"item"];
                        NSNumber *num = [[item valueForKey:@"message"] valueForKey:@"id"];
                        if (num && [DeletedMessagesStorage isMessageDeleted:[num longLongValue]]) {
                            UIColor *c = [DeletedMessagesStorage deletedHighlightColor];
                            t = [NSString stringWithFormat:@"%@ %@", [DeletedMessagesStorage deletedIconSymbol], t];
                            self.textColor = c;
                            sv.backgroundColor = [c colorWithAlphaComponent:[DeletedMessagesStorage deletedBackgroundAlpha]];
                            sv.layer.cornerRadius = 12;
                        }
                    } @catch (NSException *e) {}
                    break;
                }
                sv = sv.superview;
            }
        }
        if (isSettingEnabled(@"AyuMod_EnableLocalStars") && ([t isEqualToString:@"Мои звёзды"] || [t isEqualToString:@"Telegram Stars"])) {
            t = [NSString stringWithFormat:@"%@ \u2022 %ld \u2605", t, (long)getSettingInt(@"AyuMod_LocalStars", 5000)];
        }
    }
    %orig(t);
}
- (void)setFont:(UIFont *)f {
    if (f && getSettingInt(@"AyuMod_FontStyleIndex", 0) > 0) f = [DeletedMessagesStorage customModFontWithSize:f.pointSize weight:UIFontWeightRegular];
    %orig(f);
}
%end
%hook UITableView
- (void)didMoveToWindow {
    %orig;
    if (isSettingEnabled(@"AyuMod_GlassTheme") && self.window) self.backgroundColor = [[UIColor systemBackgroundColor] colorWithAlphaComponent:0.78];
}
%end
%hook UITextField
- (void)setSecureTextEntry:(BOOL)s {
    if (isSettingEnabled(@"CustomMod_AllowScreenshots")) { %orig(NO); return; }
    %orig;
}
%end
