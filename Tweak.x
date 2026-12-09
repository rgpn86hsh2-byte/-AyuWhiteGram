#import "SettingsMenu.h"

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
    }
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
            if ([metaDesc containsString:@"setTyping"]) {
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
        if (isSettingEnabled(@"CustomMod_ConfirmCalls")) {
            if ([metaDesc containsString:@"requestCall"]) {
                dispatch_async(dispatch_get_main_queue(), ^{
                    UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Подтверждение звонка"
                                                                                   message:@"Вы действительно хотите позвонить?"
                                                                            preferredStyle:UIAlertControllerStyleAlert];
                    [alert addAction:[UIAlertAction actionWithTitle:@"Отмена" style:UIAlertActionStyleCancel handler:nil]];
                    
                    UIWindow *keyWindow = nil;
                    for (UIWindowScene *scene in [UIApplication sharedApplication].connectedScenes) {
                        if (scene.activationState == UISceneActivationStateForegroundActive) {
                            keyWindow = scene.windows.firstObject;
                            break;
                        }
                    }
                    UIViewController *topVC = keyWindow.rootViewController;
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
    if (isSettingEnabled(@"CustomMod_AntiDelete") && message) {
        NSString *desc = [message description];
        if ([desc containsString:@"updateDeleteMessages"] || [desc containsString:@"updateDeleteChannelMessages"]) {
            NSRegularExpression *regex = [NSRegularExpression regularExpressionWithPattern:@"messages:\\s*\\[([0-9,\\s]+)\\]" options:0 error:nil];
            NSTextCheckingResult *match = [regex firstMatchInString:desc options:0 range:NSMakeRange(0, desc.length)];
            if (match && match.numberOfRanges > 1) {
                NSString *idsString = [desc substringWithRange:[match rangeAtIndex:1]];
                NSArray *components = [idsString componentsSeparatedByString:@","];
                for (NSString *rawId in components) {
                    int64_t msgId = [[rawId stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]] longLongValue];
                    [DeletedMessagesStorage markMessageAsDeleted:msgId];
                }
            }
            return;
        }
    }
    %orig;
}

%end

%hook UILabel

- (void)setText:(NSString *)text {
    if (isSettingEnabled(@"CustomMod_AntiDelete") && text && text.length == 5 && [text characterAtIndex:2] == ':') {
        UIView *superview = self.superview;
        while (superview) {
            if ([NSStringFromClass([superview class]) containsString:@"ChatMessageItemView"]) {
                @try {
                    id item = [superview valueForKey:@"item"];
                    id message = [item valueForKey:@"message"];
                    NSNumber *msgIdNum = [message valueForKey:@"id"];
                    if (msgIdNum && [DeletedMessagesStorage isMessageDeleted:[msgIdNum longLongValue]]) {
                        text = [NSString stringWithFormat:@"🗑 %@", text];
                        self.textColor = [UIColor systemRedColor];
                    }
                } @catch (NSException *exception) {}
                break;
            }
            superview = superview.superview;
        }
    }
    %orig(text);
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
