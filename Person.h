#pragma once
#include <SFML/Graphics.hpp>

namespace PP 
{
	class Person {
	public:
		
		Person(int xLoc, int yLoc, int width, int height);
		~Person();
		void UpdatePosition(int newX, int newY);
		void DrawStickFigure(sf::RenderWindow& window);

		void MoveToBufferZone(int bufferX, int bufferY);
		bool isMoving() const;
		void Stop();
		int GetXPosition() const;
		int GetYPosition() const { return p_yLoc; }
		void SetXPosition(int newX);
		int getWidth() const { return p_width; }
		int getHeight() const { return p_height; }
		std::vector<sf::FloatRect> getAllBounds() const { return p_allBounds; }
		
		sf::FloatRect GetBoundingBox() const;
	private:
		int p_xLoc;
		int p_yLoc;
		int p_width;
		int p_height;	
		bool p_isMoving;
		
		std::vector<sf::FloatRect> p_allBounds;

		
	};


}