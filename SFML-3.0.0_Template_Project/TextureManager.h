#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include "SpriteTexture.h"

class TextureManager
{
	TextureManager() {}
	std::unordered_map<std::string, sf::Texture> textures;  //Stores loaded textures, keyed by file name
	std::unordered_map<std::string, SpriteTexture> spriteTextures; //Stores SpriteTexture objects, keyed by alias

	// Loads a texture from a file (and add it to textures) if it hasn't been loaded yet
	void addTextureFile(const std::string& fileName)
	{
		// Check if the texture is already loaded
		if (textures.find(fileName) == textures.end())
		{
			// If not, create a new texture entry in textures and load it from the file
			textures[fileName] = sf::Texture();
			textures[fileName].loadFromFile(fileName);
		}
	}


public:
	static TextureManager& instance()
	{
		static TextureManager instance;
		return instance;
	}

	// Add a texture with a specific rectangle area (sf::IntRect) to sprites
	void addSpriteTexture(const std::string& fileName, const sf::IntRect& rect, const std::string& alias)
	{
		// make sure the texture is loaded
		addTextureFile(fileName);
		spriteTextures[alias] = SpriteTexture();
		spriteTextures[alias].setFileName(fileName);
		spriteTextures[alias].setRect(rect);
	}

	// Get the texture with the provided alias from spriteTextures (if it exists)
	sf::Sprite getSprite(const std::string& alias)
	{
		// look for the alias
		if (spriteTextures.find(alias) == spriteTextures.end())
		{
			throw std::runtime_error("Sprite alias not found: " + alias);
		}
		sf::Sprite spr(textures[spriteTextures[alias].getFileName()]);
		spr.setTextureRect(spriteTextures[alias].getRect());
		return spr;
	}
};