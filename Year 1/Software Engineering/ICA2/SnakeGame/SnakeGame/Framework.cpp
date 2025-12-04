#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <chrono>
#include <thread>

#include "Framework.h"
#include "MouseInput.h"

extern int gScreenWidth;
extern int gScreenHeight;
extern int gTimeDelayMS;

sf::RenderWindow gWindow;

void StartFramework() {
	gWindow.create(sf::VideoMode(gScreenWidth, gScreenHeight), "Snake game");
}

bool UpdateFramework() {
	if (!gWindow.isOpen())
		return false;

	// Handle events	
	sf::Event event;
	while (gWindow.pollEvent(event)) {
		switch (event.type) {
		case sf::Event::Closed:
			if (QuitCheck()) {
				gWindow.close();
			}
			break;
		default:
			break;
		}
	}

	// Get the window to display its contents
	gWindow.display();

	std::this_thread::sleep_for(std::chrono::milliseconds(gTimeDelayMS));

	// We must clear the winint gTimeDelayMS;dow each time round the loop
	gWindow.clear();

	return true;
}

void EndFramework() {
	gWindow.close();
}

bool QuitCheck() {
	sf::Font font;
	if (!font.loadFromFile("resources/arial.ttf"))
		return EXIT_FAILURE;

	sf::RenderWindow gQuitWindow(sf::VideoMode(400, 200), "Quit?");

	// Setup of Messages
	sf::Text confirm("Are you sure you \n   want to quit ?", font, 50);
	confirm.setPosition(10, 0);
	confirm.setColor(sf::Color(255, 255, 255, 255));
	sf::Text yes("Yes", font, 50);
	yes.setPosition(60, 130);
	yes.setColor(sf::Color(255, 255, 255, 255));
	sf::Text no("No", font, 50);
	no.setPosition(270, 130);
	no.setColor(sf::Color(255, 255, 255, 255));

	// Setup of Button shape
	sf::RectangleShape button(sf::Vector2f(160, 60));
	button.setPosition(20, 130);
	button.setFillColor(sf::Color(0, 0, 0, 255));
	button.setOutlineThickness(5);
	button.setOutlineColor(sf::Color(255, 255, 255, 255));

	// Window loop
	while (gQuitWindow.isOpen()) {
		int mouseX, mouseY;
		bool quit = false;
		bool nquit = false;

		// Mouse position decision
		GetMousePosition(gQuitWindow, mouseX, mouseY);
		if (mouseY > 130 && mouseY < 190) { // Mouse in button range
			if (mouseX > 20 && mouseX < 180) { // Mouse on "Yes" button
				yes.setColor(sf::Color(255, 0, 0, 255));
				no.setColor(sf::Color(255, 255, 255, 255));
				quit = true;
				nquit = false;
			}
			else if (mouseX > 220 && mouseX < 380) { // Mouse on "No" button
				yes.setColor(sf::Color(255, 255, 255, 255));
				no.setColor(sf::Color(255, 0, 0, 255));
				quit = false;
				nquit = true;
			}
			else{ // Mouse not on button but in range
				yes.setColor(sf::Color(255, 255, 255, 255));
				no.setColor(sf::Color(255, 255, 255, 255));
				quit = false;
				nquit = false;
			}
		}
		else { // Mouse not in button range
			yes.setColor(sf::Color(255, 255, 255, 255));
			no.setColor(sf::Color(255, 255, 255, 255));
			quit = false;
			nquit = false;
		}

		// Handle events	
		sf::Event quitWindowEvent;
		while (gQuitWindow.pollEvent(quitWindowEvent)) {
			switch (quitWindowEvent.type) { 
			case sf::Event::Closed: // Quit game if quit window
				gQuitWindow.close();
				return true;
				break;
			case sf::Event::MouseButtonPressed: // When mouse pressed
				if (gQuitWindow.hasFocus()) { // Check on focus
					if (quit) { // When "Yes" button click quit game
						gQuitWindow.close();
						return true;
						break;
					}
					else if (nquit) { // When "No" button click back to game
						gQuitWindow.close();
						return false;
						break;
					}
				}
			}
		}

		// Drawing
		button.setPosition(20, 130);
		gQuitWindow.draw(button);
		button.setPosition(220, 130);
		gQuitWindow.draw(button);
		gQuitWindow.draw(confirm);
		gQuitWindow.draw(yes);
		gQuitWindow.draw(no);

		gQuitWindow.display();

		std::this_thread::sleep_for(std::chrono::milliseconds(100));

		gQuitWindow.clear();
	}
}

// DrawShape
void DrawShape(sf::CircleShape shape) {
	gWindow.draw(shape);
}
void DrawShape(sf::RectangleShape shape) {
	gWindow.draw(shape);
}
void DrawShape(sf::ConvexShape shape) {
	gWindow.draw(shape);
}