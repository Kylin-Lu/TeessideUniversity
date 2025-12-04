#pragma once

#include <iostream>

#include "Structures.h"

using namespace std;

class DocumentHandler {
public:
	DocumentHandler() { cout << "DocumentHandler is online .\n"; };
	~DocumentHandler() {
		for (TextureAtlas* i : openedXMLFiles) {
			for (SubTexture* j : i->subTextures) {
				delete j;
			}
			delete i;
		}
		openedXMLFiles.clear();
		openedXMLFiles.resize(0);

		for (GameMap* i : openedTXTFiles) {
			delete i;
		}
		openedTXTFiles.clear();
		openedTXTFiles.resize(0);

		cout << "DocumentHandler is down , memory released .\n";
	};

	TextureAtlas* ReadFromXML(string filename);
	GameMap* ReadFromTXT(string filename);

private:
	vector<TextureAtlas*> openedXMLFiles;
	vector<GameMap*> openedTXTFiles;
};

