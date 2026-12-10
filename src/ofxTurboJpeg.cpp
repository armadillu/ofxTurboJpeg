#include "ofxTurboJpeg.h"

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


bool ofxTurboJpeg::load(ofPixels &pix, const string & path){
	ofBuffer buf = ofBufferFromFile(path, true);
	if (buf.size() == 0) return false;
	return load(pix, buf);
}


bool ofxTurboJpeg::load(ofPixels &pix, const ofBuffer& buf){
	if (!handleDecompress || buf.size() == 0) return false;

	int w, h;
	int subsamp;
	int ok = tjDecompressHeader2(handleDecompress, (unsigned char*)buf.getData(), buf.size(), &w, &h, &subsamp);

	if (ok != 0){
		ofLogError("ofxTurboJpeg") << "Error in tjDecompressHeader2():" << tjGetErrorStr() ;
		return false;
	}

	pix.allocate(w, h, 3);
	tjDecompress(handleDecompress, (unsigned char*)buf.getData(), buf.size(), pix.getData(), w, 0, h, 3, 0);
	return true;
}


void ofxTurboJpeg::save(ofBuffer &buf, const ofPixels& pix, int jpegQuality){
	if (!handleCompress || !pix.isAllocated()) return;

	if (pix.getImageType() == OF_IMAGE_COLOR)
	{
		unsigned char * output = nullptr;
		unsigned long size = 0;
		int result = tjCompress2(handleCompress, const_cast<unsigned char *>(pix.getData()),
			pix.getWidth(), 0, pix.getHeight(), TJPF_RGB, &output, &size, TJSAMP_444, jpegQuality, 0);
		if (result == 0) {
			buf.set(reinterpret_cast<const char *>(output), size);
		} else {
			ofLogError("ofxTurboJpeg") << "Error in tjCompress2(): " << tjGetErrorStr();
		}
		tjFree(output);
	}
	else if (pix.getImageType() == OF_IMAGE_COLOR_ALPHA)
	{
		ofPixels p;
		p.allocate(pix.getWidth(), pix.getHeight(), 3);
		
		const unsigned char *src = pix.getData();
		unsigned char *dst = p.getData();
		
		int num = pix.getWidth() * pix.getHeight();
		for (int i = 0; i < num; i++)
		{
			dst[0] = src[0];
			dst[1] = src[1];
			dst[2] = src[2];
			src += 4;
			dst += 3;
		}
		
		save(buf, p, jpegQuality);
	}
	else if (pix.getImageType() == OF_IMAGE_GRAYSCALE)
	{
		ofPixels p;
		p.allocate(pix.getWidth(), pix.getHeight(), 3);
		
		const unsigned char *src = pix.getData();
		unsigned char *dst = p.getData();
		
		int num = pix.getWidth() * pix.getHeight();
		for (int i = 0; i < num; i++)
		{
			dst[0] = src[0];
			dst[1] = src[0];
			dst[2] = src[0];
			src += 1;
			dst += 3;
		}
		
		save(buf, p, jpegQuality);
	} 
}

void ofxTurboJpeg::save(const ofPixels& pix, const string & path, int jpegQuality){
	ofBuffer buf;
	save(buf, pix, jpegQuality);
	if (buf.size() > 0) ofBufferToFile(path, buf, true);
}

int ofxTurboJpeg::getTJPixelFormat( ofImageType fmt ){
	switch (fmt){
		case OF_IMAGE_COLOR:
			return TJPF_RGB;
		case OF_IMAGE_COLOR_ALPHA:
			return TJPF_RGBA;
		case OF_IMAGE_GRAYSCALE:
			return TJPF_GRAY;
		case OF_IMAGE_UNDEFINED:
			return TJPF_RGB;
	}
	ofLogError("ofxTurboJpeg") << "getTJPixelFormat() unknown imageType!";
	return 0;
}
