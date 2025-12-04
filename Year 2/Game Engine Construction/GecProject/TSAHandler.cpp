#include <filesystem>

#include "TSAHandler.h"
#include "DocumentHandler.h"


TSAHandler* TSAHandler::m_instance = nullptr;


// Create instance of self
void TSAHandler::CreateInstance(void) {
	if (m_instance == nullptr)
		m_instance = new TSAHandler();
}


// Create instance of self
void TSAHandler::CreateInstance(const int newScale) {
	if (m_instance == nullptr)
		m_instance = new TSAHandler(newScale);
}


// Add a new animation to the animation collection and return it
Animation* TSAHandler::NewAnimation(TextureAtlas* pTextureAtlas) {
	if (pTextureAtlas == nullptr) { return nullptr; }

	Animation* pAnimation = new Animation;
	AnimationGroup* pAnimationGroup = new AnimationGroup;
	std::string tempName;

	for (SubTexture* i : pTextureAtlas->subTextures) {
		if (std::isdigit(i->name.at(i->name.size() - 1))) { // Check if the sub-texture is a group
			tempName = i->name.substr(0, i->name.size() - 1); // Get the name without number to temp
			if (pAnimationGroup->name == tempName) // Same group
				pAnimationGroup->subTextures.push_back(i);
			else if (pAnimationGroup->name == "") { // New group
				pAnimationGroup->name = tempName;
				pAnimationGroup->subTextures.push_back(i);
			} else { // Different group
				pAnimation->animationGroups.push_back(pAnimationGroup);
				pAnimationGroup = new AnimationGroup;
				pAnimationGroup->name = tempName;
				pAnimationGroup->subTextures.push_back(i);
			}
		} else { // The sub-texture is single
			if (pAnimationGroup->name != "") {
				pAnimation->animationGroups.push_back(pAnimationGroup);
				pAnimationGroup = new AnimationGroup;
			}
			pAnimationGroup->name = i->name;
			pAnimationGroup->subTextures.push_back(i);
			pAnimation->animationGroups.push_back(pAnimationGroup);
			pAnimationGroup = new AnimationGroup;
		}
	}
	
	if (pAnimationGroup->name == "") { delete pAnimationGroup; } // Release memory if created a empty structure
	else { pAnimation->animationGroups.push_back(pAnimationGroup); } // Push into animation if not empty

	pAnimation->texture.loadFromFile(pTextureAtlas->imagePath);
	pAnimation->image.loadFromFile(pTextureAtlas->imagePath);

	pAnimation->currentAnimation = pAnimation->animationGroups[0];
	pAnimation->currentFrame = 0;

	pAnimation->rectSource.left = pAnimation->currentAnimation->subTextures[0]->left;
	pAnimation->rectSource.top = pAnimation->currentAnimation->subTextures[0]->top;
	pAnimation->rectSource.width = pAnimation->currentAnimation->subTextures[0]->width;
	pAnimation->rectSource.height = pAnimation->currentAnimation->subTextures[0]->height;

	pAnimation->sprite.setTexture(pAnimation->texture);
	pAnimation->sprite.setTextureRect(pAnimation->rectSource);
	pAnimation->sprite.setScale(scale, scale);

	return pAnimation;
}


// Add a new animation with only a specific animation groupto the animation collection and return it
Animation* TSAHandler::NewAnimation(TextureAtlas* pTextureAtlas, std::string specificAnimationGroup) {
	if (pTextureAtlas == nullptr) { return nullptr; }

	Animation* pAnimation = new Animation;
	AnimationGroup* pAnimationGroup = new AnimationGroup;
	std::string tempName;

	pAnimationGroup->name = specificAnimationGroup;
	for (SubTexture* i : pTextureAtlas->subTextures) {
		if (i->name == specificAnimationGroup) { // single
			pAnimationGroup->subTextures.push_back(i);
			break;
		} else if (i->name.substr(0, i->name.size() - 1) == specificAnimationGroup) { // multiple
			pAnimationGroup->subTextures.push_back(i);

			if (std::isalpha(i->name.back())) {
				pAnimationGroup->name = i->name;
				pAnimation->animationGroups.push_back(pAnimationGroup);
				pAnimationGroup = new AnimationGroup;
			}
		}
	}
	if (pAnimationGroup == nullptr)
		delete pAnimationGroup;
	pAnimation->animationGroups.push_back(pAnimationGroup);

	pAnimation->texture.loadFromFile(pTextureAtlas->imagePath);
	pAnimation->image.loadFromFile(pTextureAtlas->imagePath);

	pAnimation->currentAnimation = pAnimation->animationGroups[0];
	pAnimation->currentFrame = 0;

	pAnimation->rectSource.left = pAnimation->currentAnimation->subTextures[0]->left;
	pAnimation->rectSource.top = pAnimation->currentAnimation->subTextures[0]->top;
	pAnimation->rectSource.width = pAnimation->currentAnimation->subTextures[0]->width;
	pAnimation->rectSource.height = pAnimation->currentAnimation->subTextures[0]->height;

	pAnimation->sprite.setTexture(pAnimation->texture);
	pAnimation->sprite.setTextureRect(pAnimation->rectSource);
	pAnimation->sprite.setScale(scale, scale);

	return pAnimation;
}


// Change the animation to next group
void TSAHandler::ChangeAnimation(Animation* pAnimation) {
	if (pAnimation == nullptr) {
		std::cout << "Error : animation not found .\n"; // When animation not found
		return;
	}

	for (int i = 0; i < pAnimation->animationGroups.size() - 1; i++) { // Search for current animation group
		if (pAnimation->animationGroups[i] == pAnimation->currentAnimation) {
			if (i == pAnimation->animationGroups.size() - 1)
				pAnimation->currentAnimation = pAnimation->animationGroups[0]; // If reach the end of vector , back to the first
			else
				pAnimation->currentAnimation = pAnimation->animationGroups[i + 1]; // Normal situation , to the next one

			pAnimation->rectSource.left = pAnimation->currentAnimation->subTextures[0]->left;
			pAnimation->rectSource.top = pAnimation->currentAnimation->subTextures[0]->top;
			pAnimation->rectSource.width = pAnimation->currentAnimation->subTextures[0]->width;
			pAnimation->rectSource.height = pAnimation->currentAnimation->subTextures[0]->height;

			pAnimation->sprite.setTextureRect(pAnimation->rectSource);
			return;
		}
	}

	return;
}


// Change the animation to next group
void TSAHandler::ChangeAnimation(BaseEntity* entity) {
	Animation* pAnimation = entity->GetAnimation();

	ChangeAnimation(pAnimation);
}


// Change the animation to specific group
void TSAHandler::ChangeAnimation(Animation* pAnimation, std::string animationGroupName) {
	if (pAnimation == nullptr) {
		std::cout << "Error : animation not found .\n"; // When animation not found
		return;
	}

	for (AnimationGroup* i : pAnimation->animationGroups) { // Search for current animation group
		if (i->name == animationGroupName) {
			pAnimation->currentAnimation = i;
			pAnimation->currentFrame = 0;

			pAnimation->rectSource.left = pAnimation->currentAnimation->subTextures[0]->left;
			pAnimation->rectSource.top = pAnimation->currentAnimation->subTextures[0]->top;
			pAnimation->rectSource.width = pAnimation->currentAnimation->subTextures[0]->width;
			pAnimation->rectSource.height = pAnimation->currentAnimation->subTextures[0]->height;

			pAnimation->sprite.setTextureRect(pAnimation->rectSource);
			return;
		}
	}
	std::cout << "Error : animation group not found .\n"; // When animation not found
	return;
}


// Change the animation to specific group
void TSAHandler::ChangeAnimation(BaseEntity* entity, std::string animationGroupName) {
	Animation* pAnimation = entity->GetAnimation();

	ChangeAnimation(pAnimation, animationGroupName);
}


void TSAHandler::UpdateSprite(BaseEntity* entity) {
	Animation* pAnimation = entity->GetAnimation();

	if (pAnimation == nullptr) {
		std::cout << "Error : animation not found"; // When animation not found
		return;
	}

	int size = pAnimation->currentAnimation->subTextures.size() - 1;
	if (size != 0) {
		if (pAnimation->currentFrame == size)
			pAnimation->currentFrame = 0;
		else
			pAnimation->currentFrame++;
		pAnimation->rectSource.left = pAnimation->currentAnimation->subTextures[pAnimation->currentFrame]->left;
		pAnimation->rectSource.top = pAnimation->currentAnimation->subTextures[pAnimation->currentFrame]->top;
		pAnimation->rectSource.width = pAnimation->currentAnimation->subTextures[pAnimation->currentFrame]->width;
		pAnimation->rectSource.height = pAnimation->currentAnimation->subTextures[pAnimation->currentFrame]->height;

		pAnimation->sprite.setTextureRect(pAnimation->rectSource);
	}
}