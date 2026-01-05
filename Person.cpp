#include "Person.h"

namespace PP
{
	Person::Person(int xLoc, int yLoc, int width, int height) {
		p_xLoc = xLoc;
		p_yLoc = yLoc;
		p_width = width;
		p_height = height;
	
		p_isMoving = false;

	}

	int Person::GetXPosition() const {
		return p_xLoc;
	}


	void Person::SetXPosition(int newX) {
		p_xLoc = newX;
	}

	Person::~Person() {
		//delete this;
		;
	}
	

    void Person::DrawStickFigure(sf::RenderWindow& window)
    { 
		//TODO: add parameter for animation of walking (will have it so out of 30 number frames, 
		// it will be changing the rotation of the legs (and maybe arms)). It will be an int parameter called frameNumber 
		// and will be module 30
		
        // Calculate proportions based on width and height parameters
        float headRadius = p_width / 4.0;
        float bodyLength = p_height / 3.0;
        float armLength = p_width / 4.0;
        float legLength = p_height / 3.0;

        // Head (circle) - centered at the top
        int headTop = p_yLoc - p_height / 2;
        int headBottom = headTop + headRadius * 2;
		sf::CircleShape head(headRadius,20);
		head.setFillColor(sf::Color(74, 112, 164));
		head.setPosition(sf::Vector2f(static_cast<float>(p_xLoc) - headRadius, static_cast<float>(headTop)));
		p_allBounds.push_back(head.getGlobalBounds());
        
        // Body (line from head to waist)
        int bodyTop = headBottom;
        int bodyBottom = bodyTop + bodyLength;
		sf::RectangleShape body(sf::Vector2f(2.0f, bodyLength));
		body.setFillColor(sf::Color(74, 112, 164));
		body.setPosition(sf::Vector2f(static_cast<float>(p_xLoc) - 1.0f, static_cast<float>(bodyTop)));
		p_allBounds.push_back(body.getGlobalBounds());

        // Arms (centered on the body)
        int armsY = bodyTop + bodyLength / 2;
		sf::RectangleShape leftArm(sf::Vector2f(armLength, 2.0f));
		sf::RectangleShape rightArm(sf::Vector2f(armLength, 2.0f));
		leftArm.setFillColor(sf::Color(74, 112, 164));
		rightArm.setFillColor(sf::Color(74, 112, 164));
		leftArm.setPosition(sf::Vector2f(static_cast<float>(p_xLoc) - armLength, static_cast<float>(armsY)));
		rightArm.setPosition(sf::Vector2f(static_cast<float>(p_xLoc), static_cast<float>(armsY)));
		p_allBounds.push_back(leftArm.getGlobalBounds());
		p_allBounds.push_back(rightArm.getGlobalBounds());

        // Legs (from body bottom)
		sf::RectangleShape leftLeg(sf::Vector2f(2.0f, legLength));
		sf::RectangleShape rightLeg(sf::Vector2f(2.0f, legLength));
		leftLeg.setFillColor(sf::Color(74, 112, 164));
		rightLeg.setFillColor(sf::Color(74, 112, 164));
		leftLeg.setPosition(sf::Vector2f(static_cast<float>(p_xLoc) - 1.0f, static_cast<float>(bodyBottom)));
		rightLeg.setPosition(sf::Vector2f(static_cast<float>(p_xLoc) - 1.0f, static_cast<float>(bodyBottom)));
		//rightLeg.setPosition(sf::Vector2f(static_cast<float>(p_xLoc) + armLength / 2 - 1.0f, static_cast<float>(bodyBottom)));
		p_allBounds.push_back(leftLeg.getGlobalBounds());
		p_allBounds.push_back(rightLeg.getGlobalBounds());

		leftLeg.setRotation(sf::degrees(-30.0f));
		rightLeg.setRotation(sf::degrees(30.0f));
        
		window.draw(head);
		window.draw(body);
		window.draw(leftArm);
		window.draw(rightArm);
		window.draw(leftLeg);
		window.draw(rightLeg);
    }


	sf::FloatRect Person::GetBoundingBox() const {
		float padding = 2.0f;  

		return sf::FloatRect(sf::Vector2f(p_xLoc - (p_width / 2 - padding), p_yLoc - (p_height/2 - padding)),
			sf::Vector2f(p_width - padding * 2, p_height + (padding * 2)));
		//return sf::FloatRect(
		//	p_xLoc + (p_width - totalWidth) / 2 - padding,  // Centered
		//	p_yLoc - padding,                              // From head top
		//	totalWidth + (padding * 2),               // Width with padding
		//	totalHeight + (padding * 2)               // Height with padding
		//);
	}

}
