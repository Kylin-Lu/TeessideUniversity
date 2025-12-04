#include "World.h"

#include "InputHandler.h"
#include "TSAHandler.h"


#include "BaseEntity.h"
#include "Wall.h"
#include "Player.h"
#include "AI.h"
#include "AIDummy.h"
#include "AINormal.h"
#include "AISmart.h"
#include "Bullet.h"
#include "Blocks.h"
#include "ExplosionAnimation.h"

#include <iostream>


// The world map is 17 * 13
// Each block of the map is 64px * 64px (set as blockSize)
// The tilesheet used is 16px * 16px , which is enlarged

// Player : Silver , wasd key to move , j key to fire
// Dummy AI : Yellow , basic random movement , no wall collide detection , 100 score
// Normal AI : Green , basic random movement , change direction and fire if possible when collide , 200 score
// Smart? AI : Red , move toward player , fire when it thinks it can hit player , 500 score


World::World() {
    // Create handlers instances
    TSAHandler::CreateInstance(4);
    InputHandler::CreateInstance();
    SFXHandler::CreateInstance();

    window = nullptr;

    baseSprite = ownDocumentHandler.ReadFromXML("Data/Textures/NES-BattleCityJPN-GeneralSprites.xml");
    map = ownDocumentHandler.ReadFromTXT("Data/Maps/Map1.txt");

    ///// SFX /////
    SOUND.Load("Switch", "Data/SFX/Switch.wav");
    SOUND.Load("Fire", "Data/SFX/Fire.wav");
    SOUND.Load("Hit", "Data/SFX/Hit.wav");
    SOUND.Load("Explo", "Data/SFX/Explo.wav");
    SOUND.Load("Score", "Data/SFX/Score.wav");
    SOUND.Load("Pick", "Data/SFX/Pick.wav");
    SOUND.Load("Lose", "Data/SFX/Lose.wav");
    SOUND.Load("Win", "Data/SFX/Win.wav");

    player = new Player(this, TSA.NewAnimation(baseSprite), std::string("Player"), 0.5f, 3.2f, ToGamePos(8, 0));
    Tanks.push_back(player);

    life = 4;

    std::cout << "You are calling the initial constractor , which is not the correct way to doing . Please use the one with RenderWindow .";
}


World::World(sf::RenderWindow* newWindow, EDiffuculty newDiffuculty) {
    // Create handlers instances
    TSAHandler::CreateInstance(4);
    InputHandler::CreateInstance();
    SFXHandler::CreateInstance();

    window = newWindow;
    diffuculty = newDiffuculty;

    baseSprite = ownDocumentHandler.ReadFromXML("Data/Textures/NES-BattleCityJPN-GeneralSprites.xml");
    map = ownDocumentHandler.ReadFromTXT("Data/Maps/Map1.txt");

    ///// SFX /////
    SOUND.Load("Switch", "Data/SFX/Switch.wav");
    SOUND.Load("Fire", "Data/SFX/Fire.wav");
    SOUND.Load("Hit", "Data/SFX/Hit.wav");
    SOUND.Load("Explo", "Data/SFX/Explo.wav");
    SOUND.Load("Score", "Data/SFX/Score.wav");
    SOUND.Load("Pick", "Data/SFX/Pick.wav");
    SOUND.Load("Lose", "Data/SFX/Lose.wav");
    SOUND.Load("Win", "Data/SFX/Win.wav");

    player = new Player(this, TSA.NewAnimation(baseSprite), std::string("Player"), 0.5f, 3.2f, ToGamePos(8, 0));
    Tanks.push_back(player);

    switch (diffuculty)
    {
    case EDiffuculty::EEasy:
        life = 8;
        break;
    case EDiffuculty::ENormal:
        life = 4;
        break;
    case EDiffuculty::EHard:
        life = 2;
        break;
    case EDiffuculty::EHell:
    default:
        life = 0;
        break;
    }
}


World::~World() {
    std::cout << "\n ------- Game Finished ------- \n";

    Clear();

    TSAHandler::DeleteInstance();
    InputHandler::DeleteInstance();
    SFXHandler::DeleteInstance();

    std::cout << "\n ------- World System Down ------- \n";
}


// Create the Starting entities
void World::StartWorld(void) {
    // four walls
    collideableEntities.push_back(new Wall(std::string("WallL"), ToWindowPos(0, 0), ToWindowPos(0.5f, 14.f)));
    collideableEntities.push_back(new Wall(std::string("WallU"), ToWindowPos(0.5f, 0.f), ToWindowPos(17.f, 0.5f)));
    collideableEntities.push_back(new Wall(std::string("WallD"), ToWindowPos(0.5f, 13.5f), ToWindowPos(17.f, 0.5f)));
    collideableEntities.push_back(new Wall(std::string("WallR"), ToWindowPos(17.5f, 0.f), ToWindowPos(3.5f, 14.f)));

    for (int i = 0; i < map->name.size(); i++) { // generate map
        if (map->type[i] == "Block") {
            collideableEntities.push_back(new Blocks(TSA.NewAnimation(baseSprite, map->name[i]), ToGamePos(map->position[i].x, map->position[i].y), map->hp[i]));
        }
    }

    for (int i = 0; i < 20; i++) // bullet pool
        bullets.push_back(new Bullet(TSA.NewAnimation(baseSprite, "Bullet"), sf::Vector2f(4000.0f, 4000.0f), EDirection::ENone));

    for (int i = 0; i < 20; i++) // explosion pool
        explosions.push_back(new ExplosionAnimation(TSA.NewAnimation(baseSprite, "Explo"), sf::Vector2f(4000.0f, 4000.0f)));

    for (int i = 0; i < 4; i++) { // life pool
        lifes.push_back(new BaseEntity(TSA.NewAnimation(baseSprite, "Icon"), ToGamePos(18, 3 + i)));
        lifes.push_back(new BaseEntity(TSA.NewAnimation(baseSprite, "Icon"), ToGamePos(19, 3 + i)));
    }

    for (int i = 0; i < 5; i++) // Score UI
        UIs.push_back(new BaseEntity(TSA.NewAnimation(baseSprite, "Number"), ToGamePos(17.5f + (i * 0.5f), 1.0f)));

    // AIs
    Tanks.push_back(new AIDummy(this, TSA.NewAnimation(baseSprite), std::string("AI0"), 0.5f, 3.2f, ToGamePos(2, 12)));
    Tanks.push_back(new AINormal(this, TSA.NewAnimation(baseSprite), std::string("AI1"), 0.5f, 3.2f, ToGamePos(8, 12)));
    Tanks.push_back(new AISmart(this, TSA.NewAnimation(baseSprite), std::string("AI2"), 0.5f, 3.2f, ToGamePos(14, 12)));
}


// Update the sprites of entities
void World::UpdateSprite(void) {
    for (TankEntity* i : Tanks)
        TSA.UpdateSprite(i);

    for (ExplosionAnimation* i : explosions)
        i->Update();

    // Show scores
    TSA.ChangeAnimation(UIs[0], std::string("Number") + char(65 + int(score / 10000)));
    TSA.ChangeAnimation(UIs[1], std::string("Number") + char(65 + int(score / 1000 - int(score / 10000) * 10)));
    TSA.ChangeAnimation(UIs[2], std::string("Number") + char(65 + int(score / 100 - int(score / 1000) * 10)));
}


// Update the Game World
void World::UpdateWorld(void) {
    for (int i = 0; i < Tanks.size(); i++) { // loop throught tank entities
        Tanks[i]->MovementInput(); // get user input for player and AI movements simulation

        for (CollideableEntity* j : collideableEntities) { // loop through collideable entities
            if (j->GetAlive()) {
                if (ownCollisionHandler.CheckCollisionBox(Tanks[i], j)) // check collision
                    Tanks[i]->ReMove(); // revoke the movement
            }
        }

        for (int j = i + 1; j < Tanks.size(); j++) { // loop through other tanks
            if (ownCollisionHandler.CheckCollisionBox(Tanks[i], Tanks[j])) { // check collision
                if (i == 0) {
                    Tanks[i]->Hit(Tanks[j]->GetDamage());
                    Tanks[j]->Hit(Tanks[i]->GetDamage());
                } else {
                    Tanks[i]->Switch();
                    Tanks[j]->Switch();
                }
            }
        }
    }

    for (Bullet* i : bullets) { // loop through bullets
        if (i->GetAlive()) { // only update if alive(active)
            i->Move(); // movement of bullet

            for (CollideableEntity* j : collideableEntities) { // loop through collideable entities
                if (j->GetAlive()) {
                    if (ownCollisionHandler.CheckCollisionBox(i, j)) { // check collision
                        i->Hit();
                        j->Hit(i->GetDamage());
                    }
                }
            }

            for (TankEntity* j : Tanks) { // loop through tank entities
                if (ownCollisionHandler.CheckCollisionBox(i, j)) { // check collision
                    if (i->GetOwner() != j) { // hit if not owned by target
                        i->Hit();
                        j->Hit(i->GetDamage());
                    }
                }
            }
        }
    }

    if (!Tanks[0]->GetAlive()) { // player dead respawn
        life--;
        Tanks[0]->Respawn(ToGamePos(8, 0));
    }
    if (!Tanks[1]->GetAlive()) // AIDummy dead respawn
        Tanks[1]->Respawn(ToGamePos(2, 12));

    if (!Tanks[2]->GetAlive()) // AINormal dead respawn
        Tanks[2]->Respawn(ToGamePos(8, 12));

    if (!Tanks[3]->GetAlive()) // AISmart dead respawn
        Tanks[3]->Respawn(ToGamePos(14, 12));

    if (life < 0 || score >= 99900) { // check if no life left or score limit , game over
        switch (GameOver(score)) {
        case 0:
            Restart();
            break;
        case -1:
        default:
            window->close();
            break;
        }
    }
}


// Draw the Game World to window
void World::DrawWorld(void) {
    for (TankEntity* i : Tanks) { // player and AIs first to make sure they are at buttom
        TSA.Draw(i, window);
        if (debugMode)
            TSA.Draw(i->GetCollisionBox(), window);
    }

    for (ExplosionAnimation* i : explosions) { // explosions on top of tanks and under others
        if (i->IsActive()) {
            TSA.Draw(i, window);
        }
    }

    for (Bullet* i : bullets) { // bullets
        if (i->GetAlive()) {
            TSA.Draw(i, window);
            if (debugMode)
                TSA.Draw(i->GetCollisionBox(), window);
        }
    }

    for (CollideableEntity* i : collideableEntities) { // collideable entities
        if (i->GetAlive()) {
            if (i->GetHealth() < 9990) { // check if it's wall
                TSA.Draw(i, window);

                if (debugMode)
                    TSA.Draw(i->GetCollisionBox(), window);
            }
            else
                TSA.Draw(i->GetCollisionBox(), window);
        }
    }

    for (BaseEntity* i : UIs) // UIs on the most top
        TSA.Draw(i, window);

    for (int i = 0; i < life; i++)
        TSA.Draw(lifes[i], window);
}


// Game over menu , return 0 to start a new game , -1 to end
int World::GameOver(int score) {
    if (score < 99900) {
        SOUND.Play("Lose");
    } else {
        SOUND.Play("Win");
        score = 99900;
    }
    sf::RenderWindow gMenu(sf::VideoMode(800, 440), "Gameover");

    // Game over sign
    BaseEntity go(TSA.NewAnimation(baseSprite, "GameOver"), sf::Vector2f(300.f, 50.f));
    go.GetAnimation()->sprite.setScale(6, 6);
    TSA.Draw(&go, &gMenu);

    // Show score
    BaseEntity numb(TSA.NewAnimation(baseSprite, "Number"), sf::Vector2f(200.f, 200.f));
    numb.GetAnimation()->sprite.setScale(10, 10);
    TSA.ChangeAnimation(&numb, std::string("Number") + char(65 + int(score / 10000)));
    TSA.Draw(&numb, &gMenu);
    numb.GetAnimation()->sprite.setPosition(sf::Vector2f(280.f, 200.f));
    TSA.ChangeAnimation(&numb, std::string("Number") + char(65 + int(score / 1000 - int(score / 10000) * 10)));
    TSA.Draw(&numb, &gMenu);
    numb.GetAnimation()->sprite.setPosition(sf::Vector2f(360.f, 200.f));
    TSA.ChangeAnimation(&numb, std::string("Number") + char(65 + int(score / 100 - int(score / 1000) * 10)));
    TSA.Draw(&numb, &gMenu);
    numb.GetAnimation()->sprite.setPosition(sf::Vector2f(440.f, 200.f));
    TSA.ChangeAnimation(&numb, "NumberA");
    TSA.Draw(&numb, &gMenu);
    numb.GetAnimation()->sprite.setPosition(sf::Vector2f(520.f, 200.f));
    TSA.ChangeAnimation(&numb, "NumberA");
    TSA.Draw(&numb, &gMenu);

    // Text
    sf::Font font;
    if (!font.loadFromFile("Data/arial.ttf")) // error for file not found
        std::cout << "Error : font file not exist .\n";
    sf::Text text("Press [Y] to play again", font, 64);
    text.setPosition(sf::Vector2f(80.f, 320.f));
    text.setFillColor(sf::Color(255, 255, 0));
    gMenu.draw(text);

    gMenu.display();

    while (gMenu.isOpen()) {
        sf::Event event; // events
        while (gMenu.pollEvent(event)) {
            switch (event.type) {
            case sf::Event::Closed:
                gMenu.close();
                return -1;
            default:
                break;
            }
        }

        if (INPUT.IsKeybordKeyPressed(EKeyboard::eY)) {
            SOUND.Play("Switch");
            return 0;
        }
    }
    return -1;
}


// Clear all data
void World::Clear(void) {
    map->name.clear();
    map->name.resize(0);
    map->type.clear();
    map->type.resize(0);
    map->hp.clear();
    map->hp.resize(0);
    map->position.clear();
    map->position.resize(0);
    delete map;

    for (TankEntity* i : Tanks)
        delete i;
    Tanks.clear();
    Tanks.resize(0);

    for (Bullet* i : bullets)
        delete i;
    bullets.clear();
    bullets.resize(0);

    for (ExplosionAnimation* i : explosions)
        delete i;
    explosions.clear();
    explosions.resize(0);

    for (CollideableEntity* i : collideableEntities)
        delete i;
    collideableEntities.clear();
    collideableEntities.resize(0);

    for (BaseEntity* i : UIs)
        delete i;
    UIs.clear();
    UIs.resize(0);

    for (BaseEntity* i : lifes)
        delete i;
    lifes.clear();
    lifes.resize(0);
}


// Restart the game world
void World::Restart(void) {
    Clear();

    baseSprite = ownDocumentHandler.ReadFromXML("Data/Textures/NES-BattleCityJPN-GeneralSprites.xml");
    map = ownDocumentHandler.ReadFromTXT("Data/Maps/Map1.txt");

    player = new Player(this, TSA.NewAnimation(baseSprite), std::string("Player"), 0.5f, 3.2f, ToGamePos(8, 0));
    Tanks.push_back(player);

    switch (diffuculty)
    {
    case EDiffuculty::EEasy:
        life = 8;
        break;
    case EDiffuculty::ENormal:
        life = 4;
        break;
    case EDiffuculty::EHard:
        life = 2;
        break;
    case EDiffuculty::EHell:
    default:
        life = 0;
        break;
    } score = 0;

    StartWorld();
}
