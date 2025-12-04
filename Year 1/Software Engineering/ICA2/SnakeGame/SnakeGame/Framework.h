#pragma once
void StartFramework();
bool UpdateFramework();
void EndFramework();
bool QuitCheck();

void DrawShape(sf::CircleShape shape);
void DrawShape(sf::RectangleShape shape);
void DrawShape(sf::ConvexShape shape);