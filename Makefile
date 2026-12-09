TARGET := iphone:clang:latest:15.0
ARCHS = arm64

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = AyuWhiteGram

AyuWhiteGram_FILES = Tweak.x
AyuWhiteGram_CFLAGS = -fobjc-arc
AyuWhiteGram_FRAMEWORKS = UIKit Foundation

include $(THEOS)/makefiles/tweak.mk
