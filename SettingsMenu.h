#import "StorageAndModel.h"

@interface CustomModSettingsController : UITableViewController
@property (nonatomic, strong) NSArray<NSArray<ModSettingItem *> *> *sections;
@property (nonatomic, strong) NSArray<NSString *> *sectionHeaders;
@end

@implementation CustomModSettingsController

- (instancetype)init { return [super initWithStyle:UITableViewStyleInsetGrouped]; }

- (void)viewDidLoad {
    [super viewDidLoad];
    self.title = @"AyuWhiteGram";
    self.navigationController.navigationBar.prefersLargeTitles = YES;
    self.navigationItem.rightBarButtonItem = [[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemClose target:self action:@selector(closeMenu)];

    UIView *header = [[UIView alloc] initWithFrame:CGRectMake(0, 0, self.view.bounds.size.width, 120)];
    UIView *badge = [[UIView alloc] initWithFrame:CGRectMake((self.view.bounds.size.width - 68) / 2, 10, 68, 68)];
    badge.backgroundColor = [UIColor colorWithRed:0.12 green:0.12 blue:0.14 alpha:1.0];
    badge.layer.cornerRadius = 18;
    badge.layer.borderWidth = 1.5;
    badge.layer.borderColor = [UIColor systemGreenColor].CGColor;
    badge.autoresizingMask = UIViewAutoresizingFlexibleLeftMargin | UIViewAutoresizingFlexibleRightMargin;
    UILabel *logo = [[UILabel alloc] initWithFrame:badge.bounds];
    logo.text = @"AW"; logo.textAlignment = NSTextAlignmentCenter;
    logo.font = [UIFont systemFontOfSize:26 weight:UIFontWeightBlack];
    logo.textColor = [UIColor whiteColor];
    [badge addSubview:logo];
    [header addSubview:badge];

    UILabel *ver = [[UILabel alloc] initWithFrame:CGRectMake(0, 86, self.view.bounds.size.width, 20)];
    ver.text = @"AyuWhiteGram v2.0 • VIP Edition";
    ver.textAlignment = NSTextAlignmentCenter;
    ver.font = [DeletedMessagesStorage customModFontWithSize:13 weight:UIFontWeightBold];
    ver.textColor = [UIColor systemGreenColor];
    ver.autoresizingMask = UIViewAutoresizingFlexibleWidth;
    [header addSubview:ver];
    self.tableView.tableHeaderView = header;

    self.sectionHeaders = @[@"Режим Призрака", @"Анти-удаление", @"Звёзды и Подарки", @"Оформление", @"Комфорт"];
    NSString *starsSub = [NSString stringWithFormat:@"Баланс: %ld ★ (нажми чтобы изменить)", (long)getSettingInt(@"AyuMod_LocalStars", 5000)];

    self.sections = @[
        @[
            [ModSettingItem switchWithTitle:@"Не читать сообщения" subtitle:@"Скрывает две галочки" icon:@"eye.slash.fill" color:[UIColor systemIndigoColor] key:@"CustomMod_GhostRead"],
            [ModSettingItem switchWithTitle:@"Скрыть время захода" subtitle:@"Скрывает статус «В сети»" icon:@"clock.badge.xmark.fill" color:[UIColor systemPurpleColor] key:@"CustomMod_GhostOnline"],
            [ModSettingItem switchWithTitle:@"Скрыть действия в чате" subtitle:@"Скрывает набор текста, ГС и файлы" icon:@"ellipsis.bubble.fill" color:[UIColor systemTealColor] key:@"CustomMod_HideTyping"],
            [ModSettingItem switchWithTitle:@"Анонимные истории" subtitle:@"Не отправлять просмотр сторис" icon:@"circle.dashed" color:[UIColor systemPinkColor] key:@"CustomMod_GhostStories"]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Анти-удаление сообщений" subtitle:@"Сохраняет удалённые чаты" icon:@"trash.slash.fill" color:[UIColor systemOrangeColor] key:@"CustomMod_AntiDelete"],
            [ModSettingItem segmentWithTitle:@"Цвет удалённых" subtitle:nil icon:@"paintpalette.fill" color:[UIColor systemRedColor] key:@"AyuMod_DeletedColorIndex" options:@[@"Красн.", @"Оранж.", @"Фиол.", @"Розов.", @"Мятн."]],
            [ModSettingItem segmentWithTitle:@"Иконка удалённых" subtitle:nil icon:@"sparkles" color:[UIColor systemYellowColor] key:@"AyuMod_DeletedIconIndex" options:@[@"🗑", @"👻", @"⚠️", @"👁"]],
            [ModSettingItem sliderWithTitle:@"Прозрачность фона" subtitle:@"Подсветка удалённых" icon:@"slider.horizontal.3" color:[UIColor systemGrayColor] key:@"AyuMod_DeletedAlpha"]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Локальные Звёзды" subtitle:@"Отображение звёзд в профиле" icon:@"star.fill" color:[UIColor systemYellowColor] key:@"AyuMod_EnableLocalStars"],
            [ModSettingItem actionWithTitle:@"Задать баланс звёзд" subtitle:starsSub icon:@"plus.circle.fill" color:[UIColor systemOrangeColor] key:@"Action_SetStars"],
            [ModSettingItem switchWithTitle:@"Анти-скам таймер (3 часа)" subtitle:@"Запрет подарков до 3 ч. общения" icon:@"lock.shield.fill" color:[UIColor systemGreenColor] key:@"AyuMod_AntiScam3Hours"]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Бейдж AYUWHITEGRAM" subtitle:@"Неоновая плашка вверху экрана" icon:@"capsule.fill" color:[UIColor systemGreenColor] key:@"AyuMod_TopBadge"],
            [ModSettingItem switchWithTitle:@"Падающий снег" subtitle:@"Плавные снежинки по экрану" icon:@"snowflake" color:[UIColor systemCyanColor] key:@"AyuMod_Snowfall"],
            [ModSettingItem switchWithTitle:@"Прозрачная тема (Glass)" subtitle:@"Эффект стекла в чатах" icon:@"square.on.square.dashed" color:[UIColor systemBlueColor] key:@"AyuMod_GlassTheme"],
            [ModSettingItem switchWithTitle:@"Визуальный Premium" subtitle:@"Звёздочка ★ у имени" icon:@"crown.fill" color:[UIColor systemPurpleColor] key:@"AyuMod_VisualPremium"],
            [ModSettingItem segmentWithTitle:@"Шрифт интерфейса" subtitle:nil icon:@"textformat" color:[UIColor systemIndigoColor] key:@"AyuMod_FontStyleIndex" options:@[@"Обычный", @"Округлый", @"Хакер", @"Классика"]]
        ],
        @[
            [ModSettingItem switchWithTitle:@"Без рекламы в каналах" subtitle:@"Вырезает спонсорские посты" icon:@"nosign" color:[UIColor systemRedColor] key:@"CustomMod_NoAds"],
            [ModSettingItem switchWithTitle:@"Разрешить скриншоты" subtitle:@"Снимает защиту от записи экрана" icon:@"camera.viewfinder" color:[UIColor systemGreenColor] key:@"CustomMod_AllowScreenshots"],
            [ModSettingItem switchWithTitle:@"Подтверждение звонков" subtitle:@"Спрашивать перед звонком" icon:@"phone.badge.checkmark" color:[UIColor systemBlueColor] key:@"CustomMod_ConfirmCalls"],
            [ModSettingItem actionWithTitle:@"Очистить базу удалённых" subtitle:@"Сбросить кэш сообщений" icon:@"arrow.counterclockwise" color:[UIColor systemGrayColor] key:@"Action_ClearDeleted"]
        ]
    ];
}
- (void)closeMenu {
    [self dismissViewControllerAnimated:YES completion:^{
        [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
    }];
}

- (NSInteger)numberOfSectionsInTableView:(UITableView *)tv { return self.sections.count; }
- (NSInteger)tableView:(UITableView *)tv numberOfRowsInSection:(NSInteger)s { return self.sections[s].count; }
- (NSString *)tableView:(UITableView *)tv titleForHeaderInSection:(NSInteger)s { return self.sectionHeaders[s]; }
- (CGFloat)tableView:(UITableView *)tv heightForRowAtIndexPath:(NSIndexPath *)ip {
    ModSettingItem *item = self.sections[ip.section][ip.row];
    return item.type == ModItemTypeSegment ? 84.0 : (item.type == ModItemTypeSlider ? 74.0 : 56.0);
}

- (UITableViewCell *)tableView:(UITableView *)tv cellForRowAtIndexPath:(NSIndexPath *)ip {
    NSString *cid = [NSString stringWithFormat:@"Cell_%ld_%ld", (long)ip.section, (long)ip.row];
    UITableViewCell *cell = [tv dequeueReusableCellWithIdentifier:cid] ?: [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:cid];
    for (UIView *v in cell.contentView.subviews) if (v.tag >= 9000) [v removeFromSuperview];

    ModSettingItem *item = self.sections[ip.section][ip.row];
    cell.textLabel.text = item.title;
    cell.textLabel.font = [DeletedMessagesStorage customModFontWithSize:15 weight:UIFontWeightSemibold];
    cell.detailTextLabel.text = item.subtitle;
    cell.detailTextLabel.textColor = [UIColor secondaryLabelColor];

    UIView *bg = [[UIView alloc] initWithFrame:CGRectMake(0, 0, 28, 28)];
    bg.backgroundColor = item.iconBgColor; bg.layer.cornerRadius = 7; bg.clipsToBounds = YES;
    UIImageView *iv = [[UIImageView alloc] initWithFrame:CGRectMake(4, 4, 20, 20)];
    iv.image = [UIImage systemImageNamed:item.iconName]; iv.tintColor = [UIColor whiteColor]; iv.contentMode = UIViewContentModeScaleAspectFit;
    [bg addSubview:iv];
    UIGraphicsBeginImageContextWithOptions(bg.bounds.size, NO, 0.0);
    [bg.layer renderInContext:UIGraphicsGetCurrentContext()];
    cell.imageView.image = UIGraphicsGetImageFromCurrentImageContext();
    UIGraphicsEndImageContext();

    cell.accessoryView = nil; cell.accessoryType = UITableViewCellAccessoryNone; cell.selectionStyle = UITableViewCellSelectionStyleNone;
    if (item.type == ModItemTypeSwitch) {
        UISwitch *sw = [[UISwitch alloc] init];
        sw.on = isSettingEnabled(item.defaultsKey); sw.tag = ip.section * 100 + ip.row;
        [sw addTarget:self action:@selector(switchChanged:) forControlEvents:UIControlEventValueChanged];
        cell.accessoryView = sw;
    } else if (item.type == ModItemTypeAction) {
        cell.accessoryType = UITableViewCellAccessoryDisclosureIndicator; cell.selectionStyle = UITableViewCellSelectionStyleDefault;
    } else if (item.type == ModItemTypeSegment) {
        UISegmentedControl *seg = [[UISegmentedControl alloc] initWithItems:item.segmentTitles];
        seg.frame = CGRectMake(16, 42, tv.bounds.size.width - 64, 32);
        seg.selectedSegmentIndex = getSettingInt(item.defaultsKey, 0); seg.tag = 9000 + ip.section * 100 + ip.row;
        [seg addTarget:self action:@selector(segmentChanged:) forControlEvents:UIControlEventValueChanged];
        [cell.contentView addSubview:seg];
    } else if (item.type == ModItemTypeSlider) {
        UISlider *sl = [[UISlider alloc] initWithFrame:CGRectMake(56, 40, tv.bounds.size.width - 104, 28)];
        sl.minimumValue = 0.05f; sl.maximumValue = 0.65f; sl.value = getSettingFloat(item.defaultsKey, 0.18f);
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
        UIAlertController *al = [UIAlertController alertControllerWithTitle:@"Локальные Звёзды ★" message:@"Введите количество звёзд:" preferredStyle:UIAlertControllerStyleAlert];
        [al addTextFieldWithConfigurationHandler:^(UITextField *tf) { tf.keyboardType = UIKeyboardTypeNumberPad; tf.text = [NSString stringWithFormat:@"%ld", (long)getSettingInt(@"AyuMod_LocalStars", 5000)]; }];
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
