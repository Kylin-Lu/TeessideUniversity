/*
    GecProject - For GEC students to use as a base for their projects.
    Already has SFML linked and ImGui set up.
*/

#include "ExternalHeaders.h"
#include "RedirectCout.h"
#include "World.h"

#include <iostream>
#include <SFML/Graphics.hpp>

void DefineGUI(float averageFPS);

int main()
{
    // Redirect cout to HAPI
    outbuf ob;
    std::streambuf* sb = std::cout.rdbuf(&ob);

    // Redirect cerr
    outbuferr oberr;
    std::streambuf* sberr = std::cerr.rdbuf(&oberr);

    // Turn on memory leak checking
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    // Create the SFML window
    sf::RenderWindow window(sf::VideoMode(1344, 896), "Battle City (Fake)");

    // Set up ImGui (the UI library)
    ImGui::SFML::Init(window);    


    // World setup
    World ownWorld(&window, EDiffuculty::EEasy);

    // Entity Registed
    ownWorld.StartWorld();

    // Clock required by the UI
    sf::Clock uiDeltaClock;

    // Clock for updating game
    sf::Clock gameDeltaClock;

    // Clock for sprite
    sf::Clock spriteClock;

    // Clock for FPS
    sf::Clock fpsClock;
    
    float totalFPS = 0.0f;
    float averageFPS = 0.0f;
    int frameCount = 0;

    std::cout << "\n ------- Game Started ------- \n";

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            ImGui::SFML::ProcessEvent(window, event);

            switch (event.type) {
            case sf::Event::Closed:
                window.close();
                break;
            default:
                break;
            }
        }        

        // ImGui must be updated each frame
        ImGui::SFML::Update(window, uiDeltaClock.restart());


        // The UI gets defined each time
        DefineGUI(averageFPS);


        // Average FPS
        totalFPS += ImGui::GetIO().Framerate;
        frameCount++;
        if (fpsClock.getElapsedTime().asSeconds() > 1.0f) {
            averageFPS = totalFPS / frameCount;
            totalFPS = 0.0f;
            frameCount = 0;
            fpsClock.restart();
        }


        // Update spritre
        if (spriteClock.getElapsedTime().asSeconds() >= 0.2f) {
            ownWorld.UpdateSprite();
            
            spriteClock.restart();
        }


        // Each game update
        if (gameDeltaClock.getElapsedTime().asMilliseconds() >= 2.0f) {
            // Clear the window
            window.clear();

            ownWorld.UpdateWorld();

            ownWorld.DrawWorld();

            gameDeltaClock.restart();
        }

        // UI needs drawing last
        ImGui::SFML::Render(window);

        window.display();
    }

	ImGui::SFML::Shutdown();

    return 0;
}

// Use IMGUI for a simple on screen GUI
void DefineGUI(float averageFPS) {
    // Show a simple window that we create ourselves. We use a Begin/End pair to created a named window.
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    ImGui::Begin("GEC");				// Create a window called "3GP" and append into it.

    ImGui::Text("Application stable FPS : %.1f" , averageFPS);	      	// Display some text (you can use a format strings too)	

    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);

    ImGui::End();

    return;
}