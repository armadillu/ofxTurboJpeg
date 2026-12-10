meta:
 ADDON_NAME = ofxTurboJpeg
 ADDON_DESCRIPTION = OF wrapper for turbo-jpeg
 ADDON_AUTHOR = Oriol Ferrer Mesià
 ADDON_TAGS = "jpeg" "turboJPEG" "binary" "image"
 ADDON_URL = https://github.com/robotconscience/ofxTurboJpeg

osx:
 ADDON_INCLUDES = src/
 ADDON_INCLUDES += libs/turbo-jpeg/include

 ADDON_SOURCES = src/ofxTurboJpeg.h
 ADDON_SOURCES += src/ofxTurboJpeg.cpp

 # Keep TurboJPEG's JPEG symbols separate from openFrameworks' FreeImage archive.
 ADDON_LIBS_EXCLUDE = libs/turbo-jpeg/lib/osx/%
 # Make discovers addon archives before reading the exclusion. Clear that list.
 ADDON_LIBS =
 ADDON_LDFLAGS = /opt/libjpeg-turbo/lib/libturbojpeg.dylib

linux64:
 ADDON_INCLUDES = src libs/turbo-jpeg/include
 ADDON_LIBS = libs/turbo-jpeg/lib/linux64/libturbojpeg.so.0.2.0
 ADDON_DATA = libs/turbo-jpeg/lib/linux64/libturbojpeg.so.0.2.0
 ADDON_DATA += libs/turbo-jpeg/lib/linux64/libturbojpeg.so.0
 ADDON_LDFLAGS = -Wl,-rpath=./data
linuxarmv7l:

 ADDON_LIBS = libs/turbo-jpeg/lib/linuxarmv7l/libjpeg.a
 ADDON_LIBS += libs/turbo-jpeg/lib/linuxarmv7l/libturbojpeg.a

vs:
 # These should get automatically set up by the projectGenerator. If you're adding
 # to a project manually, use the following pattern:
 # Win32/Debug
 # ADDON_LIBS = libs/libwebsockets/lib/vs/Win32/Debug/turbojpeg-static.lib
 # Win32/Release
 # ADDON_LIBS = libs/libwebsockets/lib/vs/Win32/Release/turbojpeg-static.lib
 # x64/Debug
 # ADDON_LIBS = libs/libwebsockets/lib/vs/x64/Debug/turbojpeg-static.lib
 # x64/Release
 # ADDON_LIBS = libs/libwebsockets/lib/vs/x64/Release/turbojpeg-static.lib