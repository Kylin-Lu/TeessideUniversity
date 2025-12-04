#include <filesystem>
#include <fstream>
#include <SFML/Graphics.hpp>

#include "DocumentHandler.h"


// Read a texture from xml file
TextureAtlas* DocumentHandler::ReadFromXML(string filename) {
	// Check if file exist
	if (!(filesystem::exists(filename))) {
		cout << "Error , object file does not exist .\n";
		exit(1);
	}

	// Check if file already opened
	for (TextureAtlas* i : openedXMLFiles) {
		if (i->filename == filename)
			return i;
	}

	TextureAtlas* pTextureAtlas = new TextureAtlas;
	string text;

	ifstream file(filename); // Open file
	getline(file, text); // Get the first line

	cout << text;

	// Search index for two ""
	size_t start = text.find('"');
	size_t end = text.find('"', start + 1);

	pTextureAtlas->filename = filename; // Set filename
	pTextureAtlas->imagePath = filename.substr(0, filename.find_last_of('/') + 1)
		+ text.substr(start + 1, end - start - 1); // Set image path read from xml

	while (getline(file, text)) {
		if (text == "</TextureAtlas>") { break; } // Check if the end of atlas
		if (text != "") { // Check if the line is not empty
			SubTexture* pSubTexture = new SubTexture;

			// Search index for first two "" and get name of sub-texture in between
			start = text.find('"');
			end = text.find('"', start + 1);
			pSubTexture->name = text.substr(start + 1, end - start - 1);

			// Search index for second two "" and get x of sub-texture in between
			start = text.find('"', end + 1);
			end = text.find('"', start + 1);
			pSubTexture->left = stoi(text.substr(start + 1, end - start - 1));

			// Search index for third two "" and get y of sub-texture in between
			start = text.find('"', end + 1);
			end = text.find('"', start + 1);
			pSubTexture->top = stoi(text.substr(start + 1, end - start - 1));

			// Search index for forth two "" and get width of sub-texture in between
			start = text.find('"', end + 1);
			end = text.find('"', start + 1);
			pSubTexture->width = stoi(text.substr(start + 1, end - start - 1));

			// Search index for fifth two "" and get height of sub-texture in between
			start = text.find('"', end + 1);
			end = text.find('"', start + 1);
			pSubTexture->height = stoi(text.substr(start + 1, end - start - 1));

			pTextureAtlas->subTextures.push_back(pSubTexture);
		}
	}

	file.close(); // Close the file

	openedXMLFiles.push_back(pTextureAtlas);

	return pTextureAtlas;
}

GameMap* DocumentHandler::ReadFromTXT(string filename) {
	// Check if file exist
	if (!(filesystem::exists(filename))) {
		cout << "Error , object file does not exist .\n";
		exit(1);
	}

	GameMap* pGameMap = new GameMap;
	string text;

	ifstream file(filename); // Open file

	// Set x and y to -1 for easier debug
	int x = -1;
	int y = -1;

	// the text start at 0 , and set end to -1 for easier debug
	int start = 0;
	int end = -1;

	while (getline(file, text)) { // Read game map
		end = text.find(' '); // find the first space
		pGameMap->name.push_back(text.substr(start, end)); // name is the first string before first space

		start = end;
		end = text.find(' ', start + 1); // find the second space
		pGameMap->type.push_back(text.substr(start + 1, end - start - 1)); // type is the second string between first and second space

		start = end;
		end = text.find(' ', start + 1); // find the third space
		pGameMap->hp.push_back(stoi(text.substr(start + 1, end - start - 1))); // hp is the first integer between second and third space

		start = end;
		end = text.find(' ', start + 1); // find the forth space
		x = stoi(text.substr(start + 1, end - start - 1)); // x of position is the second integer between third and forth space

		start = end;
		end = text.find('\n'); // find the end of text
		y = stoi(text.substr(start + 1, end - start - 1)); // y of position is the third integer at the end of the text

		pGameMap->position.push_back(sf::Vector2f(x, y)); // push back position

		// set x and y back to -1 for easier debug
		x = -1;
		y = -1;

		// reset start and end
		start = 0;
		end = -1;
	}

	file.close(); // Close the file

	return pGameMap;
}