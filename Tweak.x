#import "SettingsMenu.h"

static UIWindow *getActiveKeyWindow(void) {
    for (UIWindowScene *scene in [UIApplication sharedApplication].connectedScenes) {
        if (scene.activationState == UISceneActivationStateForegroundActive) {
            for (UIWindow *w in scene.windows) {
                if (w.isKeyWindow) return w;
            }
            return scene.windows.firstObject;
        }
    }
    return nil;
}

static UIImage *createSnowflakeImage(void) {
    UIGraphicsBeginImageContextWithOptions(CGSizeMake(16, 16), NO, 0.0);
    [@"❄" drawInRect:CGRectMake(0, 0, 16, 16) withAttributes:@{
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
            oldSnow = layer;
            break;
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
            flake.birthRate = 18.0;
            flake.lifetime = 12.0;
            flake.velocity = 55.0;
            flake.velocityRange = 25.0;
            flake.yAcceleration = 8.0;
            flake.emissionLongitude = M_PI;
            flake.emissionRange = M_PI_4;
            flake.spin = 0.5;
            flake.spinRange = 1.2;
            flake.scale = 0.65;
            flake.scaleRange = 0.35;
            flake.alphaSpeed = -0.05;
            snow.emitterCells = @[flake];
            [window.layer addSublayer:snow];
        }
    } else if (oldSnow) {
        [oldSnow removeFromSuperlayer];
    }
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
    } else if (oldBadge) {
        [oldBadge removeFromSuperview];
    }
}

%hook UIWindow
- (void)makeKeyAndVisible {
    %orig;
    BOOL hasGesture = NO;
    for (UIGestureRecognizer *gr in self.gestureRecognizers) {
        if ([gr.name isEqualToString:@"CustomModMenuGesture"]) {
            hasGesture = YES;
            break;
        }
    }
    if (!hasGesture) {
        UILongPressGestureRecognizer *longPress = [[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(handleCustomModGesture:)];
        longPress.numberOfTouchesRequired = 2;
        longPress.minimumPressDuration = 0.6;
        longPress.name = @"CustomModMenuGesture";
        [self addGestureRecognizer:longPress];
        [[NSNotificationCenter defaultCenter] addObserverForName:@"AyuWhiteGramSettingsChanged" object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification *note) {
            updateVisualOverlaysForWindow(self);
        }];
    }
    updateVisualOverlaysForWindow(self);
}
%new
- (void)handleCustomModGesture:(UILongPressGestureRecognizer *)sender {
    if (sender.state == UIGestureRecognizerStateBegan) {
        UIImpactFeedbackGenerator *haptic = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleMedium];
        [haptic impactOccurred];
        [CustomModSettingsController presentFromTopMostController];
    }
}
%end
%hook MTRequest
- (void)setPayload:(NSData *)payload metadata:(id)metadata shortMetadata:(id)shortMetadata responseParser:(id)responseParser {
    if (metadata) {
        NSString *metaDesc = [metadata description];
        if (isSettingEnabled(@"CustomMod_GhostRead")) {
            if ([metaDesc containsString:@"readHistory"] ||
                [metaDesc containsString:@"readMessageContents"] ||
                [metaDesc containsString:@"readMentions"] ||
                [metaDesc containsString:@"readReactions"]) {
                return;
            }
        }
        if (isSettingEnabled(@"CustomMod_GhostOnline")) {
            if ([metaDesc containsString:@"updateStatus"] && [metaDesc containsString:@"offline: false"]) {
                return;
            }
        }
        if (isSettingEnabled(@"CustomMod_HideTyping")) {
            if ([metaDesc containsString:@"setTyping"] ||
                [metaDesc containsString:@"SendMessageTypingAction"] ||
                [metaDesc containsString:@"SendMessageRecordAudioAction"] ||
                [metaDesc containsString:@"SendMessageRecordVideoAction"] ||
                [metaDesc containsString:@"SendMessageUploadDocumentAction"] ||
                [metaDesc containsString:@"SendMessageUploadPhotoAction"]) {
                return;
            }
        }
        if (isSettingEnabled(@"CustomMod_GhostStories")) {
            if ([metaDesc containsString:@"readStories"] || [metaDesc containsString:@"incrementStoryViews"]) {
                return;
            }
        }
        if (isSettingEnabled(@"CustomMod_NoAds")) {
            if ([metaDesc containsString:@"getSponsoredMessages"]) {
                return;
            }
        }
        if ([metaDesc containsString:@"sendStarGift"] || [metaDesc containsString:@"payments.sendPaymentForm"]) {
            NSTimeInterval left = [DeletedMessagesStorage remainingAntiScamSecondsForPeer:999999];
            if (left > 0) {
                NSInteger hrs = (NSInteger)left / 3600;
                NSInteger mins = ((NSInteger)left % 3600) / 60;
                dispatch_async(dispatch_get_main_queue(), ^{
                    NSString *msg = [NSString stringWithFormat:@"Защита от скама: отправлять подарки можно через %ld ч. %ld мин. общения.", (long)hrs, (long)mins];
                    UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Анти-скам защита 🛡" message:msg preferredStyle:UIAlertControllerStyleAlert];
                    [alert addAction:[UIAlertAction actionWithTitle:@"Понятно" style:UIAlertActionStyleDefault handler:nil]];
                    UIViewController *topVC = getActiveKeyWindow().rootViewController;
                    while (topVC.presentedViewController) topVC = topVC.presentedViewController;
                    [topVC presentViewController:alert animated:YES completion:nil];
                });
                return;
            }
        }
        if (isSettingEnabled(@"CustomMod_ConfirmCalls")) {
            if ([metaDesc containsString:@"requestCall"]) {
                dispatch_async(dispatch_get_main_queue(), ^{
                    UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Подтверждение звонка" message:@"Вы действительно хотите позвонить?" preferredStyle:UIAlertControllerStyleAlert];
                    [alert addAction:[UIAlertAction actionWithTitle:@"Отмена" style:UIAlertActionStyleCancel handler:nil]];
                    UIViewController *topVC = getActiveKeyWindow().rootViewController;
                    while (topVC.presentedViewController) topVC = topVC.presentedViewController;
                    [topVC presentViewController:alert animated:YES completion:nil];
                });
                return;
            }
        }
    }
    %orig;
}
%end

%hook MTProto
- (void)receivedMessage:(id)message {
    if (message) {
        NSString *desc = [message description];
        if ([desc containsString:@"updateNewMessage"] || [desc containsString:@"updateShortMessage"]) {
            [DeletedMessagesStorage recordChatStartIfNeeded:999999];
        }
        if (isSettingEnabled(@"CustomMod_AntiDelete")) {
            if ([desc containsString:@"updateDeleteMessages"] || [desc containsString:@"updateDeleteChannelMessages"]) {
                NSRegularExpression *regex = [NSRegularExpression regularExpressionWithPattern:@"messages:\\s*\\[([0-9,\\s]+)\\]" options:0 error:nil];
                NSTextCheckingResult *match = [regex firstMatchInString:desc options:0 range:NSMakeRange(0, desc.length)];
                if (match && match.numberOfRanges > 1) {
                    NSString *idsString = [desc substringWithRange:[match rangeAtIndex:1]];
                    for (NSString *rawId in [idsString componentsSeparatedByString:@","]) {
                        int64_t msgId = [[rawId stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]] longLongValue];
                        [DeletedMessagesStorage markMessageAsDeleted:msgId];
                    }
                }
                return;
            }
        }
    }
    %orig;
}
%end

%hook UILabel
- (void)setText:(NSString *)text {
    if (text && text.length > 0) {
        if (isSettingEnabled(@"CustomMod_AntiDelete") && text.length == 5 && [text characterAtIndex:2] == ':') {
            UIView *superview = self.superview;
            while (superview) {
                if ([NSStringFromClass([superview class]) containsString:@"ChatMessageItemView"]) {
                    @try {
                        id item = [superview valueForKey:@"item"];
                        NSNumber *msgIdNum = [[item valueForKey:@"message"] valueForKey:@"id"];
                        if (msgIdNum && [DeletedMessagesStorage isMessageDeleted:[msgIdNum longLongValue]]) {
                            UIColor *hlColor = [DeletedMessagesStorage deletedHighlightColor];
                            text = [NSString stringWithFormat:@"%@ %@", [DeletedMessagesStorage deletedIconSymbol], text];
                            self.textColor = hlColor;
                            superview.backgroundColor = [hlColor colorWithAlphaComponent:[DeletedMessagesStorage deletedBackgroundAlpha]];
                            superview.layer.cornerRadius = 12;
                        }
                    } @catch (NSException *exception) {}
                    break;
                }
                superview = superview.superview;
            }
        }
        if (isSettingEnabled(@"AyuMod_EnableLocalStars") && ([text isEqualToString:@"Мои звёзды"] || [text isEqualToString:@"Telegram Stars"])) {
            text = [NSString stringWithFormat:@"%@ • %ld ★", text, (long)getSettingInt(@"AyuMod_LocalStars", 5000)];
        }
    }
    %orig(text);
}
- (void)setFont:(UIFont *)font {
    if (font && getSettingInt(@"AyuMod_FontStyleIndex", 0) > 0) {
        font = [DeletedMessagesStorage customModFontWithSize:font.pointSize weight:UIFontWeightRegular];
    }
    %orig(font);
}
%end

%hook UITableView
- (void)didMoveToWindow {
    %orig;
    if (isSettingEnabled(@"AyuMod_GlassTheme") && self.window) {
        self.backgroundColor = [[UIColor systemBackgroundColor] colorWithAlphaComponent:0.78];
    }
}
%end

%hook UITextField
- (void)setSecureTextEntry:(BOOL)secureTextEntry {
    if (isSettingEnabled(@"CustomMod_AllowScreenshots")) {
        %orig(NO);
        return;
    }
    %orig;
}
%end
