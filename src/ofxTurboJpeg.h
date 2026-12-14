#pragma once

#include "ofMain.h"

#include "turbojpeg.h"

class ofxTurboJpeg
{

public:

	ofxTurboJpeg();
	~ofxTurboJpeg();

	// Grayscale JPEGs yield one channel, color JPEGs yield RGB. Failed loads clear pix.
	bool load(ofPixels & pix, const string & path);
	bool load(ofPixels & pix, const ofBuffer & buf);

	void save(const ofPixels & img, const string & path, int jpegQuality = 90);
	void save(ofBuffer & buf, const ofPixels & pix, int jpegQuality = 90);

	template <class T>
	bool compress( T & img, int jpegQuality, ofBuffer & buffer){

		save(buffer, img.getPixels(), jpegQuality);
		return buffer.size() > 0;
	}

private:

	tjhandle handleCompress;
	tjhandle handleDecompress;

};
