#import "StorageAndModel.h"

@interface CustomModSettingsController : UITableViewController
@property (nonatomic, strong) NSArray<NSArray<ModSettingItem *> *> *sections;
@property (nonatomic, strong) NSArray<NSString *> *sectionHeaders;
@end

@implementation CustomModSettingsController

- (instancetype)init {
    return [super initWithStyle:UITableViewStyleInsetGrouped];
}

- (void)viewDidLoad {
    [super viewDidLoad];
    self.title = @"AyuWhiteGram";
    self.navigationController.navigationBar.prefersLargeTitles = YES;
    
    UIBarButtonItem *closeBtn = [[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemClose target:self action:@selector(closeMenu)];
    self.navigationItem.rightBarButtonItem = closeBtn;

    UIView *headerView = [[UIView alloc] initWithFrame:CGRectMake(0, 0, self.view.bounds.size.width, 115)];
    UIView *badgeBg = [[UIView alloc] initWithFrame:CGRectMake((self.view.bounds.size.width - 66) / 2, 10, 66, 66)];
    badgeBg.backgroundColor = [UIColor systemIndigoColor];
    badgeBg.layer.cornerRadius = 18;
    badgeBg.autoresizingMask = UIViewAutoresizingFlexibleLeftMargin | UIViewAutoresizingFlexibleRightMargin;
    
    UIImageView *logoImg = [[UIImageView alloc] initWithFrame:CGRectMake(15, 15, 36, 36)];
    logoImg.image = [UIImage systemImageNamed:@"sparkles"];
    logoImg.tintColor = [UIColor whiteColor];
    logoImg.contentMode = UIViewContentModeScaleAspectFit;
    [badgeBg addSubview:logoImg];
    [headerView addSubview:badgeBg];
    
    UILabel *versionLbl = [[UILabel alloc] initWithFrame:CGRectMake(0, 84, self.view.bounds.size.width, 20)];
    versionLbl.text = @"Full Mod v1.0 • iPhone Edition";
    versionLbl.textAlignment = NSTextAlignmentCenter;
    versionLbl.font = [UIFont systemFontOfSize:13 weight:UIFontWeightMedium];
    versionLbl.textColor = [UIColor secondaryLabelColor];
    versionLbl.autoresizingMask = UIViewAutoresizingFlexibleWidth;
    [headerView addSubview:versionLbl];
    self.tableView.tableHeaderView = headerView;

    self.sectionHeaders = @[
        @"Режим Призрака (AyuGram)",
        @"Сообщения и Защита",
        @"Комфорт и Медиа",
        @"Управление базой"
    ];
    
    self.sections = @[
        @[
            [ModSettingItem itemWithTitle:@"Не читать сообщения" subtitle:@"Собеседник не увидит две галочки" icon:@"eye.slash.fill" color:[UIColor systemIndigoColor] key:@"CustomMod_GhostRead"],
            [ModSettingItem itemWithTitle:@"Скрыть время захода" subtitle:@"Блокирует отправку статуса «В сети»" icon:@"clock.badge.xmark.fill" color:[UIColor systemPurpleColor] key:@"CustomMod_GhostOnline"],
            [ModSettingItem itemWithTitle:@"Скрыть «Печатает...»" subtitle:@"Не показывать набор текста и запись ГС" icon:@"ellipsis.bubble.fill" color:[UIColor systemTealColor] key:@"CustomMod_HideTyping"],
            [ModSettingItem itemWithTitle:@"Анонимные истории" subtitle:@"Не отправлять просмотр сторис" icon:@"circle.dashed" color:[UIColor systemPinkColor] key:@"CustomMod_GhostStories"]
        ],
        @[
            [ModSettingItem itemWithTitle:@"Анти-удаление сообщений" subtitle:@"Сохраняет удалённые чаты и ставит 🗑" icon:@"trash.slash.fill" color:[UIColor systemOrangeColor] key:@"CustomMod_AntiDelete"],
            [ModSettingItem itemWithTitle:@"Разрешить скриншоты" subtitle:@"Снимает защиту от записи экрана" icon:@"camera.viewfinder" color:[UIColor systemGreenColor] key:@"CustomMod_AllowScreenshots"]
        ],
        @[
            [ModSettingItem itemWithTitle:@"Без рекламы в каналах" subtitle:@"Вырезает спонсорские посты" icon:@"nosign" color:[UIColor systemRedColor] key:@"CustomMod_NoAds"],
            [ModSettingItem itemWithTitle:@"Подтверждение звонков" subtitle:@"Спрашивать перед аудио/видео звонком" icon:@"phone.badge.checkmark" color:[UIColor systemBlueColor] key:@"CustomMod_ConfirmCalls"]
        ],
        @[
            [ModSettingItem actionWithTitle:@"Очистить базу удалённых" subtitle:@"Сбросить кэш сохранённых ID сообщений" icon:@"arrow.counterclockwise" color:[UIColor systemGrayColor] key:@"Action_ClearDeleted"]
        ]
    ];
    
    UILabel *footerLabel = [[UILabel alloc] initWithFrame:CGRectMake(0, 0, self.view.bounds.size.width, 50)];
    footerLabel.text = @"Вызов меню: удержание 2 пальцами (0.6 сек)";
    footerLabel.textAlignment = NSTextAlignmentCenter;
    footerLabel.font = [UIFont systemFontOfSize:12 weight:UIFontWeightRegular];
    footerLabel.textColor = [UIColor tertiaryLabelColor];
    self.tableView.tableFooterView = footerLabel;
}

- (void)closeMenu {
    [self dismissViewControllerAnimated:YES completion:nil];
}

- (NSInteger)numberOfSectionsInTableView:(UITableView *)tableView {
    return self.sections.count;
}

- (NSInteger)tableView:(UITableView *)tableView numberOfRowsInSection:(NSInteger)section {
    return self.sections[section].count;
}

- (NSString *)tableView:(UITableView *)tableView titleForHeaderInSection:(NSInteger)section {
    return self.sectionHeaders[section];
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath {
    static NSString *cellId = @"ModSettingCell";
    UITableViewCell *cell = [tableView dequeueReusableCellWithIdentifier:cellId];
    if (!cell) {
        cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:cellId];
    }
    
    ModSettingItem *item = self.sections[indexPath.section][indexPath.row];
    cell.textLabel.text = item.title;
    cell.textLabel.font = [UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];
    cell.detailTextLabel.text = item.subtitle;
    cell.detailTextLabel.textColor = [UIColor secondaryLabelColor];
    
    UIView *iconContainer = [[UIView alloc] initWithFrame:CGRectMake(0, 0, 30, 30)];
    iconContainer.backgroundColor = item.iconBgColor;
    iconContainer.layer.cornerRadius = 7;
    iconContainer.clipsToBounds = YES;
    
    UIImageView *iconView = [[UIImageView alloc] initWithFrame:CGRectMake(5, 5, 20, 20)];
    iconView.image = [UIImage systemImageNamed:item.iconName];
    iconView.tintColor = [UIColor whiteColor];
    iconView.contentMode = UIViewContentModeScaleAspectFit;
    [iconContainer addSubview:iconView];
    
    UIGraphicsBeginImageContextWithOptions(iconContainer.bounds.size, NO, 0.0);
    [iconContainer.layer renderInContext:UIGraphicsGetCurrentContext()];
    UIImage *finalIcon = UIGraphicsGetImageFromCurrentImageContext();
    UIGraphicsEndImageContext();
    cell.imageView.image = finalIcon;
    
    if (item.isActionButton) {
        cell.accessoryView = nil;
        cell.accessoryType = UITableViewCellAccessoryDisclosureIndicator;
        cell.selectionStyle = UITableViewCellSelectionStyleDefault;
    } else {
        cell.accessoryType = UITableViewCellAccessoryNone;
        cell.selectionStyle = UITableViewCellSelectionStyleNone;
        
        UISwitch *toggle = [[UISwitch alloc] init];
        toggle.on = isSettingEnabled(item.defaultsKey);
        toggle.tag = (indexPath.section * 100) + indexPath.row;
        [toggle addTarget:self action:@selector(switchChanged:) forControlEvents:UIControlEventValueChanged];
        cell.accessoryView = toggle;
    }
    
    return cell;
}

- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
    [tableView deselectRowAtIndexPath:indexPath animated:YES];
    ModSettingItem *item = self.sections[indexPath.section][indexPath.row];
    
    if (item.isActionButton && [item.defaultsKey isEqualToString:@"Action_ClearDeleted"]) {
        [DeletedMessagesStorage clearHistory];
        UIAlertController *okAlert = [UIAlertController alertControllerWithTitle:@"Готово" message:@"База удалённых сообщений очищена." preferredStyle:UIAlertControllerStyleAlert];
        [okAlert addAction:[UIAlertAction actionWithTitle:@"ОК" style:UIAlertActionStyleDefault handler:nil]];
        [self presentViewController:okAlert animated:YES completion:nil];
    }
}

- (void)switchChanged:(UISwitch *)sender {
    NSInteger section = sender.tag / 100;
    NSInteger row = sender.tag % 100;
    ModSettingItem *item = self.sections[section][row];
    
    UIImpactFeedbackGenerator *haptic = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
    [haptic impactOccurred];
    
    [[NSUserDefaults standardUserDefaults] setBool:sender.isOn forKey:item.defaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

+ (void)presentFromTopMostController {
    UIWindow *keyWindow = nil;
    for (UIWindowScene *scene in [UIApplication sharedApplication].connectedScenes) {
        if (scene.activationState == UISceneActivationStateForegroundActive) {
            for (UIWindow *w in scene.windows) {
                if (w.isKeyWindow) {
                    keyWindow = w;
                    break;
                }
            }
        }
    }
    if (!keyWindow) return;
    
    UIViewController *topVC = keyWindow.rootViewController;
    while (topVC.presentedViewController) {
        topVC = topVC.presentedViewController;
    }
    
    if ([topVC isKindOfClass:[UINavigationController class]]) {
        UINavigationController *nav = (UINavigationController *)topVC;
        if ([nav.topViewController isKindOfClass:[CustomModSettingsController class]]) {
            return;
        }
    }
    
    CustomModSettingsController *settingsVC = [[CustomModSettingsController alloc] init];
    UINavigationController *nav = [[UINavigationController alloc] initWithRootViewController:settingsVC];
    nav.modalPresentationStyle = UIModalPresentationPageSheet;
    [topVC presentViewController:nav animated:YES completion:nil];
}

@end
