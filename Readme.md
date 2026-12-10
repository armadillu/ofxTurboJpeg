# About
Rough OF addon that uses turbo-jpeg lib to read and write jpegs. 2-4 times faster than OF's freeImge based jpeg en/decoder.

	ofxTurboJpeg turbo;
	ofPixels pixels;
	if (turbo.load(pixels, "loadTest.jpg")) {
		turbo.save(pixels, "save turbo.jpg", 75);
	}

When loading into an `ofImage`, pass `image.getPixels()` to `load()` and call
`image.update()` after a successful load to refresh its texture for drawing.

![ofxTurboJpeg screenshot](http://farm8.staticflickr.com/7243/6999702551_fc8812d210_z.jpg)

# Compiling

On macOS, install the libjpeg-turbo macOS package so the shared library is
available at `/opt/libjpeg-turbo/lib/libturbojpeg.dylib`. Re-run the openFrameworks
Project Generator for existing projects to pick up the addon's link settings.
Remove any manually added libraries from the addon's `libs/turbo-jpeg/lib/osx`
directory from the Xcode target's linker flags.
In OF_uricat, `Scripts/createAddonExamples.sh` generates both TurboJPEG examples.
The shared library keeps TurboJPEG's JPEG calls separate from FreeImage's
bundled JPEG implementation.

Linux x86_64 builds use the bundled libjpeg-turbo 2.1.5 shared library, so they
do not require a system `libturbojpeg` package. The library is
distributed under the IJG and Modified BSD licenses; see
`libs/turbo-jpeg/LICENSE.libjpeg-turbo` for the full notices. This software is
based in part on the work of the Independent JPEG Group.

* Visual studio 2015 (instructions by [tgfrerer](https://github.com/tgfrerer) and [mattfelsen](https://github.com/mattfelsen))
  * turboJPEG libraries for vs2015 compiled straight off the sources using the following recipe:
  * download [turbojpeg source v1.4.1](http://sourceforge.net/projects/libjpeg-turbo/files/1.4.1/libjpeg-turbo-1.4.1.tar.gz/download)
  * download [nasm (net assembler)](http://www.nasm.us/pub/nasm/releasebuilds/2.11.08/win32/nasm-2.11.08-installer.exe)
  * add `nasm.exe` to your `%PATH%` environment variable
    * this depends on where you installed nasm, but should be something like `C:\Users\YOUR_USERNAME\AppData\Local\nasm`
    * edit in `Control Panel > System > Advanced system settings > Environment variables > Path`
  * use `cmake-gui.exe` to build visual studio project files
  * open and compile `libjpeg-turbo.sln` in `Debug` and `Release` modes
  * find `turbojpeg-static.lib` in `build\[Debug|Release]` and copy into the proper locations in the ofxTurboJpeg addon
