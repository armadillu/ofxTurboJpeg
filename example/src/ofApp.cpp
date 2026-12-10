#include "ofApp.h"


//--------------------------------------------------------------
void ofApp::setup(){

	ofBackground(0);

	// load with turboJPG //////////////////////////
	const bool turboLoaded = turbo.load(turboJpegLoadedImage.getPixels(), "loadTest.jpg");
	if (turboLoaded) turboJpegLoadedImage.update();

	// load with freeImage //////////////////////////
	bool loadedFree = freeImageLoadedImage.load("loadTest.jpg");
	if(loadedFree) freeImageLoadedImage.update();


	// save with turboJPG //////////////////////////
	if (turboLoaded) turbo.save(turboJpegLoadedImage.getPixels(), "save turbo.jpg", 85);

	// save with freeImage //////////////////////////
	if(loadedFree) freeImageLoadedImage.save("save freeImge.jpg", OF_IMAGE_QUALITY_BEST);

	ofLogNotice() << "setup() done!";
}

//--------------------------------------------------------------
void ofApp::update(){

}

//--------------------------------------------------------------
void ofApp::draw(){

	turboJpegLoadedImage.draw(0,0);
	freeImageLoadedImage.draw( turboJpegLoadedImage.getWidth(), 0);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
