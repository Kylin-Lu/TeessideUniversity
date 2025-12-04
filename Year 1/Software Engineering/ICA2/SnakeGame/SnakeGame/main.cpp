/*
  Games Software Engineering GAD1006-N
  Snake ICA start project 
  
  Project set up to use SFML
  SFML documentation: https://www.sfml-dev.org/learn.php
*/
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <chrono>
#include <thread>

#include "MouseInput.h"
#include "Game.h"

sf::RenderWindow gMenu(sf::VideoMode(800, 500), "Ready to play?");
sf::Color white = sf::Color(255, 255, 255, 255);
sf::Color red = sf::Color(255, 0, 0, 255);

int main(void)
{
	bool secondPlayer = false;
	int numbAI = 1;

	sf::Font font;
	if (!font.loadFromFile("resources/arial.ttf"))
		return EXIT_FAILURE;

	// Setup of Messages
	sf::Text title("Gluttonous Snake", font, 90);
	title.setPosition(50, 20);
	title.setColor(white);

	sf::Text player("Second player :", font, 50);
	player.setPosition(50, 200);
	player.setColor(white);
	sf::Text yes("Yes", font, 50);
	yes.setPosition(470, 200);
	yes.setColor(white);
	sf::Text no("No", font, 50);
	no.setPosition(660, 200);
	no.setColor(red);

	sf::Text ai("Number of AI :", font, 50);
	ai.setPosition(50, 300);
	ai.setColor(white);
	sf::Text numb1("1", font, 50);
	numb1.setPosition(415, 300);
	numb1.setColor(red);
	sf::Text numb2("2", font, 50);
	numb2.setPosition(495, 300);
	numb2.setColor(white);
	sf::Text numb3("3", font, 50);
	numb3.setPosition(575, 300);
	numb3.setColor(white);
	sf::Text numb4("4", font, 50);
	numb4.setPosition(655, 300);
	numb4.setColor(white);
	sf::Text numb5("5", font, 50);
	numb5.setPosition(735, 300);
	numb5.setColor(white);

	sf::Text start("Start", font, 50);
	start.setPosition(200, 400);
	start.setColor(sf::Color(255, 255, 255, 255));
	sf::Text quit("Quit", font, 50);
	quit.setPosition(500, 400);
	quit.setColor(sf::Color(255, 255, 255, 255));

	// Setup of Button shape
	sf::RectangleShape buttonS(sf::Vector2f(60, 60));
	buttonS.setFillColor(sf::Color(0, 0, 0, 0));
	buttonS.setOutlineThickness(5);
	buttonS.setOutlineColor(sf::Color(255, 255, 255, 255));
	sf::RectangleShape buttonM(sf::Vector2f(140, 60));
	buttonM.setFillColor(sf::Color(0, 0, 0, 0));
	buttonM.setOutlineThickness(5);
	buttonM.setOutlineColor(sf::Color(255, 255, 255, 255));

    while (gMenu.isOpen()) {
		int mouseX, mouseY;

		// Handle events	
		sf::Event quitWindowEvent;
		while (gMenu.pollEvent(quitWindowEvent)) {
			switch (quitWindowEvent.type) {
			case sf::Event::Closed: // Quit game if quit window
				gMenu.close();
				return 0;
				break;
			case sf::Event::MouseButtonPressed: // When mouse pressed
				if (gMenu.hasFocus()) { // Check on focus
					GetMousePosition(gMenu, mouseX, mouseY);
					if ((mouseY >= 200) && (mouseY <= 260)) { // Second player choice button
						if ((mouseX >= 440) && (mouseX <= 580)) { // Button yes
							yes.setColor(red);
							no.setColor(white);
							secondPlayer = true;
						}
						else if ((mouseX >= 620) && (mouseX <= 760)) { // Button no
							yes.setColor(white);
							no.setColor(red);
							secondPlayer = false;
						}
					}
					else if ((mouseY >= 300) && (mouseY <= 360)) { // Number of AI choice button
						if ((mouseX >= 400) && (mouseX <= 460)) { // Button 1
							numb1.setColor(red);
							numb2.setColor(white);
							numb3.setColor(white);
							numb4.setColor(white);
							numb5.setColor(white);
							numbAI = 1;
						}
						else if ((mouseX >= 480) && (mouseX <= 540)) { // Button 2
							numb1.setColor(white);
							numb2.setColor(red);
							numb3.setColor(white);
							numb4.setColor(white);
							numb5.setColor(white);
							numbAI = 2;
						}
						else if ((mouseX >= 560) && (mouseX <= 620)) { // Button 3
							numb1.setColor(white);
							numb2.setColor(white);
							numb3.setColor(red);
							numb4.setColor(white);
							numb5.setColor(white);
							numbAI = 3;
						}
						else if ((mouseX >= 640) && (mouseX <= 700)) { // Button 4
							numb1.setColor(white);
							numb2.setColor(white);
							numb3.setColor(white);
							numb4.setColor(red);
							numb5.setColor(white);
							numbAI = 4;
						}
						else if ((mouseX >= 720) && (mouseX <= 780)) { // Button 5
							numb1.setColor(white);
							numb2.setColor(white);
							numb3.setColor(white);
							numb4.setColor(white);
							numb5.setColor(red);
							numbAI = 5;
						}
					}
					else if ((mouseY >= 400) && (mouseY <= 460)) { // Start or Quit button
						if ((mouseX >= 185) && (mouseX <= 325)) { // Button Start
							gMenu.close();
						}
						else if ((mouseX >= 475) && (mouseX <= 615)) { // Button Quit
							gMenu.close();
							return 0;
						}
					}
				}
			}
		}

		gMenu.draw(title);
		gMenu.draw(player);
		buttonM.setPosition(440, 200);
		gMenu.draw(buttonM);
		gMenu.draw(yes);
		buttonM.setPosition(620, 200);
		gMenu.draw(buttonM);
		gMenu.draw(no);

		gMenu.draw(ai);
		buttonS.setPosition(400, 300);
		gMenu.draw(buttonS);
		gMenu.draw(numb1);
		buttonS.setPosition(480, 300);
		gMenu.draw(buttonS);
		gMenu.draw(numb2);
		buttonS.setPosition(560, 300);
		gMenu.draw(buttonS);
		gMenu.draw(numb3);
		buttonS.setPosition(640, 300);
		gMenu.draw(buttonS);
		gMenu.draw(numb4);
		buttonS.setPosition(720, 300);
		gMenu.draw(buttonS);
		gMenu.draw(numb5);

		buttonM.setPosition(185, 400);
		gMenu.draw(buttonM);
		gMenu.draw(start);
		buttonM.setPosition(475, 400);
		gMenu.draw(buttonM);
		gMenu.draw(quit);
		gMenu.display();

		std::this_thread::sleep_for(std::chrono::milliseconds(250));

		gMenu.clear();
    }

    Game myGame(secondPlayer, numbAI);
    myGame.StartGame();

    return 0;
}