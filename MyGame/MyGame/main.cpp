#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <Windows.h>
#include "AppState.h"
#include <ctime>
#include "Functions.h"



int main()
{
    AppState appStateNow = AppState::Start;
    Cart cart;

    sf::Font font;
    LoadFont(font, "fonts/VT323-Regular.ttf");

    bool wasLeftButtonPressed = false;
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);


    unsigned int width = 1920;
    unsigned int height = 1080;

    sf::RenderWindow window(sf::VideoMode({ width, height }), "Virtual Supermarket!", sf::Style::Default);
    window.setFramerateLimit(60);


    sf::Texture superMarket;
    LoadImageFromFile(superMarket, "Images/StoreFront.png");

    sf::Sprite superMarketBackground(superMarket);
    superMarketBackground.setPosition(sf::Vector2f(0, 0));


    sf::Texture receiptCircle;
    LoadImageFromFile(receiptCircle, "Images/ReceiptCircle.png");

    sf::Sprite rcpSprite(receiptCircle);
    rcpSprite.scale(sf::Vector2f(0.5, 0.5));
    rcpSprite.setPosition(sf::Vector2f(0, 50));

    sf::Texture receipt;
    LoadImageFromFile(receipt, "Images/Receipt.png");

    sf::Sprite receiptSprite(receipt);
    receiptSprite.setPosition(sf::Vector2f(60, 75));
    receiptSprite.scale(sf::Vector2f(0.3, 0.3));

    sf::Texture receiptDialogueBox;
    LoadImageFromFile(receiptDialogueBox, "Images/Dialogue Box(Upside Down).png");


    sf::Sprite receiptDialogueBoxSprite(receiptDialogueBox);
    receiptDialogueBoxSprite.setPosition(sf::Vector2f(40, 200));
    receiptDialogueBoxSprite.scale(sf::Vector2f(0.8, 0.8));

    sf::Texture menuOptionEnter;
    LoadImageFromFile(menuOptionEnter, "Images/MenuOptions.png");

    sf::Sprite menuOptionEnterSprite(menuOptionEnter);
    menuOptionEnterSprite.setPosition(sf::Vector2f(842, 650));
    menuOptionEnterSprite.scale(sf::Vector2f(0.5, 0.5));

    sf::Sprite menuOptionQuitSprite(menuOptionEnter);
    menuOptionQuitSprite.setPosition(sf::Vector2f(842, 800));
    menuOptionQuitSprite.scale(sf::Vector2f(0.5, 0.5));

    sf::Text message(font);
    message.setString("See Receipts?");
    message.setFillColor(sf::Color::Black);
    CenterTextInBox(message, receiptDialogueBoxSprite);

    sf::Text messageEnter(font);
    messageEnter.setString("Enter");
    messageEnter.setFillColor(sf::Color::White);
    CenterTextInBox(messageEnter, menuOptionEnterSprite);

    sf::Text messageExit(font);
    messageExit.setString("Exit");
    messageExit.setFillColor(sf::Color::White);
    CenterTextInBox(messageExit, menuOptionQuitSprite);

    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            // Check for window close event
            if (event->is<sf::Event::Closed>())
                window.close();


        }

        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
        bool isLeftButtonPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

        std::cout << "X: " << mousePos.x;
        std::cout << " Y: " << mousePos.y << "\n\n";
        window.clear();
     

        if (appStateNow == AppState::Start)
        {
            window.draw(superMarketBackground);
            window.draw(rcpSprite);
            window.draw(receiptSprite);
            window.draw(menuOptionEnterSprite);
            window.draw(menuOptionQuitSprite);
            window.draw(messageEnter);
            window.draw(messageExit);

            bool hoveringEnter = UpdateHoverWithText(menuOptionEnterSprite, messageEnter, mousePosF);
            bool hoverExit = UpdateHoverWithText(menuOptionQuitSprite, messageExit, mousePosF);
            bool mouseOverReceipt = IsMouseOverCircle(rcpSprite, mousePosF);

            if (mouseOverReceipt)
            {
                window.draw(receiptDialogueBoxSprite);

                
                

                window.draw(message);

                
                if (isLeftButtonPressed && !wasLeftButtonPressed)
                {
                    appStateNow = AppState::Receipts;
                    FadeHelper(window, false, 1);
                    ViewReceipt(window, appStateNow, font);
                    FadeInHelper(window, 1, AppState::Start);
                }
            }

            if (hoverExit && isLeftButtonPressed && !wasLeftButtonPressed)
            {
                window.close();
            }

            if (hoveringEnter && isLeftButtonPressed && !wasLeftButtonPressed)
            {
                FadeHelper(window, false);
                appStateNow = AppState::Menu;
                RunSuperMarket(window, appStateNow, font, cart);
                BlockScreen(window);
                FadeInHelper(window,1, AppState::Start);
            }


        }


        
        wasLeftButtonPressed = isLeftButtonPressed;
        window.display();
       
    }

    return 0;
}