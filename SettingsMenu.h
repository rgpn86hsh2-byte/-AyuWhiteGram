- (void)closeMenu {
    [self dismissViewControllerAnimated:YES completion:^{
        [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
    }];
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

- (CGFloat)tableView:(UITableView *)tableView heightForRowAtIndexPath:(NSIndexPath *)indexPath {
    ModSettingItem *item = self.sections[indexPath.section][indexPath.row];
    if (item.type == ModItemTypeSegment) return 86.0;
    if (item.type == ModItemTypeSlider) return 76.0;
    return 58.0;
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath {
    NSString *cellId = [NSString stringWithFormat:@"ModCell_%ld_%ld", (long)indexPath.section, (long)indexPath.row];
    UITableViewCell *cell = [tableView dequeueReusableCellWithIdentifier:cellId];
    if (!cell) {
        cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:cellId];
    }
    
    for (UIView *sub in cell.contentView.subviews) {
        if (sub.tag >= 9000) [sub removeFromSuperview];
    }
    
    ModSettingItem *item = self.sections[indexPath.section][indexPath.row];
    cell.textLabel.text = item.title;
    cell.textLabel.font = [DeletedMessagesStorage customModFontWithSize:15 weight:UIFontWeightSemibold];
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
    
    cell.accessoryView = nil;
    cell.accessoryType = UITableViewCellAccessoryNone;
    cell.selectionStyle = UITableViewCellSelectionStyleNone;
    
    if (item.type == ModItemTypeSwitch) {
        UISwitch *toggle = [[UISwitch alloc] init];
        toggle.on = isSettingEnabled(item.defaultsKey);
        toggle.tag = (indexPath.section * 100) + indexPath.row;
        [toggle addTarget:self action:@selector(switchChanged:) forControlEvents:UIControlEventValueChanged];
        cell.accessoryView = toggle;
    } else if (item.type == ModItemTypeAction) {
        cell.accessoryType = UITableViewCellAccessoryDisclosureIndicator;
        cell.selectionStyle = UITableViewCellSelectionStyleDefault;
    } else if (item.type == ModItemTypeSegment) {
        UISegmentedControl *seg = [[UISegmentedControl alloc] initWithItems:item.segmentTitles];
        seg.frame = CGRectMake(16, 44, tableView.bounds.size.width - 64, 32);
        seg.selectedSegmentIndex = getSettingInt(item.defaultsKey, 0);
        seg.tag = 9000 + (indexPath.section * 100) + indexPath.row;
        [seg addTarget:self action:@selector(segmentChanged:) forControlEvents:UIControlEventValueChanged];
        [cell.contentView addSubview:seg];
    } else if (item.type == ModItemTypeSlider) {
        UISlider *slider = [[UISlider alloc] initWithFrame:CGRectMake(58, 42, tableView.bounds.size.width - 108, 28)];
        slider.minimumValue = 0.05f;
        slider.maximumValue = 0.65f;
        slider.value = getSettingFloat(item.defaultsKey, 0.18f);
        slider.tag = 9000 + (indexPath.section * 100) + indexPath.row;
        [slider addTarget:self action:@selector(sliderChanged:) forControlEvents:UIControlEventValueChanged];
        [cell.contentView addSubview:slider];
    }
    
    return cell;
}

- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
    [tableView deselectRowAtIndexPath:indexPath animated:YES];
    ModSettingItem *item = self.sections[indexPath.section][indexPath.row];
    
    if (item.type == ModItemTypeAction) {
        if ([item.defaultsKey isEqualToString:@"Action_ClearDeleted"]) {
            [DeletedMessagesStorage clearHistory];
            UIAlertController *okAlert = [UIAlertController alertControllerWithTitle:@"Готово" message:@"База удалённых сообщений очищена." preferredStyle:UIAlertControllerStyleAlert];
            [okAlert addAction:[UIAlertAction actionWithTitle:@"ОК" style:UIAlertActionStyleDefault handler:nil]];
            [self presentViewController:okAlert animated:YES completion:nil];
        } else if ([item.defaultsKey isEqualToString:@"Action_SetStars"]) {
            UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Локальные Звёзды ★" message:@"Введите нужное количество звёзд для отображения:" preferredStyle:UIAlertControllerStyleAlert];
            [alert addTextFieldWithConfigurationHandler:^(UITextField *tf) {
                tf.keyboardType = UIKeyboardTypeNumberPad;
                tf.text = [NSString stringWithFormat:@"%ld", (long)getSettingInt(@"AyuMod_LocalStars", 5000)];
            }];
            [alert addAction:[UIAlertAction actionWithTitle:@"Отмена" style:UIAlertActionStyleCancel handler:nil]];
            [alert addAction:[UIAlertAction actionWithTitle:@"Сохранить" style:UIAlertActionStyleDefault handler:^(UIAlertAction *action) {
                NSInteger val = [alert.textFields.firstObject.text integerValue];
                [[NSUserDefaults standardUserDefaults] setInteger:val forKey:@"AyuMod_LocalStars"];
                [[NSUserDefaults standardUserDefaults] synchronize];
                [self viewDidLoad];
                [self.tableView reloadData];
                [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
            }]];
            [self presentViewController:alert animated:YES completion:nil];
        }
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
    [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
}

- (void)segmentChanged:(UISegmentedControl *)sender {
    NSInteger raw = sender.tag - 9000;
    NSInteger section = raw / 100;
    NSInteger row = raw % 100;
    ModSettingItem *item = self.sections[section][row];
    
    [[NSUserDefaults standardUserDefaults] setInteger:sender.selectedSegmentIndex forKey:item.defaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
    [[NSNotificationCenter defaultCenter] postNotificationName:@"AyuWhiteGramSettingsChanged" object:nil];
    if ([item.defaultsKey isEqualToString:@"AyuMod_FontStyleIndex"]) {
        [self.tableView reloadData];
    }
}

- (void)sliderChanged:(UISlider *)sender {
    NSInteger raw = sender.tag - 9000;
    NSInteger section = raw / 100;
    NSInteger row = raw % 100;
    ModSettingItem *item = self.sections[section][row];
    
    [[NSUserDefaults standardUserDefaults] setFloat:sender.value forKey:item.defaultsKey];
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
