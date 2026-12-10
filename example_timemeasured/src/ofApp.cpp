#include "ofApp.h"


//--------------------------------------------------------------
void ofApp::setup(){

	float framerate = 5;
	ofBackground(0);
	ofSetFrameRate(framerate);
}

//--------------------------------------------------------------
void ofApp::update(){

	bool turboLoaded = false;

	// load with turboJPG //////////////////////////
	{
		TS_SCOPE("load turbo jpeg");
		turboLoaded = turbo.load(turboJpegLoadedImage.getPixels(), "loadTest.jpg");
		if (turboLoaded) turboJpegLoadedImage.update();
	}

	
	// load with freeImage //////////////////////////
	{
		TS_SCOPE("load freeImage jpeg");
		bool ok = freeImageLoadedImage.load("loadTest.jpg");
		if (ok) freeImageLoadedImage.update();
	}


	// save with turboJPG //////////////////////////
	{
		TS_SCOPE("save turbo jpeg");
		if (turboLoaded) turbo.save(turboJpegLoadedImage.getPixels(), "save turbo.jpg", 75);
	}

	// save with freeImage //////////////////////////
	{
		TS_SCOPE("save freeImage jpeg");
		freeImageLoadedImage.save("freeImge.jpg", OF_IMAGE_QUALITY_BEST);
	}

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
