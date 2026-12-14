#include "ofxTurboJpeg.h"
#include <stdexcept>

namespace {
void check(bool ok, const char * message){
	if (!ok) throw std::runtime_error(message);
}
}

int main(){
	try{
		ofxTurboJpeg jpeg;
		ofPixels source, decoded, reference;
		ofBuffer encoded;
		source.allocate(37, 19, OF_PIXELS_GRAY);
		for (size_t i = 0; i < source.size(); ++i) source[i] = (i * 13) % 256;
		jpeg.save(encoded, source, 95);
		check(ofLoadImage(reference, encoded) && reference.getNumChannels() == 1, "Expected a grayscale JPEG");
		check(jpeg.load(decoded, encoded) && decoded.getNumChannels() == 1, "Grayscale decode failed");
		check(decoded.getWidth() == 37 && decoded.getHeight() == 19, "Dimensions changed");
		check(decoded[0] < 16 && decoded[19] > 230, "Incorrect grayscale samples");

		// Keep the header intact and cut off the end of the compressed image.
		ofBuffer truncated(encoded.getData(), encoded.size() - 16);
		check(!jpeg.load(decoded, truncated) && !decoded.isAllocated(), "Partial decode was accepted");
		check(jpeg.load(decoded, encoded), "Decoder did not recover");
		check(!jpeg.load(decoded, ofBuffer("invalid", 7)) && !decoded.isAllocated(), "Invalid header was accepted");
		check(!jpeg.load(decoded, ofBuffer()), "Empty buffer was accepted");

		for (auto format : {OF_PIXELS_RGB, OF_PIXELS_RGBA, OF_PIXELS_BGR, OF_PIXELS_BGRA}){
			source.allocate(37, 19, format);
			source.setColor(ofColor(220, 80, 10, 0));
			jpeg.save(encoded, source, 95);
			check(jpeg.load(decoded, encoded) && decoded.getNumChannels() == 3, "Color decode failed");
			check(decoded[0] > 210 && decoded[2] < 20, "Color channels changed");
		}

		ofImage image;
		image.setUseTexture(false);
		image.getPixels().allocate(13, 9, OF_PIXELS_GRAY);
		image.getPixels().set(127);
		check(jpeg.compress(image, 90, encoded), "Grayscale compress failed");
		check(jpeg.load(decoded, encoded) && decoded.getNumChannels() == 1, "compress changed grayscale to RGB");
		jpeg.save(encoded, ofPixels());
		check(encoded.size() == 0, "Failed encode retained stale data");
		std::cout << "JPEG round-trip tests passed" << std::endl;
	}catch (const std::exception & e){
		std::cerr << e.what() << std::endl;
		return 1;
	}
}
