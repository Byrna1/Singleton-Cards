#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class SpriteTexture
{
	std::string fileName;
	sf::IntRect rect;

public:
	void setFileName(std::string name)
	{
		fileName = name;
	}
	std::string getFileName()
	{
		return fileName;
	}
	void setRect(sf::IntRect value)
	{
		rect = value;
	}
	sf::IntRect getRect()
	{
		return rect;
	}
};