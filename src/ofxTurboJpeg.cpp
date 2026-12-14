#include "ofxTurboJpeg.h"
#include <limits>

ofxTurboJpeg::ofxTurboJpeg(){

	handleCompress = tjInitCompress();
	if (handleCompress == NULL){
		ofLogError("ofxTurboJpeg") << "Error in tjInitCompress():" << tjGetErrorStr();
	}

	handleDecompress = tjInitDecompress();
	if (handleDecompress == NULL){
		ofLogError("ofxTurboJpeg") << "Error in tjInitDeCompress():" << tjGetErrorStr();
	}
}

ofxTurboJpeg::~ofxTurboJpeg(){
	if (handleCompress){
		tjDestroy(handleCompress);
	}
	if (handleDecompress){
		tjDestroy(handleDecompress);
	}
	
	handleCompress = NULL;
	handleDecompress = NULL;
}


bool ofxTurboJpeg::load(ofPixels & pix, const string & path){
	return load(pix, ofBufferFromFile(path, true));
}

bool ofxTurboJpeg::load(ofPixels & pix, const ofBuffer & buf){
	if (!handleDecompress || buf.size() == 0 || buf.size() > (std::numeric_limits<unsigned long>::max)()){
		pix.clear();
		return false;
	}

	// Older TurboJPEG headers take a mutable pointer even for read-only input.
	auto * data = reinterpret_cast<unsigned char *>(const_cast<char *>(buf.getData()));
	const auto size = static_cast<unsigned long>(buf.size());
	int width, height, subsampling;
	if (tjDecompressHeader2(handleDecompress, data, size, &width, &height, &subsampling) != 0){
		ofLogError("ofxTurboJpeg") << "JPEG header decode failed: " << tjGetErrorStr();
		pix.clear();
		return false;
	}

	const bool gray = subsampling == TJSAMP_GRAY;
	// ofPixels compares allocation sizes in bits, which can overflow on 32-bit builds.
	const size_t bitsPerPixel = gray ? 8 : 24;
	if (width <= 0 || height <= 0 || size_t(width) > (std::numeric_limits<size_t>::max)() / height / bitsPerPixel){
		ofLogError("ofxTurboJpeg") << "Invalid JPEG dimensions " << width << "x" << height;
		pix.clear();
		return false;
	}

	pix.allocate(width, height, gray ? OF_PIXELS_GRAY : OF_PIXELS_RGB);
	if (!pix.isAllocated()) return false;
	if (tjDecompress2(handleDecompress, data, size, pix.getData(), width, 0, height,
					  gray ? TJPF_GRAY : TJPF_RGB, 0) != 0){
		ofLogError("ofxTurboJpeg") << "JPEG decode failed: " << tjGetErrorStr();
		pix.clear();
		return false;
	}
	return true;
}

void ofxTurboJpeg::save(ofBuffer & buf, const ofPixels & pix, int jpegQuality){
	buf.clear();
	if (!handleCompress || !pix.isAllocated()) return;

	int format;
	switch (pix.getPixelFormat()){
		case OF_PIXELS_GRAY: format = TJPF_GRAY; break;
		case OF_PIXELS_RGB:  format = TJPF_RGB; break;
		case OF_PIXELS_RGBA: format = TJPF_RGBA; break;
		case OF_PIXELS_BGR:  format = TJPF_BGR; break;
		case OF_PIXELS_BGRA: format = TJPF_BGRA; break;
		default:
			ofLogError("ofxTurboJpeg") << "Unsupported JPEG input format " << pix.getPixelFormat();
			return;
	}

	const int subsampling = format == TJPF_GRAY ? TJSAMP_GRAY : TJSAMP_444;
	unsigned char * output = nullptr;
	unsigned long size = 0;
	int result = tjCompress2(handleCompress, const_cast<unsigned char *>(pix.getData()),
		pix.getWidth(), 0, pix.getHeight(), format, &output, &size, subsampling, jpegQuality, 0);
	if (result == 0){
		buf.set(reinterpret_cast<const char *>(output), size);
	}else{
		ofLogError("ofxTurboJpeg") << "JPEG encode failed: " << tjGetErrorStr();
	}
	tjFree(output);
}

void ofxTurboJpeg::save(const ofPixels& pix, const string & path, int jpegQuality){
	ofBuffer buf;
	save(buf, pix, jpegQuality);
	if (buf.size() > 0) ofBufferToFile(path, buf, true);
}
