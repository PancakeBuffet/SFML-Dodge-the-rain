#include <SFML/Graphics.hpp>
#include "Person.h"
#include <thread>
#include <mutex>
#include <random>
#include <vector>
#include <map>
#include <atomic>
#include <chrono>  
#include <string>  
#include <sstream>  
#include <iomanip> 
#include <array>
#include <fstream>
#include <windows.h>
using namespace PP;

struct Raindrop {
    sf::RectangleShape shape;
    sf::Vector2f speed;
};
enum GameState {
    MENU,      // Waiting for space to start
    PLAYING,   // Game is running
    GAME_OVER  // Game ended (optional)
};
GameState currentGameState = MENU;

std::atomic<int> raindropCount{ 0 };
bool weRunning = false;
const int maxRaindrops = 50;
const int screenWidth = 1200, screenHeight = 600;
long lastNewRaindrop = 15000;
int deltaNewRaindrop = 1000;    //this number will also go down from a random number of 10-50
std::vector<Raindrop> raindrops;  //Out of laziness I am making the raindrops rectangles of different lengths
std::vector<int> activeRaindropIndices;



//every 10 seconds will add 1 raindrop to the vector, raindrops will always be falling         
sf::Color purpleRainColor = sf::Color(230, 230, 250);
std::mutex raindropMutex;

//Timer variables
sf::Clock gameClock;
bool timerRunning = false;
sf::Font timerFont; 
sf::Text timerText(timerFont);

//Menu variables
sf::Font gameFont;
sf::Text menuText(gameFont);
sf::Text instructionText(gameFont);

std::array<int,3> topThreeScores[];

PP::Person mainPlayer(0,0,0,0);
//as time progresses, make the maxRaindropSpeed faster, and make the time between new raindrops shorter
float maxRaindropSpeed = 0.017f;        //best is around 0.1f
float minRaindropSpeed = 0.0061f;
float gravity = 0.0001f;
float dragCoefficient = 0.0000012f;
int temp = 0;
long gamePoints = 0;

std::string formatTime(sf::Time elapsed) {
    // Convert to total seconds
    int totalSeconds = static_cast<int>(elapsed.asSeconds());

    // Calculate minutes and seconds
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    int milliseconds = elapsed.asMilliseconds() % 1000;

    // Format as MM:SS.mmm
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << minutes << ":"
        << std::setfill('0') << std::setw(2) << seconds << "."
        << std::setfill('0') << std::setw(3) << milliseconds;

    return ss.str();
}
void updateTimerDisplay() {
    if (timerRunning) {
        sf::Time elapsed = gameClock.getElapsedTime();
        timerText.setString(formatTime(elapsed));
        
		//here we could calculate gamePoints based on time survived
		//every 10 seconds survived gives 100 points
        gamePoints = (static_cast<long>(elapsed.asSeconds()) % 10) * 10;
    }
}

void initializeMenu() {
    // Load font (you'll need a .ttf file in your project folder)
    if (!gameFont.openFromFile("PIXEAB__.ttf")) {
        // arial.ttf
        // const sf::Font font2("PIXEAB__.ttf");
        // Fallback: create default text
    }

    // Set up main menu text
    menuText.setFont(gameFont);
    menuText.setString("DODGE THE RAIN");
    menuText.setCharacterSize(60);
    menuText.setFillColor(sf::Color::White);
    menuText.setStyle(sf::Text::Bold);

    // Center the title
    sf::FloatRect textBounds = menuText.getLocalBounds();
    //menuText.setOrigin(screenWidth / 2, textBounds.height / 2);
    menuText.setPosition(sf::Vector2f(200.0f, 200.0f));  // Center of 1200x600 window

    // Set up instruction text
    instructionText.setFont(gameFont);
    instructionText.setString("Press 'Enter' to Start");
    instructionText.setCharacterSize(30);
    instructionText.setFillColor(sf::Color::Yellow);

    // Center the instruction
    sf::FloatRect instrBounds = instructionText.getLocalBounds();
    //instructionText.setOrigin(instrBounds.width / 2, instrBounds.height / 2);
    instructionText.setPosition(sf::Vector2f(250, 300));

    // Optional: Add blinking animation
	// (You'd need a clock to make it blink) / a fade in/out effect
}

void dropRandomRain(sf::RenderWindow& window)
{
    static std::mt19937 ahsnap(std::random_device{}());
    std::uniform_real_distribution<float> distX(0.0f, float(screenWidth));
    //std::uniform_real_distribution<float> randomSpeed(minRaindropSpeed, maxRaindropSpeed);
	//will drop purple rain at random positions at the top of the window and fall to the bottom
    int numbo = 0;
	//std::this_thread::sleep_for(std::chrono::milliseconds(2500)); //wait before starting the rain
	float deltaTime = 0.006f; 
    float windowHeight = static_cast<float>(window.getSize().y);
    while (weRunning) {
		
		if (currentGameState == PLAYING) {
            std::lock_guard<std::mutex> lock(raindropMutex);
            //auto copyOfRaindrops = raindrops;   //I heard using a copy instead of the actual pointers works better for multithreading


            for (auto& it : raindrops) {
                sf::Vector2f position = it.shape.getPosition();

                //it->setPosition(sf::Vector2f(position.x, position.y +10));
                if (it.speed.y < maxRaindropSpeed) {
                    it.speed.y += gravity * deltaTime;

                    float drag = dragCoefficient * it.speed.y * it.speed.y;
                    it.speed.y -= drag * deltaTime;

                    if (it.speed.y > maxRaindropSpeed) {
                        it.speed.y = maxRaindropSpeed;
                    }
                }
                sf::Vector2f newPosition = sf::Vector2f(position.x,
                    position.y + it.speed.y * deltaTime);

                sf::Vector2f newSpeed = sf::Vector2f(it.speed.x, it.speed.y);
                it.shape.setPosition(newPosition);
                it.speed = newSpeed;


                if (it.shape.getPosition().y >= windowHeight) {
                    it.shape.setPosition(sf::Vector2f(distX(ahsnap), it.shape.getSize().y)); // Reset to top
                    it.speed = sf::Vector2f(0.0f, 0.0f); // Reset speed
                }

            }
        }
        else {
			std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Sleep briefly when not playing
        }
    }
}
void addARaindrop(sf::RenderWindow& window) {
	if (currentGameState != PLAYING)
        return;
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> distX(0, window.getSize().x - 5);
    std::uniform_int_distribution<int> distLength(10, 30);

    // Generate random position and length for the raindrop
    int xPos = distX(rng);
    int length = distLength(rng);
    // Create a new raindrop (rectangle shape)
    
    Raindrop raindrop = Raindrop();
    raindrop.shape = sf::RectangleShape(sf::Vector2f(5.0f, static_cast<float>(length)));
	raindrop.shape.setFillColor(purpleRainColor);
    raindrop.shape.setPosition(sf::Vector2f(static_cast<float>(xPos), 5.0f)); // Start at the top of the window
	raindrop.speed = sf::Vector2f(0.0f, 0.0f);
    
    std::lock_guard<std::mutex> lock(raindropMutex);
	raindrops.push_back(raindrop);
	raindropCount++;

    // TODO: ADD SMART POINTERS TO PREVENT MEMORY LEAKS:
    // std::vector<std::unique_ptr<sf::RectangleShape>> raindrops;
    // raindrops.push_back(std::make_unique<sf::RectangleShape>(...));
}

bool MaxRaindropsHit() {
    return raindropCount >= maxRaindrops;
}

void slowlyAddRain(sf::RenderWindow& window) {
    //this thread will slowly be adding rain more and more into the game until max is reached
    while(weRunning && !MaxRaindropsHit()){
        if (currentGameState == PLAYING && !MaxRaindropsHit()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(lastNewRaindrop));
            addARaindrop(window);
            lastNewRaindrop -= deltaNewRaindrop;
            if (deltaNewRaindrop >= 250)
                deltaNewRaindrop -= (10 + rand() % 41);
        }
        else {
            // Sleep briefly if not playing
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    
}

bool rainPlayerCollision(Raindrop rain, const Person& player) {
	sf::FloatRect rainBounds = rain.shape.getGlobalBounds();
    return true;
}



void resetGame() {
    std::lock_guard<std::mutex> lock(raindropMutex);
    raindrops.clear();
    raindropCount = 0;

    // Reset timing variables
    lastNewRaindrop = 21000;
    deltaNewRaindrop = 1000;

    // Reset game clock
    gameClock.restart();
    timerRunning = true;      

    // Add initial raindrop
    static std::mt19937 weee(std::random_device{}());
    std::uniform_real_distribution<float> distX(0.0f, screenWidth);
    float xxx = distX(weee);

    Raindrop testRaindrop;
    testRaindrop.shape = sf::RectangleShape(sf::Vector2f(5.0f, 20.0f));
    testRaindrop.shape.setPosition(sf::Vector2f(xxx, 10.0f));
    testRaindrop.speed = sf::Vector2f(0.0f, 0.0f);

    raindrops.push_back(testRaindrop);
    raindropCount++;
}

int main()
{
    static std::mt19937 weee(std::random_device{}());
    
    sf::RenderWindow window(sf::VideoMode({ screenWidth, screenHeight }), "SFML Dodge the Rain");
    window.setFramerateLimit(60);

    initializeMenu();
    if (!timerFont.openFromFile("arial.ttf")) {
        // Fallback: use the default font (not all SFML versions have this)
        // Or you can create a simple font:
        timerText.setString("00:00.000");
    }

    timerText.setFont(timerFont);
    timerText.setCharacterSize(24);  // Font size
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(sf::Vector2f(10.0f,10.0f));

	gameClock.restart();
	timerRunning = true;

    std::uniform_real_distribution<float> distX(0.0f, float(screenWidth));
    int foreverY = window.getSize().y - 100;
    int movableX = 300;
    float deltaX = 12.0f;

    

    float xxx = distX(weee);



	Raindrop testRaindrop;
    testRaindrop.shape = sf::RectangleShape(sf::Vector2f(5.0f, 20.0f));
	testRaindrop.shape.setPosition(sf::Vector2f(xxx, 10.0f));
	testRaindrop.speed = sf::Vector2f(0.0f, 0.0f);

    raindrops.push_back(testRaindrop); //initial raindrop to start
    raindropCount++;
    mainPlayer = Person(movableX, foreverY, 50, 100);

    std::thread rainThread(dropRandomRain, std::ref(window));
    std::thread addRainToVectorThread(slowlyAddRain, std::ref(window));
    //rainThread.join();
    //rainThread.detach();
    
	weRunning = true;
    rainThread.detach();
	addRainToVectorThread.detach();

    auto lastTime = std::chrono::high_resolution_clock::now();
    float accumulatedTime = 0.0f;
    const float fixedDeltaTime = 1.0f / 60.0f;
     
    while (window.isOpen())
    {
        //could make a "start game" screen before playing 

        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                {
                    std::lock_guard<std::mutex> lock(raindropMutex);
					weRunning = false;
                }
				std::this_thread::sleep_for(std::chrono::milliseconds(1000)); //give time for other threads to close
                window.close();
            }
            if (event->is<sf::Event::KeyPressed>()) {
                auto keyEvent = event->getIf<sf::Event::KeyPressed>();
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
                    if (currentGameState == MENU) {
                        // Start the game
                        currentGameState = PLAYING;
                        resetGame();  // Reset/initialize game
                        timerRunning = true;
                        gameClock.restart();
                    }
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
                    currentGameState = PLAYING;
                    resetGame();  // Reset/initialize game
                    timerRunning = true;
                    gameClock.restart();
                }
            }
        }
        float moveX = 0.0f;
        
        if (currentGameState == PLAYING) {

            
            // Check for continuous key presses (real-time input)
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            {
                moveX = -deltaX;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                {
                    moveX = -(deltaX * 1.85);
                }
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            {
                moveX = deltaX;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                {
                    moveX = deltaX * 1.85;
                }
            }
            //could have this at the end after all is done
            for (auto& raindrop : raindrops) {
                sf::FloatRect raindropBounds = raindrop.shape.getGlobalBounds();
                std::vector<sf::FloatRect> personBounds = mainPlayer.getAllBounds();
				sf::FloatRect playerBoundo = mainPlayer.GetBoundingBox();
                if (raindropBounds.findIntersection(playerBoundo)) {

                    currentGameState = GAME_OVER;
                    timerRunning = false;
                    break;
                }
            }



            // Apply movement if any key is pressed
            if (moveX != 0.0f)
            {
                // Calculate new X position
                float newX = mainPlayer.GetXPosition() + moveX;


                float leftBound = 0;
                float rightBound = window.getSize().x;

                if (newX >= leftBound && newX <= rightBound)
                {
                    mainPlayer.SetXPosition(newX);
                }
            }
            updateTimerDisplay();
            // Clear window
            window.clear(sf::Color(40, 40, 50));
            {
                std::lock_guard<std::mutex> lock(raindropMutex);
                for (auto raindrop : raindrops) {
                    window.draw(raindrop.shape);
                }
            }
            window.draw(timerText);
            mainPlayer.DrawStickFigure(window);

            updateTimerDisplay();
        }
        window.clear();
        if (currentGameState == MENU) {
            // Draw menu screen
            window.draw(menuText);
            window.draw(instructionText);
            // Optional: Draw some static raindrops in background for visual effect
            /*{
                std::lock_guard<std::mutex> lock(raindropMutex);
                for (auto& raindrop : raindrops) {
                    window.draw(raindrop.shape);
                }
            }*/
        }
		else if (currentGameState == PLAYING) {
            // Draw game screen
            {
                std::lock_guard<std::mutex> lock(raindropMutex);
                for (auto& raindrop : raindrops) {
                    window.draw(raindrop.shape);
                }
            }
            window.draw(timerText);
            mainPlayer.DrawStickFigure(window);


			//this here below is for debugging collision boxes
            //sf::FloatRect playerBoundo = mainPlayer.GetBoundingBox();
            //sf::RectangleShape wireframe(sf::Vector2f(playerBoundo.size.x, playerBoundo.size.y));
			
            //wireframe.setPosition(sf::Vector2f(
            //    playerBoundo.position.x ,
            //    playerBoundo.position.y));
            //wireframe.setFillColor(sf::Color::Transparent);  // No fill
            //wireframe.setOutlineThickness(2.0f);
            //wireframe.setOutlineColor(sf::Color::Red);

            //window.draw(wireframe);
        }
        else {
            gameClock.stop();
            // Draw game over screen
            sf::Text gameOverText(gameFont);
			sf::Text gameOverTitle(gameFont);
            //gameOverText.setFont(gameFont);
			gameOverTitle.setString("GAME OVER!");
			gameOverTitle.setCharacterSize(50);
            gameOverTitle.setFillColor(sf::Color::Red);
			gameOverTitle.setPosition(sf::Vector2f(200.0f, 100.0f));
            gameOverText.setString("Press 'R' to Restart\n(Hint: Use 'Space' for a boost)\n");
            gameOverText.setCharacterSize(30);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setPosition(sf::Vector2f(200.0f, 200.0f));
			//int finalScore = 1000; // Placeholder for actual score calculation
            //MM:SS.mmm
			std::string finalTime = formatTime(gameClock.getElapsedTime());
            sf::Text gameOverScoreText(timerFont);
            //std::string scoreString = "You Scored: " + std::to_string(finalScore) + " points\nYou survived for " + finalTime;
            std::string scoreString = "You survived for " + finalTime;
            gameOverScoreText.setString(scoreString);
			gameOverScoreText.setCharacterSize(30);
			gameOverScoreText.setFillColor(sf::Color::White);
			gameOverScoreText.setPosition(sf::Vector2f(200.0f, 300.0f));
            window.draw(gameOverTitle);
			window.draw(gameOverText);
			window.draw(gameOverScoreText);

        }
        window.display();
    }
    {
        std::lock_guard<std::mutex> lock(raindropMutex);
        raindrops.clear();
    }
    return 0;
}