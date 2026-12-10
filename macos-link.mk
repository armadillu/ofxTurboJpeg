# Include after openFrameworks' compile.project.mk. FreeImage's static JPEG
# symbols must be resolved before the linker sees TurboJPEG's shared exports.
ifeq ($(PLATFORM_OS),Darwin)
ofxTurboJpegDylib := $(filter %/libturbojpeg.dylib,$(LDFLAGS))
ifneq ($(ofxTurboJpegDylib),)
LDFLAGS := $(filter-out $(ofxTurboJpegDylib),$(LDFLAGS))
OF_CORE_LIBS += $(ofxTurboJpegDylib)
endif
endif
