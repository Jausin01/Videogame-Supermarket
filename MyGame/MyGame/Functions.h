#pragma once
#include <iostream>
#include "ProductsClass.h"
#include "Cart.h"
#include <fstream>
#include "TalkEnum.h"
#include <iomanip>
#include <ctime>
#include <sstream>
#include <filesystem>
#include <cmath>

void BlockScreen(sf::RenderWindow& window)
{
    // Create a rectangle the size of the window
    sf::RectangleShape blackRect(sf::Vector2f(window.getSize()));
    blackRect.setFillColor(sf::Color::Black); // full black

    window.clear();
    window.draw(blackRect); // draw on top of everything
    window.display();
}


std::string GetCurrentDateTime()
{
    std::time_t now = std::time(nullptr);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void SaveReceiptToFile(const std::string& customerName,
    const std::string& phoneNumber,
    const std::string& email,
    float totalPaid,
    const std::vector<std::pair<std::string, int>>& productList)
{
    const std::string dateTime = GetCurrentDateTime();

    
    std::string filePath;
    for (int i = 1; i <= 5; ++i)
    {
        std::string path = "receipt" + std::to_string(i) + ".txt";

        std::ifstream testFile(path);
        bool isEmpty = testFile.peek() == std::ifstream::traits_type::eof();
        testFile.close();

        if (isEmpty)
        {
            filePath = path;
            break;
        }
    }

    
    if (filePath.empty())
    {
        filePath = "receipt1.txt";
    }

    std::ofstream outFile(filePath, std::ios::trunc);
    if (!outFile.is_open())
    {
        std::cerr << "Failed to open file: " << filePath << "\n";
        return;
    }

    outFile << "=== Supermarket Receipt ===\n";
    outFile << "Customer Name: " << customerName << "\n";
    outFile << "Phone Number: " << phoneNumber << "\n";
    outFile << "Email: " << email << "\n";
    outFile << "Date & Time: " << dateTime << "\n\n";

    outFile << "Items Purchased:\n";
    for (const auto& item : productList)
    {
        outFile << "- " << item.first << " x" << item.second << "\n";
    }

    outFile << "\nTotal Paid: $" << totalPaid << "\n";
    outFile << "===========================\n";

    outFile.close();
}


bool UpdateHoverWithText(sf::Sprite& box, sf::Text& text, sf::Vector2f mousePos)
{
    bool hovered = box.getGlobalBounds().contains(mousePos);

    if (hovered)
    {
        text.setFillColor(sf::Color::Red);
    }
    else
    {
        text.setFillColor(sf::Color::White);
    }

    return hovered;
}

bool UpdateHover(sf::Sprite& box, sf::Vector2f mousePos)
{
    bool hovered = box.getGlobalBounds().contains(mousePos);


    return hovered;

}

void CenterTextInBox(sf::Text& text, const sf::Sprite& box)
{
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.position.x + textBounds.size.x / 2.f, textBounds.position.y + textBounds.size.y / 2.f));

    sf::FloatRect boxBounds = box.getGlobalBounds();
    text.setPosition(sf::Vector2f(boxBounds.position.x + boxBounds.size.x / 2.f, boxBounds.position.y + boxBounds.size.y / 2.f));
}

void LoadFont(sf::Font& font, std::string str)
{
    if (!font.openFromFile(str))
    {
        std::cerr << "ERROR::COULD NOT READ FILE" << str << "!!!" << std::endl;
    }
}

void LoadImageFromFile(sf::Texture& background, std::string str)
{
    if (!background.loadFromFile(str))
    {
        std::cerr << "ERROR::COULD NOT READ FILE" << str << "!!!" << std::endl;
    }
}

bool IsMouseOverCircle(const sf::Sprite& sprite, const sf::Vector2f& mousePos)
{
    sf::FloatRect bounds = sprite.getGlobalBounds();

    // SFML 3.0 uses .position and .size instead of .left, .top, .width, .height
    sf::Vector2f center = {
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    };

    float radius = bounds.size.x / 2.f; // assumes circle width = height
    float dx = mousePos.x - center.x;
    float dy = mousePos.y - center.y;

    float distance = std::sqrt(dx * dx + dy * dy);

    return distance <= radius;
}

void LoadProductsFromFile(const std::string& filename, std::vector<Product>& powerUp, std::vector<Product>& breakfast, std::vector<Product>& drinks, std::vector<Product>& fruits, std::vector<Product>& ingredients,std::vector<Product>& meals, std::vector<Product>& sweets)
{
    std::ifstream file(filename);
    if (!file.is_open()) 
    {
        std::cerr << "Failed to open product file: " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) 
    {
        std::stringstream ss(line);
        std::string name, priceStr, categoryStr;

        if (!std::getline(ss, name, '|') ||
            !std::getline(ss, priceStr, '|') ||
            !std::getline(ss, categoryStr)) {
            continue; // skip malformed lines
        }

        // Trim leading/trailing whitespace (basic)
        name.erase(0, name.find_first_not_of(" \t\r\n"));
        name.erase(name.find_last_not_of(" \t\r\n") + 1);
        priceStr.erase(0, priceStr.find_first_not_of(" \t\r\n"));
        priceStr.erase(priceStr.find_last_not_of(" \t\r\n") + 1);
        categoryStr.erase(0, categoryStr.find_first_not_of(" \t\r\n"));
        categoryStr.erase(categoryStr.find_last_not_of(" \t\r\n") + 1);

        float price = std::stof(priceStr);


        ProductCategory cat;
        std::vector<Product>* target = nullptr;

        if (categoryStr == "PowerUp") 
        {
            cat = ProductCategory::PowerUps;
            target = &powerUp;
        }
        else if (categoryStr == "BreakFast") 
        {
            cat = ProductCategory::BreakFast;
            target = &breakfast;
        }
        else if (categoryStr == "Drinks") 
        {
            cat = ProductCategory::Drinks;
            target = &drinks;
        }
        else if (categoryStr == "Fruits") 
        {
            cat = ProductCategory::Fruits;
            target = &fruits;
        }
        else if (categoryStr == "Ingredients") 
        {
            cat = ProductCategory::Ingredients;
            target = &ingredients;
        }
        else if (categoryStr == "Meal") 
        {
            cat = ProductCategory::Meal;
            target = &meals;
        }
        else if (categoryStr == "Sweets") 
        {
            cat = ProductCategory::Sweets;
            target = &sweets;
        }
        else 
        {
            std::cerr << "Unknown category: " << categoryStr << std::endl;
            continue;
        }

        Product p(name, price, cat);
        target->push_back(p);
    }

    file.close();
}

void FillTextVectors(const sf::Font& font,const std::vector<Product>& breakfastItems,const std::vector<Product>& drinksItems,const std::vector<Product>& fruitsItems,const std::vector<Product>& ingredientsItems,const std::vector<Product>& mealItems,const std::vector<Product>& powerUpsItems,const std::vector<Product>& sweetsItems,std::vector<sf::Text>& breakfastText,std::vector<sf::Text>& drinksText,std::vector<sf::Text>& fruitsText,std::vector<sf::Text>& ingredientsText,std::vector<sf::Text>& mealText,std::vector<sf::Text>& powerUpsText,std::vector<sf::Text>& sweetsText)
{
    // Breakfast
    breakfastText.clear();
    for (std::size_t i = 0; i < breakfastItems.size(); ++i)
    {
        const Product& item = breakfastItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        breakfastText.push_back(text);
    }

    // Drinks
    drinksText.clear();
    for (std::size_t i = 0; i < drinksItems.size(); ++i)
    {
        const Product& item = drinksItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        drinksText.push_back(text);
    }

    // Fruits
    fruitsText.clear();
    for (std::size_t i = 0; i < fruitsItems.size(); ++i)
    {
        const Product& item = fruitsItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        fruitsText.push_back(text);
    }

    // Ingredients
    ingredientsText.clear();
    for (std::size_t i = 0; i < ingredientsItems.size(); ++i)
    {
        const Product& item = ingredientsItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        ingredientsText.push_back(text);
    }

    // Meals
    mealText.clear();
    for (std::size_t i = 0; i < mealItems.size(); ++i)
    {
        const Product& item = mealItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        mealText.push_back(text);
    }

    // PowerUps
    powerUpsText.clear();
    for (std::size_t i = 0; i < powerUpsItems.size(); ++i)
    {
        const Product& item = powerUpsItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        powerUpsText.push_back(text);
    }

    // Sweets
    sweetsText.clear();
    for (std::size_t i = 0; i < sweetsItems.size(); ++i)
    {
        const Product& item = sweetsItems[i];
        sf::Text text(font);
        text.setString(item.GetName() + "\n" + item.GetPrettyPrice());
        text.setFillColor(sf::Color::Black);
        sweetsText.push_back(text);
    }
}

void CenterTheImageInTheSprite(sf::Sprite& imagem, const sf::Sprite& placeHolder)
{
    
    sf::FloatRect holderBounds = placeHolder.getGlobalBounds();
    sf::Vector2f holderPos = placeHolder.getPosition();
    sf::Vector2f holderSize(holderBounds.position.x, holderBounds.position.y);

    
    sf::FloatRect imagemBounds = imagem.getLocalBounds();
    sf::Vector2f imagemSize(imagemBounds.position.x, imagemBounds.position.y);

    
    float posX = holderPos.x + (holderSize.x - imagemSize.x) / 2.f;
    float posY = holderPos.y + (holderSize.y - imagemSize.y) / 2.f;

    imagem.setPosition(sf::Vector2f(posX, posY));
}

void FadeHelper(sf::RenderWindow& window, bool fadeIn, float duration = 1.0f)
{
    sf::RectangleShape fadeRect(sf::Vector2f(window.getSize()));
    sf::Clock clock;
    float alpha = fadeIn ? 255.f : 0.f;

    while ((fadeIn && alpha > 0.f) || (!fadeIn && alpha < 255.f))
    {
        sf::Time dt = clock.restart();

        // update alpha smoothly
        alpha += fadeIn ? -255.f * dt.asSeconds() / duration
            : 255.f * dt.asSeconds() / duration;

        // clamp alpha
        if (alpha < 0.f) alpha = 0.f;
        if (alpha > 255.f) alpha = 255.f;

        // just draw the fade on top; you draw your scene elsewhere
        fadeRect.setFillColor(sf::Color(0, 0, 0, static_cast<unsigned char>(alpha)));
        window.draw(fadeRect);
        window.display();
    }


}

void FadeInHelper(sf::RenderWindow& window, float duration = 1.0f, AppState appState = AppState::Start)
{
    sf::Texture menuBackground;
    LoadImageFromFile(menuBackground, "Images/Menu.png");
    sf::Sprite menuBackgroundSprite(menuBackground);

    sf::Texture productBackground;
    LoadImageFromFile(productBackground, "Images/InsideSupermarket.png");
    sf::Sprite productBackgroundSprite(productBackground);

    sf::Texture receiptBackground;
    LoadImageFromFile(receiptBackground, "Images/ReceiptBackground.png");
    sf::Sprite receiptBackgroundSprite(receiptBackground);

    sf::Texture cashierBackground;
    LoadImageFromFile(cashierBackground, "Images/Cashier.png");
    sf::Sprite cashierBackgroundSprite(cashierBackground);

    sf::RectangleShape fadeRect(sf::Vector2f(window.getSize()));
    sf::Clock clock;
    float alpha = 255.f; // start fully black

    while (alpha > 0.f)
    {
        sf::Time dt = clock.restart();
        alpha -= 255.f * dt.asSeconds() / duration; // decrease alpha over time
        if (alpha < 0.f) alpha = 0.f;

        window.clear();

        if (appState == AppState::Menu)
        {
            window.draw(menuBackgroundSprite);
        }
        else if (appState == AppState::Products)
        {
            window.draw(productBackgroundSprite);
        }
        else if (appState == AppState::Receipts)
        {
            window.draw(receiptBackgroundSprite);
        }
        else if (appState == AppState::Cashier)
        {
            window.draw(cashierBackgroundSprite);
        }



        fadeRect.setFillColor(sf::Color(0, 0, 0, static_cast<unsigned char>(alpha)));
        window.draw(fadeRect);
        window.display();
    }
}


sf::Text GenerateCartSummaryText(const Cart& cart, const sf::Font& font)
{
    sf::Text summary(font);
    summary.setCharacterSize(40); // ajuste conforme o tamanho da box
    summary.setFillColor(sf::Color::Black);

    std::string result;

    for (int i = 0; i < cart.GetItemCount(); ++i)
    {
        const Product& product = cart.GetProductAt(i);
        int quantity = cart.GetQuantityAt(i);

        result += product.GetName() + " x" + std::to_string(quantity) + "\n";
    }

    if (result.empty())
    {
        result = "Cart is empty!";
    }

    summary.setString(result);

    return summary;
}

void GetProducts(Cart& cart, AppState &appStateNow, sf::RenderWindow& window, sf::Font &font)
{
    FadeInHelper(window, 1, AppState::Products);
    std::vector<Product> breakfastItems;
    std::vector<Product> drinksItems;
    std::vector<Product> fruitsItems;
    std::vector<Product> ingredientsItems;
    std::vector<Product> mealItems;
    std::vector<Product> powerUpsItems;
    std::vector<Product> sweetsItems;

    LoadProductsFromFile("Products.txt", powerUpsItems, breakfastItems, drinksItems, fruitsItems, ingredientsItems, mealItems, sweetsItems);

    std::vector<sf::Text> breakfastText;
    std::vector<sf::Text> drinksText;
    std::vector<sf::Text> fruitsText;
    std::vector<sf::Text> ingredientsText;
    std::vector<sf::Text> mealText;
    std::vector<sf::Text> powerUpsText;
    std::vector<sf::Text> sweetsText;

    FillTextVectors(font, breakfastItems, drinksItems, fruitsItems, ingredientsItems, mealItems, powerUpsItems, sweetsItems, breakfastText, drinksText, fruitsText, ingredientsText, mealText, powerUpsText, sweetsText);

    bool wasLeftButtonPressed = false;
    bool returningState = false;
    bool hoverCategory8 = false;
    bool pageTurned = false;

    ProductCategory productCategoryNow;
    productCategoryNow = ProductCategory::None;

    sf::Texture menuOption;
    LoadImageFromFile(menuOption, "Images/InsideStoreOption.png");

    sf::Texture productBackground;
    LoadImageFromFile(productBackground, "Images/InsideSupermarket.png");

    sf::Sprite productBackgroundSprite(productBackground);

    sf::Sprite productCategoryOption(menuOption);
    productCategoryOption.setPosition(sf::Vector2f(1500, 100));
    productCategoryOption.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption2(menuOption);
    productCategoryOption2.setPosition(sf::Vector2f(1500, 200));
    productCategoryOption2.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption3(menuOption);
    productCategoryOption3.setPosition(sf::Vector2f(1500, 300));
    productCategoryOption3.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption4(menuOption);
    productCategoryOption4.setPosition(sf::Vector2f(1500, 400));
    productCategoryOption4.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption5(menuOption);
    productCategoryOption5.setPosition(sf::Vector2f(1500, 500));
    productCategoryOption5.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption6(menuOption);
    productCategoryOption6.setPosition(sf::Vector2f(1500, 600));
    productCategoryOption6.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption7(menuOption);
    productCategoryOption7.setPosition(sf::Vector2f(1500, 700));
    productCategoryOption7.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption8(menuOption);
    productCategoryOption8.setPosition(sf::Vector2f(1500, 850));
    productCategoryOption8.scale(sf::Vector2f(2, 2));

    sf::Sprite productCategoryOption9(menuOption);
    productCategoryOption9.setPosition(sf::Vector2f(1500, 950));
    productCategoryOption9.scale(sf::Vector2f(2, 2));

    sf::Text categoryText1(font);
    categoryText1.setString("BreakFast");
    CenterTextInBox(categoryText1, productCategoryOption);

    sf::Text categoryText2(font);
    categoryText2.setString("Drinks");
    CenterTextInBox(categoryText2, productCategoryOption2);

    sf::Text categoryText3(font);
    categoryText3.setString("Fruits");
    CenterTextInBox(categoryText3, productCategoryOption3);

    sf::Text categoryText4(font);
    categoryText4.setString("Ingredients");
    CenterTextInBox(categoryText4, productCategoryOption4);

    sf::Text categoryText5(font);
    categoryText5.setString("Meal");
    CenterTextInBox(categoryText5, productCategoryOption5);

    sf::Text categoryText6(font);
    categoryText6.setString("Power-Ups");
    CenterTextInBox(categoryText6, productCategoryOption6);

    sf::Text categoryText7(font);
    categoryText7.setString("Sweets");
    CenterTextInBox(categoryText7, productCategoryOption7);

    sf::Text categoryText8Default(font);
    categoryText8Default.setString("Getting MODE");
    CenterTextInBox(categoryText8Default, productCategoryOption8);

    sf::Text categoryText8Returning(font);
    categoryText8Returning.setString("Returning MODE");
    CenterTextInBox(categoryText8Returning, productCategoryOption8);

    sf::Text categoryText9(font);
    categoryText9.setString("Return");
    CenterTextInBox(categoryText9, productCategoryOption9);
    
    sf::Texture itemPlaceHolder;
    LoadImageFromFile(itemPlaceHolder, "Images/ItemPlaceHolder.png");

    sf::Sprite itemPlaceHolderSprite(itemPlaceHolder);
    itemPlaceHolderSprite.setPosition(sf::Vector2f(50, 50));
    itemPlaceHolderSprite.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite2(itemPlaceHolder);
    itemPlaceHolderSprite2.setPosition(sf::Vector2f(250, 50));
    itemPlaceHolderSprite2.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite3(itemPlaceHolder);
    itemPlaceHolderSprite3.setPosition(sf::Vector2f(450, 50));
    itemPlaceHolderSprite3.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite4(itemPlaceHolder);
    itemPlaceHolderSprite4.setPosition(sf::Vector2f(50, 250));
    itemPlaceHolderSprite4.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite5(itemPlaceHolder);
    itemPlaceHolderSprite5.setPosition(sf::Vector2f(250, 250));
    itemPlaceHolderSprite5.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite6(itemPlaceHolder);
    itemPlaceHolderSprite6.setPosition(sf::Vector2f(450, 250));
    itemPlaceHolderSprite6.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite7(itemPlaceHolder);
    itemPlaceHolderSprite7.setPosition(sf::Vector2f(50, 450));
    itemPlaceHolderSprite7.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite8(itemPlaceHolder);
    itemPlaceHolderSprite8.setPosition(sf::Vector2f(250, 450));
    itemPlaceHolderSprite8.scale(sf::Vector2f(0.3, 0.3));

    sf::Sprite itemPlaceHolderSprite9(itemPlaceHolder);
    itemPlaceHolderSprite9.setPosition(sf::Vector2f(450, 450));
    itemPlaceHolderSprite9.scale(sf::Vector2f(0.3, 0.3));

    sf::Texture nextPageButton;
    LoadImageFromFile(nextPageButton, "Images/NextPageButton.png");
    sf::Sprite nextPageButtonSprite(nextPageButton);
    nextPageButtonSprite.setPosition(sf::Vector2f(450, 650));
    nextPageButtonSprite.scale(sf::Vector2f(0.55, 0.5));

    sf::Texture nextPageButtonReversed;
    LoadImageFromFile(nextPageButtonReversed, "Images/NextPageButtonReverse.png");
    sf::Sprite nextPageButtonReversedSprite(nextPageButtonReversed);
    nextPageButtonReversedSprite.setPosition(sf::Vector2f(450, 650));
    nextPageButtonReversedSprite.scale(sf::Vector2f(0.55, 0.5));

    sf::Texture bacon;
    LoadImageFromFile(bacon, "Images/Products/BreakFast/Bacon.png");
    sf::Sprite baconSprite(bacon);
    baconSprite.scale(sf::Vector2f(0.6, 0.6));
    CenterTheImageInTheSprite(baconSprite, itemPlaceHolderSprite);
    baconSprite.move(sf::Vector2f(-2.5f, 5.f));

    sf::Texture egg;
    LoadImageFromFile(egg, "Images/Products/BreakFast/egg.png");
    sf::Sprite eggSprite(egg);
    eggSprite.scale(sf::Vector2f(0.6, 0.6));
    CenterTheImageInTheSprite(eggSprite, itemPlaceHolderSprite2);
    eggSprite.move(sf::Vector2f(-100, 20));

    sf::Texture pankakes;
    LoadImageFromFile(pankakes, "Images/Products/BreakFast/Pankakes.png");
    sf::Sprite pankakesSprite(pankakes);
    pankakesSprite.scale(sf::Vector2f(0.7, 0.7));
    CenterTheImageInTheSprite(pankakesSprite, itemPlaceHolderSprite3);
    pankakesSprite.move(sf::Vector2f(-190, 20));

    sf::Texture smileyBread;
    LoadImageFromFile(smileyBread, "Images/Products/BreakFast/SmilyBread.png");
    sf::Sprite smileyBreadSprite(smileyBread);
    smileyBreadSprite.scale(sf::Vector2f(0.2, 0.2));
    CenterTheImageInTheSprite(smileyBreadSprite, itemPlaceHolderSprite4);
    smileyBreadSprite.move(sf::Vector2f(0, -98));

    sf::Texture cokeMojito;
    LoadImageFromFile(cokeMojito, "Images/Products/Drinks/Coke Mojito.png");
    sf::Sprite cokeMojitoSprite(cokeMojito);
    cokeMojitoSprite.scale(sf::Vector2f(0.8, 0.8));
    CenterTheImageInTheSprite(cokeMojitoSprite, itemPlaceHolderSprite);
    cokeMojitoSprite.move(sf::Vector2f(15, 10));

    sf::Texture tequilaSunrise;
    LoadImageFromFile(tequilaSunrise, "Images/Products/Drinks/Tequila Sunrise.png");
    sf::Sprite tequilaSunriseSprite(tequilaSunrise);
    CenterTheImageInTheSprite(tequilaSunriseSprite, itemPlaceHolderSprite2);
    tequilaSunriseSprite.scale(sf::Vector2f(0.45, 0.45));
    tequilaSunriseSprite.move(sf::Vector2f(-90, 0));

    sf::Texture coke;
    LoadImageFromFile(coke, "Images/Products/Drinks/Coke.png");
    sf::Sprite cokeSprite(coke);
    cokeSprite.scale(sf::Vector2f(0.4, 0.4));
    CenterTheImageInTheSprite(cokeSprite, itemPlaceHolderSprite3);
    cokeSprite.move(sf::Vector2f(-180, 0));

    sf::Texture fanta;
    LoadImageFromFile(fanta, "Images/Products/Drinks/OrangeFanta.png");
    sf::Sprite fantaSprite(fanta);
    fantaSprite.scale(sf::Vector2f(0.4, 0.4));
    CenterTheImageInTheSprite(fantaSprite, itemPlaceHolderSprite4);
    fantaSprite.move(sf::Vector2f(25, -95));

    sf::Texture sprite;
    LoadImageFromFile(sprite, "Images/Products/Drinks/Sprite.png");
    sf::Sprite spriteSprite(sprite);
    spriteSprite.scale(sf::Vector2f(0.15, 0.15));
    CenterTheImageInTheSprite(spriteSprite, itemPlaceHolderSprite5);
    spriteSprite.move(sf::Vector2f(-75, -90));

    sf::Texture apple;
    LoadImageFromFile(apple, "Images/Products/Fruits/Apple.png");
    sf::Sprite appleSprite(apple);
    CenterTheImageInTheSprite(appleSprite, itemPlaceHolderSprite);
    appleSprite.move(sf::Vector2f(0, 10));

    sf::Texture berry;
    LoadImageFromFile(berry, "Images/Products/Fruits/berry.png");
    sf::Sprite berrySprite(berry);
    berrySprite.scale(sf::Vector2f(1.2, 1.2));
    CenterTheImageInTheSprite(berrySprite, itemPlaceHolderSprite2);
    berrySprite.move(sf::Vector2f(-110, 0));

    sf::Texture grapeFruit;
    LoadImageFromFile(grapeFruit, "Images/Products/Fruits/GrapeFruit.png");
    sf::Sprite grapeFruitSprite(grapeFruit);
    grapeFruitSprite.scale(sf::Vector2f(0.7, 0.7));
    CenterTheImageInTheSprite(grapeFruitSprite, itemPlaceHolderSprite3);
    grapeFruitSprite.move(sf::Vector2f(-190, 10));

    sf::Texture watermelon;
    LoadImageFromFile(watermelon, "Images/Products/Fruits/Watermelon.png");
    sf::Sprite watermelonSprite(watermelon);
    watermelonSprite.scale(sf::Vector2f(0.7, 0.7));
    CenterTheImageInTheSprite(watermelonSprite, itemPlaceHolderSprite4);
    watermelonSprite.move(sf::Vector2f(5, -75));

    sf::Texture butter;
    LoadImageFromFile(butter, "Images/Products/Ingredients/Butter.png");
    sf::Sprite butterSprite(butter);
    CenterTheImageInTheSprite(butterSprite, itemPlaceHolderSprite);
    butterSprite.move(sf::Vector2f(0, 20));

    sf::Texture cheese;
    LoadImageFromFile(cheese, "Images/Products/Ingredients/Cheese.png");
    sf::Sprite cheeseSprite(cheese);
    cheeseSprite.scale(sf::Vector2f(1.5, 1.5));
    CenterTheImageInTheSprite(cheeseSprite, itemPlaceHolderSprite2);
    cheeseSprite.move(sf::Vector2f(-85,10));

    sf::Texture rawSteak;
    LoadImageFromFile(rawSteak, "Images/Products/Ingredients/RawSteak.png");
    sf::Sprite rawSteakSprite(rawSteak);
    rawSteakSprite.scale(sf::Vector2f(1.5, 1.5));
    CenterTheImageInTheSprite(rawSteakSprite, itemPlaceHolderSprite3);
    rawSteakSprite.move(sf::Vector2f(-190, 20));

    sf::Texture wheat;
    LoadImageFromFile(wheat, "Images/Products/Ingredients/Wheat.png");
    sf::Sprite wheatSprite(wheat);
    CenterTheImageInTheSprite(wheatSprite, itemPlaceHolderSprite4);
    wheatSprite.move(sf::Vector2f(5, -100));

    sf::Texture hamburguer;
    LoadImageFromFile(hamburguer, "Images/Products/Meal/Hamburguer.png");
    sf::Sprite hamburguerSprite(hamburguer);
    hamburguerSprite.scale(sf::Vector2f(0.7, 0.7));
    CenterTheImageInTheSprite(hamburguerSprite, itemPlaceHolderSprite);
    hamburguerSprite.move(sf::Vector2f(20, 15));

    sf::Texture omurice;
    LoadImageFromFile(omurice, "Images/Products/Meal/Omurice.png");
    sf::Sprite omuriceSprite(omurice);
    omuriceSprite.scale(sf::Vector2f(0.5, 0.5));
    CenterTheImageInTheSprite(omuriceSprite, itemPlaceHolderSprite2);
    omuriceSprite.move(sf::Vector2f(-95, 0));

    sf::Texture steak;
    LoadImageFromFile(steak, "Images/Products/Meal/Steak.png");
    sf::Sprite steakSprite(steak);
    steakSprite.scale(sf::Vector2f(0.5, 0.5));
    CenterTheImageInTheSprite(steakSprite, itemPlaceHolderSprite3);
    steakSprite.move(sf::Vector2f(-195, 0));

    sf::Texture susSteak;
    LoadImageFromFile(susSteak, "Images/Products/Meal/Suspicious Steak.png");
    sf::Sprite susSteakSprite(susSteak);
    susSteakSprite.scale(sf::Vector2f(0.5, 0.5));
    CenterTheImageInTheSprite(susSteakSprite, itemPlaceHolderSprite4);
    susSteakSprite.move(sf::Vector2f(5, -90));

    sf::Texture cake;
    LoadImageFromFile(cake, "Images/Products/Sweets/Cake.png");
    sf::Sprite cakeSprite(cake);
    cakeSprite.scale(sf::Vector2f(0.3, 0.3));
    CenterTheImageInTheSprite(cakeSprite, itemPlaceHolderSprite);
    cakeSprite.move(sf::Vector2f(5, 20));

    sf::Texture candy;
    LoadImageFromFile(candy, "Images/Products/Sweets/Candy.png");
    sf::Sprite candySprite(candy);
    candySprite.scale(sf::Vector2f(0.7, 0.7));
    CenterTheImageInTheSprite(candySprite, itemPlaceHolderSprite2);
    candySprite.move(sf::Vector2f(-90, 10));

    sf::Texture chocolateBar;
    LoadImageFromFile(chocolateBar, "Images/Products/Sweets/ChocolateBar.png");
    sf::Sprite chocolateBarSprite(chocolateBar);
    chocolateBarSprite.scale(sf::Vector2f(0.35, 0.35));
    CenterTheImageInTheSprite(chocolateBarSprite, itemPlaceHolderSprite3);
    chocolateBarSprite.move(sf::Vector2f(-200, 0));

    sf::Texture iceCream;
    LoadImageFromFile(iceCream, "Images/Products/Sweets/IceCream.png");
    sf::Sprite iceCreamSprite(iceCream);
    iceCreamSprite.scale(sf::Vector2f(0.6, 0.6));
    CenterTheImageInTheSprite(iceCreamSprite, itemPlaceHolderSprite4);
    iceCreamSprite.move(sf::Vector2f(10, -80));

    sf::Texture popsicle;
    LoadImageFromFile(popsicle, "Images/Products/Sweets/Popsicle.png");
    sf::Sprite popsicleSprite(popsicle);
    popsicleSprite.scale(sf::Vector2f(0.35, 0.35));
    CenterTheImageInTheSprite(popsicleSprite, itemPlaceHolderSprite5);
    popsicleSprite.move(sf::Vector2f(-95, -100));

    sf::Texture pudding;
    LoadImageFromFile(pudding, "Images/Products/Sweets/Pudding.png");
    sf::Sprite puddingSprite(pudding);
    puddingSprite.scale(sf::Vector2f(0.6, 0.6));
    CenterTheImageInTheSprite(puddingSprite, itemPlaceHolderSprite6);
    puddingSprite.move(sf::Vector2f(-185, -90));


    sf::Texture oneUpMushroom;
    LoadImageFromFile(oneUpMushroom, "Images/Products/PowerUps/1-Up Mushroom.png");
    sf::Sprite oneUpMushroomSprite(oneUpMushroom);
    CenterTheImageInTheSprite(oneUpMushroomSprite, itemPlaceHolderSprite);
    oneUpMushroomSprite.move(sf::Vector2f(20, 20));

    sf::Texture acornShroom;
    LoadImageFromFile(acornShroom, "Images/Products/PowerUps/AcornShroom.png");
    sf::Sprite acornShroomSprite(acornShroom);
    CenterTheImageInTheSprite(acornShroomSprite, itemPlaceHolderSprite2);
    acornShroomSprite.move(sf::Vector2f(-90, 10));

    sf::Texture beeShroom;
    LoadImageFromFile(beeShroom, "Images/Products/PowerUps/BeeShroom.png");
    sf::Sprite beeShroomSprite(beeShroom);
    CenterTheImageInTheSprite(beeShroomSprite, itemPlaceHolderSprite3);
    beeShroomSprite.move(sf::Vector2f(-185, 20));

    sf::Texture bellShroom;
    LoadImageFromFile(bellShroom, "Images/Products/PowerUps/BellShroom.png");
    sf::Sprite bellShroomSprite(bellShroom);
    CenterTheImageInTheSprite(bellShroomSprite, itemPlaceHolderSprite4);
    bellShroomSprite.move(sf::Vector2f(15, -75));

    sf::Texture boomerangueFlower;
    LoadImageFromFile(boomerangueFlower, "Images/Products/PowerUps/BoomerangueFlower.png");
    sf::Sprite boomerangueFlowerSprite(boomerangueFlower);
    CenterTheImageInTheSprite(boomerangueFlowerSprite, itemPlaceHolderSprite5);
    boomerangueFlowerSprite.move(sf::Vector2f(-85, -75));

    sf::Texture cherryFlower;
    LoadImageFromFile(cherryFlower, "Images/Products/PowerUps/CherryFlower.png");
    sf::Sprite cherryFlowerSprite(cherryFlower);
    CenterTheImageInTheSprite(cherryFlowerSprite, itemPlaceHolderSprite6);
    cherryFlowerSprite.move(sf::Vector2f(-180, -75));

    sf::Texture cloudFlower;
    LoadImageFromFile(cloudFlower, "Images/Products/PowerUps/CloudFlower.png");
    sf::Sprite cloudFlowerSprite(cloudFlower);
    CenterTheImageInTheSprite(cloudFlowerSprite, itemPlaceHolderSprite7);
    cloudFlowerSprite.move(sf::Vector2f(10, -175));

    sf::Texture fireFlower;
    LoadImageFromFile(fireFlower, "Images/Products/PowerUps/FireFlower.png");
    sf::Sprite fireFlowerSprite(fireFlower);
    CenterTheImageInTheSprite(fireFlowerSprite, itemPlaceHolderSprite8);
    fireFlowerSprite.move(sf::Vector2f(-85, -175));

    sf::Texture ghostShroom;
    LoadImageFromFile(ghostShroom, "Images/Products/PowerUps/GhostShroom.png");
    sf::Sprite ghostShroomSprite(ghostShroom);
    CenterTheImageInTheSprite(ghostShroomSprite, itemPlaceHolderSprite9);
    ghostShroomSprite.move(sf::Vector2f(-185, -175));

    sf::Texture goldenFireFlower;
    LoadImageFromFile(goldenFireFlower, "Images/Products/PowerUps/GoldenFireFlower.png");
    sf::Sprite goldenFireFlowerSprite(goldenFireFlower);
    CenterTheImageInTheSprite(goldenFireFlowerSprite, itemPlaceHolderSprite);
    goldenFireFlowerSprite.move(sf::Vector2f(15, 20));

    sf::Texture iceFlower;
    LoadImageFromFile(iceFlower, "Images/Products/PowerUps/IceFlower.png");
    sf::Sprite iceFlowerSprite(iceFlower);
    CenterTheImageInTheSprite(iceFlowerSprite, itemPlaceHolderSprite2);
    iceFlowerSprite.move(sf::Vector2f(-90, 20));

    sf::Texture metalShroom;
    LoadImageFromFile(metalShroom, "Images/Products/PowerUps/MetalShroom.png");
    sf::Sprite metalShroomSprite(metalShroom);
    CenterTheImageInTheSprite(metalShroomSprite, itemPlaceHolderSprite3);
    metalShroomSprite.move(sf::Vector2f(-185, 20));

    sf::Texture mushroom;
    LoadImageFromFile(mushroom, "Images/Products/PowerUps/Mushroom.png");
    sf::Sprite mushroomSprite(mushroom);
    CenterTheImageInTheSprite(mushroomSprite, itemPlaceHolderSprite4);
    mushroomSprite.move(sf::Vector2f(20, -75));

    sf::Texture penguinSuit;
    LoadImageFromFile(penguinSuit, "Images/Products/PowerUps/PenguinSuit.png");
    sf::Sprite penguinSuitSprite(penguinSuit);
    CenterTheImageInTheSprite(penguinSuitSprite, itemPlaceHolderSprite5);
    penguinSuitSprite.move(sf::Vector2f(-85, -80));

    sf::Texture propellerMushroom;
    LoadImageFromFile(propellerMushroom, "Images/Products/PowerUps/PropellerShroom.png");
    sf::Sprite propellerSprite(propellerMushroom);
    CenterTheImageInTheSprite(propellerSprite, itemPlaceHolderSprite6);
    propellerSprite.move(sf::Vector2f(-185, -85));

    sf::Texture rockShroom;
    LoadImageFromFile(rockShroom, "Images/Products/PowerUps/RockShroom.png");
    sf::Sprite rockShroomSprite(rockShroom);
    CenterTheImageInTheSprite(rockShroomSprite, itemPlaceHolderSprite7);
    rockShroomSprite.move(sf::Vector2f(15, -180));

    sf::Texture smallMushroom;
    LoadImageFromFile(smallMushroom, "Images/Products/PowerUps/SmallShroom.png");
    sf::Sprite smallShroomSprite(smallMushroom);
    CenterTheImageInTheSprite(smallShroomSprite, itemPlaceHolderSprite8);
    smallShroomSprite.move(sf::Vector2f(-80, -175));

    sf::Texture yellowMushroom;
    LoadImageFromFile(yellowMushroom, "Images/Products/PowerUps/YellowMushroom.png");
    sf::Sprite yellowMushroomSprite(yellowMushroom);
    CenterTheImageInTheSprite(yellowMushroomSprite, itemPlaceHolderSprite9);
    yellowMushroomSprite.scale(sf::Vector2f(0.5, 0.5));
    yellowMushroomSprite.move(sf::Vector2f(-185, -175));

    sf::Texture productInformation;
    LoadImageFromFile(productInformation, "Images/Dialogue Box(Upside Down).png");
    sf::Sprite productInformationSprite(productInformation);
    productInformationSprite.scale(sf::Vector2f(0.8, 0.8));

    sf::Text nextButtonDialogueText(font);
    nextButtonDialogueText.setString("Turn Page?");
    nextButtonDialogueText.setFillColor(sf::Color::Black);
    CenterTextInBox(nextButtonDialogueText, productInformationSprite);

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
        
        

        bool hoverCategory1 = UpdateHoverWithText(productCategoryOption, categoryText1, mousePosF);
        bool hoverCategory2 = UpdateHoverWithText(productCategoryOption2, categoryText2, mousePosF);
        bool hoverCategory3 = UpdateHoverWithText(productCategoryOption3, categoryText3, mousePosF);
        bool hoverCategory4 = UpdateHoverWithText(productCategoryOption4, categoryText4, mousePosF);
        bool hoverCategory5 = UpdateHoverWithText(productCategoryOption5, categoryText5, mousePosF);
        bool hoverCategory6 = UpdateHoverWithText(productCategoryOption6, categoryText6, mousePosF);
        bool hoverCategory7 = UpdateHoverWithText(productCategoryOption7, categoryText7, mousePosF);
        if (returningState == false)
        {
            hoverCategory8 = UpdateHoverWithText(productCategoryOption8, categoryText8Default, mousePosF);
        }
        else if (returningState == true)
        {
            hoverCategory8 = UpdateHoverWithText(productCategoryOption8, categoryText8Returning, mousePosF);
        }
        bool hoverCategory9 = UpdateHoverWithText(productCategoryOption9, categoryText9, mousePosF);

        window.clear();

        window.draw(productBackgroundSprite);
        window.draw(productCategoryOption);
        window.draw(categoryText1);
        window.draw(productCategoryOption2);
        window.draw(categoryText2);
        window.draw(productCategoryOption3);
        window.draw(categoryText3);
        window.draw(productCategoryOption4);
        window.draw(categoryText4);
        window.draw(productCategoryOption5);
        window.draw(categoryText5);
        window.draw(productCategoryOption6);
        window.draw(categoryText6);
        window.draw(productCategoryOption7);
        window.draw(categoryText7);
        window.draw(productCategoryOption8);
        if (returningState == false)
        {
            window.draw(categoryText8Default);
        }
        else if (returningState == true)
        {
            window.draw(categoryText8Returning);
        }
        window.draw(productCategoryOption9);
        window.draw(categoryText9);


       
       
        productInformationSprite.setPosition(mousePosF);
        productInformationSprite.move(sf::Vector2f(-75, 0));

        if (hoverCategory1 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::BreakFast;

        }
    
        if (hoverCategory2 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::Drinks;

        }

        if (hoverCategory3 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::Fruits;

        }

        if (hoverCategory4 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::Ingredients;

        }

        if (hoverCategory5 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::Meal;

        }

        if (hoverCategory6 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::PowerUps;

        }

        if (hoverCategory7 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            productCategoryNow = ProductCategory::Sweets;

        }

        if (hoverCategory8 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            if (returningState == false)
            {
                returningState = true;
            }
            else if (returningState == true)
            {
                returningState = false;
            }
        }

        if (hoverCategory9 && isLeftButtonPressed && !wasLeftButtonPressed)
        {
            appStateNow = AppState::Menu;
            productCategoryNow = ProductCategory::None;
            break;
        }

        if (productCategoryNow != ProductCategory::None)
        {
            bool product = UpdateHover(itemPlaceHolderSprite, mousePosF);
            bool product2 = UpdateHover(itemPlaceHolderSprite2, mousePosF);
            bool product3 = UpdateHover(itemPlaceHolderSprite3, mousePosF);
            bool product4 = UpdateHover(itemPlaceHolderSprite4, mousePosF);


            window.draw(itemPlaceHolderSprite);
            window.draw(itemPlaceHolderSprite2);
            window.draw(itemPlaceHolderSprite3);
            window.draw(itemPlaceHolderSprite4);


            if (productCategoryNow == ProductCategory::BreakFast)
            {
                window.draw(baconSprite);
                window.draw(eggSprite);
                window.draw(pankakesSprite);
                window.draw(smileyBreadSprite);

                if (product)
                {
                    CenterTextInBox(breakfastText[0], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(breakfastText[0]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(breakfastItems[0], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(breakfastItems[0].GetName());
                        }
                        
                    }
                }

                if (product2)
                {
                    CenterTextInBox(breakfastText[1], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(breakfastText[1]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(breakfastItems[1], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(breakfastItems[1].GetName());
                        }
                    }
                }

                if (product3)
                {
                    CenterTextInBox(breakfastText[2], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(breakfastText[2]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(breakfastItems[2], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(breakfastItems[2].GetName());
                        }
                    }
                }

                if (product4)
                {
                    CenterTextInBox(breakfastText[3], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(breakfastText[3]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(breakfastItems[3], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(breakfastItems[3].GetName());
                        }
                    }
                }
            }

            if (productCategoryNow == ProductCategory::Fruits)
            {
                window.draw(appleSprite);
                window.draw(berrySprite);
                window.draw(grapeFruitSprite);
                window.draw(watermelonSprite);

                if (product)
                {
                    CenterTextInBox(fruitsText[0], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(fruitsText[0]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {   
                        if (returningState == false)
                        {
                            cart.AddItem(fruitsItems[0], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(fruitsItems[0].GetName());
                        }
                        
                    }
                }

                if (product2)
                {
                    CenterTextInBox(fruitsText[1], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(fruitsText[1]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(fruitsItems[1], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(fruitsItems[1].GetName());
                        }
                    }
                }

                if (product3)
                {
                    CenterTextInBox(fruitsText[2], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(fruitsText[2]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(fruitsItems[2], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(fruitsItems[2].GetName());
                        }
                    }
                }

                if (product4)
                {
                    CenterTextInBox(fruitsText[3], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(fruitsText[3]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(fruitsItems[3], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(fruitsItems[3].GetName());
                        }
                    }
                }
            }

            if (productCategoryNow == ProductCategory::Ingredients)
            {
                window.draw(butterSprite);
                window.draw(cheeseSprite);
                window.draw(rawSteakSprite);
                window.draw(wheatSprite);

                if (product)
                {
                    CenterTextInBox(ingredientsText[0], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(ingredientsText[0]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(ingredientsItems[0], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(ingredientsItems[0].GetName());
                        }
                        
                    }
                }

                if (product2)
                {
                    CenterTextInBox(ingredientsText[1], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(ingredientsText[1]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(ingredientsItems[1], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(ingredientsItems[1].GetName());
                        }
                    }
                }

                if (product3)
                {
                    CenterTextInBox(ingredientsText[2], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(ingredientsText[2]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(ingredientsItems[2], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(ingredientsItems[2].GetName());
                        }
                    }
                }

                if (product4)
                {
                    CenterTextInBox(ingredientsText[3], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(ingredientsText[3]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(ingredientsItems[3], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(ingredientsItems[3].GetName());
                        }
                    }
                }
            }

            if (productCategoryNow == ProductCategory::Meal)
            {
                window.draw(hamburguerSprite);
                window.draw(omuriceSprite);
                window.draw(steakSprite);
                window.draw(susSteakSprite);

                if (product)
                {
                    CenterTextInBox(mealText[0], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(mealText[0]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(mealItems[0], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(mealItems[0].GetName());
                        }
                        
                    }
                }

                if (product2)
                {
                    CenterTextInBox(mealText[1], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(mealText[1]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(mealItems[1], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(mealItems[1].GetName());
                        }
                    }
                }

                if (product3)
                {
                    CenterTextInBox(mealText[2], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(mealText[2]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(mealItems[2], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(mealItems[2].GetName());
                        }
                    }
                }

                if (product4)
                {
                    CenterTextInBox(mealText[3], productInformationSprite);
                    window.draw(productInformationSprite);
                    window.draw(mealText[3]);

                    if (isLeftButtonPressed && !wasLeftButtonPressed)
                    {
                        if (returningState == false)
                        {
                            cart.AddItem(mealItems[3], 1);
                        }
                        else if (returningState == true)
                        {
                            cart.RemoveItemByName(mealItems[3].GetName());
                        }
                    }
                }

            }

            if (productCategoryNow == ProductCategory::Drinks || productCategoryNow == ProductCategory::Sweets || productCategoryNow == ProductCategory::PowerUps)
            {
                window.draw(itemPlaceHolderSprite5);
                bool product5 = UpdateHover(itemPlaceHolderSprite5, mousePosF);

                if (productCategoryNow == ProductCategory::Drinks)
                {
                    window.draw(cokeMojitoSprite);
                    window.draw(tequilaSunriseSprite);
                    window.draw(cokeSprite);
                    window.draw(fantaSprite);
                    window.draw(spriteSprite);

                    if (product)
                    {
                        CenterTextInBox(drinksText[0], productInformationSprite);
                        window.draw(productInformationSprite);
                        window.draw(drinksText[0]);

                        if (isLeftButtonPressed && !wasLeftButtonPressed)
                        {
                            if (returningState == false)
                            {
                                cart.AddItem(drinksItems[0], 1);
                            }
                            else if (returningState == true)
                            {
                                cart.RemoveItemByName(drinksItems[0].GetName());
                            }
                            
                        }
                    }

                    if (product2)
                    {
                        CenterTextInBox(drinksText[1], productInformationSprite);
                        window.draw(productInformationSprite);
                        window.draw(drinksText[1]);

                        if (isLeftButtonPressed && !wasLeftButtonPressed)
                        {
                            if (returningState == false)
                            {
                                cart.AddItem(drinksItems[1], 1);
                            }
                            else if (returningState == true)
                            {
                                cart.RemoveItemByName(drinksItems[1].GetName());
                            }
                        }
                    }

                    if (product3)
                    {
                        CenterTextInBox(drinksText[2], productInformationSprite);
                        window.draw(productInformationSprite);
                        window.draw(drinksText[2]);

                        if (isLeftButtonPressed && !wasLeftButtonPressed)
                        {
                            if (returningState == false)
                            {
                                cart.AddItem(drinksItems[2], 1);
                            }
                            else if (returningState == true)
                            {
                                cart.RemoveItemByName(drinksItems[2].GetName());
                            }
                        }
                    }

                    if (product4)
                    {
                        CenterTextInBox(drinksText[3], productInformationSprite);
                        window.draw(productInformationSprite);
                        window.draw(drinksText[3]);

                        if (isLeftButtonPressed && !wasLeftButtonPressed)
                        {
                            if (returningState == false)
                            {
                                cart.AddItem(drinksItems[3], 1);
                            }
                            else if (returningState == true)
                            {
                                cart.RemoveItemByName(drinksItems[3].GetName());
                            }
                        }
                    }

                    if (product5)
                    {
                        CenterTextInBox(drinksText[4], productInformationSprite);
                        window.draw(productInformationSprite);
                        window.draw(drinksText[4]);

                        if (isLeftButtonPressed && !wasLeftButtonPressed)
                        {
                            if (returningState == false)
                            {
                                cart.AddItem(drinksItems[4], 1);
                            }
                            else if (returningState == true)
                            {
                                cart.RemoveItemByName(drinksItems[4].GetName());
                            }
                        }
                    }
             
                }

                if (productCategoryNow == ProductCategory::Sweets || productCategoryNow == ProductCategory::PowerUps)
                {
                    window.draw(itemPlaceHolderSprite6);
                    bool product6 = UpdateHover(itemPlaceHolderSprite6, mousePosF);

                    if (productCategoryNow == ProductCategory::Sweets)
                    {
                        window.draw(cakeSprite);
                        window.draw(candySprite);
                        window.draw(chocolateBarSprite);
                        window.draw(iceCreamSprite);
                        window.draw(popsicleSprite);
                        window.draw(puddingSprite);

                        if (product)
                        {
                            CenterTextInBox(sweetsText[0], productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(sweetsText[0]);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (returningState == false)
                                {
                                    cart.AddItem(sweetsItems[0], 1);
                                }
                                else if (returningState == true)
                                {
                                    cart.RemoveItemByName(sweetsItems[0].GetName());
                                }
                                
                            }
                        }

                        if (product2)
                        {
                            CenterTextInBox(sweetsText[1], productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(sweetsText[1]);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (returningState == false)
                                {
                                    cart.AddItem(sweetsItems[1], 1);
                                }
                                else if (returningState == true)
                                {
                                    cart.RemoveItemByName(sweetsItems[1].GetName());
                                }
                            }
                        }

                        if (product3)
                        {
                            CenterTextInBox(sweetsText[2], productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(sweetsText[2]);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (returningState == false)
                                {
                                    cart.AddItem(sweetsItems[2], 1);
                                }
                                else if (returningState == true)
                                {
                                    cart.RemoveItemByName(sweetsItems[2].GetName());
                                }
                            }
                        }

                        if (product4)
                        {
                            CenterTextInBox(sweetsText[3], productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(sweetsText[3]);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (returningState == false)
                                {
                                    cart.AddItem(sweetsItems[3], 1);
                                }
                                else if (returningState == true)
                                {
                                    cart.RemoveItemByName(sweetsItems[3].GetName());
                                }
                            }
                        }

                        if (product5)
                        {
                            CenterTextInBox(sweetsText[4], productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(sweetsText[4]);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (returningState == false)
                                {
                                    cart.AddItem(sweetsItems[4], 1);
                                }
                                else if (returningState == true)
                                {
                                    cart.RemoveItemByName(sweetsItems[4].GetName());
                                }
                            }
                        }

                        if (product6)
                        {
                            CenterTextInBox(sweetsText[5], productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(sweetsText[5]);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (returningState == false)
                                {
                                    cart.AddItem(sweetsItems[5], 1);
                                }
                                else if (returningState == true)
                                {
                                    cart.RemoveItemByName(sweetsItems[5].GetName());
                                }
                            }
                        }

                    }
                    
                    if (productCategoryNow == ProductCategory::PowerUps)
                    {
                        window.draw(itemPlaceHolderSprite7);
                        window.draw(itemPlaceHolderSprite8);
                        window.draw(itemPlaceHolderSprite9);

                        if (pageTurned == false)
                        {
                            window.draw(oneUpMushroomSprite);
                            window.draw(acornShroomSprite);
                            window.draw(beeShroomSprite);
                            window.draw(bellShroomSprite);
                            window.draw(boomerangueFlowerSprite);
                            window.draw(cherryFlowerSprite);
                            window.draw(cloudFlowerSprite);
                            window.draw(fireFlowerSprite);
                            window.draw(ghostShroomSprite);
                        }
                        else if (pageTurned == true)
                        {
                            window.draw(goldenFireFlowerSprite);
                            window.draw(iceFlowerSprite);
                            window.draw(metalShroomSprite);
                            window.draw(mushroomSprite);
                            window.draw(penguinSuitSprite);
                            window.draw(propellerSprite);
                            window.draw(rockShroomSprite);
                            window.draw(smallShroomSprite);
                            window.draw(yellowMushroomSprite);

                        }


                        

                        

                        bool product7 = UpdateHover(itemPlaceHolderSprite7, mousePosF);
                        bool product8 = UpdateHover(itemPlaceHolderSprite8, mousePosF);
                        bool product9 = UpdateHover(itemPlaceHolderSprite9, mousePosF);
                        bool pageButton = UpdateHover(nextPageButtonSprite, mousePosF);

                        if (pageButton)
                        {
                            CenterTextInBox(nextButtonDialogueText, productInformationSprite);
                            window.draw(productInformationSprite);
                            window.draw(nextButtonDialogueText);

                            if (isLeftButtonPressed && !wasLeftButtonPressed)
                            {
                                if (pageTurned == false)
                                {
                                    pageTurned = true;

                                }
                                else if (pageTurned == true)
                                {
                                    pageTurned = false;
                                }
                            }

                        }

                        if (pageTurned == false)
                        {
                            window.draw(nextPageButtonSprite);
                        }
                        else if (pageTurned == true)
                        {
                            window.draw(nextPageButtonReversedSprite);
                        }

                        

                        if (pageTurned == false)
                        {
                            if (product)
                            {
                                CenterTextInBox(powerUpsText[0], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[0]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[0], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[0].GetName());
                                    }
                                }
                            }

                            if (product2)
                            {
                                CenterTextInBox(powerUpsText[1], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[1]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[1], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[1].GetName());
                                    }
                                }
                            }

                            if (product3)
                            {
                                CenterTextInBox(powerUpsText[2], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[2]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[2], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[2].GetName());
                                    }
                                }
                            }

                            if (product4)
                            {
                                CenterTextInBox(powerUpsText[3], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[3]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[3], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[3].GetName());
                                    }
                                }
                            }

                            if (product5)
                            {
                                CenterTextInBox(powerUpsText[4], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[4]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[4], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[4].GetName());
                                    }
                                }
                            }

                            if (product6)
                            {
                                CenterTextInBox(powerUpsText[5], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[5]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[5], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[5].GetName());
                                    }
                                }
                            }

                            if (product7)
                            {
                                CenterTextInBox(powerUpsText[6], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[6]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[6], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[6].GetName());
                                    }
                                }
                            }

                            if (product8)
                            {
                                CenterTextInBox(powerUpsText[7], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[7]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[7], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[7].GetName());
                                    }
                                }
                            }

                            if (product9)
                            {
                                CenterTextInBox(powerUpsText[8], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[8]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[8], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[8].GetName());
                                    };
                                }
                            }
                        }
                        else if (pageTurned == true)
                        {
                            if (product)
                            {
                                CenterTextInBox(powerUpsText[9], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[9]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[9], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[9].GetName());
                                    }
                                }
                            }

                            if (product2)
                            {
                                CenterTextInBox(powerUpsText[10], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[10]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[10], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[10].GetName());
                                    }
                                }
                            }

                            if (product3)
                            {
                                CenterTextInBox(powerUpsText[11], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[11]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[11], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[11].GetName());
                                    }
                                }
                            }

                            if (product4)
                            {
                                CenterTextInBox(powerUpsText[12], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[12]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[12], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[3].GetName());
                                    }
                                }
                            }

                            if (product5)
                            {
                                CenterTextInBox(powerUpsText[13], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[13]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[13], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[13].GetName());
                                    }
                                }
                            }

                            if (product6)
                            {
                                CenterTextInBox(powerUpsText[14], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[14]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[14], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[14].GetName());
                                    }
                                }
                            }

                            if (product7)
                            {
                                CenterTextInBox(powerUpsText[15], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[15]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[15], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[15].GetName());
                                    }
                                }
                            }

                            if (product8)
                            {
                                CenterTextInBox(powerUpsText[16], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[16]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[16], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[16].GetName());
                                    }
                                }
                            }

                            if (product9)
                            {
                                CenterTextInBox(powerUpsText[17], productInformationSprite);
                                window.draw(productInformationSprite);
                                window.draw(powerUpsText[17]);

                                if (isLeftButtonPressed && !wasLeftButtonPressed)
                                {
                                    if (returningState == false)
                                    {
                                        cart.AddItem(powerUpsItems[17], 1);
                                    }
                                    else if (returningState == true)
                                    {
                                        cart.RemoveItemByName(powerUpsItems[17].GetName());
                                    };
                                }
                            }

                        }
                        
                    }
                }

            }


        }


      












        wasLeftButtonPressed = isLeftButtonPressed;
        window.display();
    }

}

float GetTotalPrice(const Cart& cart)
{
    float total = 0;
    for (size_t i = 0; i < cart.GetItemCount(); ++i)
    {
        float price = cart.GetProductAt(i).GetPrice();
        int quantity = cart.GetQuantityAt(i);
        total += price * quantity;
    }
    return total;
}

bool FileHasContent(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;
    file.seekg(0, std::ios::end);
    return file.tellg() > 0;
}

std::string ReadFileContent(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return "Receipt file not found.";

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

void ViewReceipt(sf::RenderWindow& window, AppState& appStateNow, sf::Font& font)
{
    bool wasLeftButtonPressed = false;
    FadeInHelper(window, 1, AppState::Receipts);
    sf::Texture receiptBackground;
    LoadImageFromFile(receiptBackground, "Images/ReceiptBackground.png");
    sf::Sprite receiptBackgroundSprite(receiptBackground);

    sf::Texture receiptImage;
    LoadImageFromFile(receiptImage, "Images/ReceiptContent.png");
    sf::Sprite receiptImageSprite(receiptImage);
    receiptImageSprite.scale(sf::Vector2f(1.5, 1.5));
    receiptImageSprite.setPosition(sf::Vector2f(650, 150));

    sf::Texture button;
    LoadImageFromFile(button, "Images/MenuOptions.png");
    sf::Sprite buttonSprite(button);
    buttonSprite.scale(sf::Vector2f(0.5, 0.5));
    buttonSprite.setPosition(sf::Vector2f(1500, 950));

    sf::Sprite receiptButton(button);
    receiptButton.scale(sf::Vector2f(0.5, 0.5));
    receiptButton.setPosition(sf::Vector2f(100, 50));
    

    sf::Sprite receiptButton2(button);
    receiptButton2.scale(sf::Vector2f(0.5, 0.5));
    receiptButton2.setPosition(sf::Vector2f(444, 50));

    sf::Sprite receiptButton3(button);
    receiptButton3.scale(sf::Vector2f(0.5, 0.5));
    receiptButton3.setPosition(sf::Vector2f(788, 50));

    sf::Sprite receiptButton4(button);
    receiptButton4.scale(sf::Vector2f(0.5, 0.5));
    receiptButton4.setPosition(sf::Vector2f(1132, 50));

    sf::Sprite receiptButton5(button);
    receiptButton5.scale(sf::Vector2f(0.5, 0.5));
    receiptButton5.setPosition(sf::Vector2f(1476, 50));

    sf::Text returnButton(font);
    returnButton.setString("Return");
    returnButton.setFillColor(sf::Color::Black);
    CenterTextInBox(returnButton, buttonSprite);

    sf::Text receiptButtonText(font);
    receiptButtonText.setString("Receipt 1");
    receiptButtonText.setFillColor(sf::Color::Black);
    CenterTextInBox(receiptButtonText, receiptButton);

    sf::Text receiptButton2Text(font);
    receiptButton2Text.setString("Receipt 2");
    receiptButton2Text.setFillColor(sf::Color::Black);
    CenterTextInBox(receiptButton2Text, receiptButton2);

    sf::Text receiptButton3Text(font);
    receiptButton3Text.setString("Receipt 3");
    receiptButton3Text.setFillColor(sf::Color::Black);
    CenterTextInBox(receiptButton3Text, receiptButton3);

    sf::Text receiptButton4Text(font);
    receiptButton4Text.setString("Receipt 4");
    receiptButton4Text.setFillColor(sf::Color::Black);
    CenterTextInBox(receiptButton4Text, receiptButton4);

    sf::Text receiptButton5Text(font);
    receiptButton5Text.setString("Receipt 5");
    receiptButton5Text.setFillColor(sf::Color::Black);
    CenterTextInBox(receiptButton5Text, receiptButton5);

    const int receiptCount = 5;
    std::string receiptFiles[receiptCount] = {
        "receipt1.txt", "receipt2.txt", "receipt3.txt", "receipt4.txt", "receipt5.txt"
    };


    bool receiptExists[receiptCount];
    for (int i = 0; i < receiptCount; ++i)
        receiptExists[i] = FileHasContent(receiptFiles[i]);

    int selectedReceipt = -1;
    std::string currentReceiptContent = "";

    sf::Text receiptContentText(font);
    receiptContentText.setFillColor(sf::Color::Black);
    receiptContentText.setCharacterSize(24);
    receiptContentText.setPosition(receiptImageSprite.getPosition() + sf::Vector2f(100, 100));
    receiptContentText.setString("");

    float scrollOffset = 0.f;
    const float scrollSpeed = 20.f;
    float maxScroll = 0.f;

    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::MouseWheelScrolled>())
            {
                if (const sf::Event::MouseWheelScrolled* scroll = event->getIf<sf::Event::MouseWheelScrolled>())
                {
                    if (scroll->wheel == sf::Mouse::Wheel::Vertical)
                    {
                        scrollOffset -= scroll->delta * scrollSpeed;
                        if (scrollOffset < 0.f) scrollOffset = 0.f;
                        if (scrollOffset > maxScroll) scrollOffset = maxScroll;
                    }
                }
            }
        }

        window.clear();

        bool isLeftButtonPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

        bool hoverExit = UpdateHoverWithText(buttonSprite, returnButton, mousePosF);

        bool hoverReceipt1 = UpdateHoverWithText(receiptButton, receiptButtonText, mousePosF);
        bool hoverReceipt2 = UpdateHoverWithText(receiptButton2, receiptButton2Text, mousePosF);
        bool hoverReceipt3 = UpdateHoverWithText(receiptButton3, receiptButton3Text, mousePosF);
        bool hoverReceipt4 = UpdateHoverWithText(receiptButton4, receiptButton4Text, mousePosF);
        bool hoverReceipt5 = UpdateHoverWithText(receiptButton5, receiptButton5Text, mousePosF);

        if (!receiptExists[0]) { receiptButton.setColor(sf::Color(150, 150, 150, 200)); receiptButtonText.setFillColor(sf::Color(150, 150, 150)); }
        else { receiptButton.setColor(sf::Color::White); receiptButtonText.setFillColor(sf::Color::Black); }
        if (!receiptExists[1]) { receiptButton2.setColor(sf::Color(150, 150, 150, 200)); receiptButton2Text.setFillColor(sf::Color(150, 150, 150)); }
        else { receiptButton2.setColor(sf::Color::White); receiptButton2Text.setFillColor(sf::Color::Black); }
        if (!receiptExists[2]) { receiptButton3.setColor(sf::Color(150, 150, 150, 200)); receiptButton3Text.setFillColor(sf::Color(150, 150, 150)); }
        else { receiptButton3.setColor(sf::Color::White); receiptButton3Text.setFillColor(sf::Color::Black); }
        if (!receiptExists[3]) { receiptButton4.setColor(sf::Color(150, 150, 150, 200)); receiptButton4Text.setFillColor(sf::Color(150, 150, 150)); }
        else { receiptButton4.setColor(sf::Color::White); receiptButton4Text.setFillColor(sf::Color::Black); }
        if (!receiptExists[4]) { receiptButton5.setColor(sf::Color(150, 150, 150, 200)); receiptButton5Text.setFillColor(sf::Color(150, 150, 150)); }
        else { receiptButton5.setColor(sf::Color::White); receiptButton5Text.setFillColor(sf::Color::Black); }

        window.draw(receiptBackgroundSprite);
        window.draw(receiptButton); window.draw(receiptButtonText);
        window.draw(receiptButton2); window.draw(receiptButton2Text);
        window.draw(receiptButton3); window.draw(receiptButton3Text);
        window.draw(receiptButton4); window.draw(receiptButton4Text);
        window.draw(receiptButton5); window.draw(receiptButton5Text);
        window.draw(receiptImageSprite);
        window.draw(buttonSprite); window.draw(returnButton);

        if (hoverReceipt1 && receiptExists[0] && isLeftButtonPressed && !wasLeftButtonPressed) { currentReceiptContent = ReadFileContent(receiptFiles[0]); }
        else if (hoverReceipt2 && receiptExists[1] && isLeftButtonPressed && !wasLeftButtonPressed) { currentReceiptContent = ReadFileContent(receiptFiles[1]); }
        else if (hoverReceipt3 && receiptExists[2] && isLeftButtonPressed && !wasLeftButtonPressed) { currentReceiptContent = ReadFileContent(receiptFiles[2]); }
        else if (hoverReceipt4 && receiptExists[3] && isLeftButtonPressed && !wasLeftButtonPressed) { currentReceiptContent = ReadFileContent(receiptFiles[3]); }
        else if (hoverReceipt5 && receiptExists[4] && isLeftButtonPressed && !wasLeftButtonPressed) { currentReceiptContent = ReadFileContent(receiptFiles[4]); }



        if (hoverExit && isLeftButtonPressed && !wasLeftButtonPressed) 
        {
            appStateNow = AppState::Start;
            FadeHelper(window, false);
            return;
        }

        if (!currentReceiptContent.empty())
        {
            sf::Text scrollText(font);
            scrollText.setString(currentReceiptContent);
            scrollText.setCharacterSize(24);
            scrollText.setFillColor(sf::Color::Black);

            sf::FloatRect bounds = receiptImageSprite.getGlobalBounds();
            scrollText.setPosition(sf::Vector2f(bounds.position.x + 50.f, bounds.position.y + 30.f - scrollOffset));

            maxScroll = scrollText.getGlobalBounds().position.x - receiptImageSprite.getGlobalBounds().position.y + 50.f;
            if (maxScroll < 0.f) maxScroll = 0.f;

            window.draw(scrollText);
        }

        wasLeftButtonPressed = isLeftButtonPressed;
        window.display();
    }




}

void PayProducts(sf::RenderWindow& window, AppState& appStateNow, sf::Font font, Cart& cart)
{
    FadeInHelper(window, 1, AppState::Cashier);
    std::string costumer;
    std::string email = "No email";
    int phoneNumber = 0;


    float totalPrice = GetTotalPrice(cart);
    bool wasLeftButtonPressed = false;
    bool receiptSaved = false;

    sf::Texture cashierBackground;
    LoadImageFromFile(cashierBackground, "Images/Cashier.png");
    sf::Sprite cashierBackgroundSprite(cashierBackground);
    
    sf::Texture cashierDialogue;
    LoadImageFromFile(cashierDialogue, "Images/Dialogue Box.png");
    sf::Sprite cashierDialogueSprite(cashierDialogue);
    cashierDialogueSprite.move(sf::Vector2f(600, -75));
    cashierDialogueSprite.scale(sf::Vector2f(1.5, 1.5));

    sf::Text cashierText(font);
    cashierText.setString("Welcome!\nYour Total is: $" + std::to_string(totalPrice) + "\nDo you have membership Card?");
    cashierText.setFillColor(sf::Color::Black);
    CenterTextInBox(cashierText, cashierDialogueSprite);

    sf::Text cashierText2(font);
    cashierText2.setString("Great!\nYour new total is: $" + std::to_string(totalPrice));
    cashierText2.setFillColor(sf::Color::Black);
    CenterTextInBox(cashierText2, cashierDialogueSprite);

    sf::Text cashierText3(font);
    cashierText3.setString("Could you tell me your name?");
    cashierText3.setFillColor(sf::Color::Black);
    CenterTextInBox(cashierText3, cashierDialogueSprite);

    sf::Text cashierText4(font);
    cashierText4.setString("Could you tell me \nyour Phone Number?");
    cashierText4.setFillColor(sf::Color::Black);
    CenterTextInBox(cashierText4, cashierDialogueSprite);

    sf::Text cashierText5(font);
    cashierText5.setString("Could you tell me your Email?");
    cashierText5.setFillColor(sf::Color::Black);
    CenterTextInBox(cashierText5, cashierDialogueSprite);

    sf::Text cashierText6(font);
    cashierText6.setString("Here's your receipt!\nYou can see it outside the store!\nHave a nice day!");
    cashierText6.setFillColor(sf::Color::Black);
    CenterTextInBox(cashierText6, cashierDialogueSprite);

    sf::Texture no;
    LoadImageFromFile(no, "Images/No.png");
    sf::Sprite noSprite(no);
    noSprite.setPosition(sf::Vector2f(550, 620));
    noSprite.scale(sf::Vector2f(0.3, 0.3));

    sf::Texture yes;
    LoadImageFromFile(yes, "Images/Yes.png");
    sf::Sprite yesSprite(yes);
    yesSprite.setPosition(sf::Vector2f(700, 620));
    yesSprite.scale(sf::Vector2f(0.3, 0.3));

    

    TalkingMoment talkmomentNow = TalkingMoment::Introduction;
    bool isMember = false;

    std::string inputString;
    sf::Text cashierInputText(font);
    cashierInputText.setFillColor(sf::Color::Black);
    cashierInputText.setCharacterSize(30);
    cashierInputText.setPosition(sf::Vector2f(700, 600));

    sf::Text resultText(font);
    resultText.setFillColor(sf::Color::Black);
    resultText.setCharacterSize(24);
    resultText.setPosition(sf::Vector2f(650, 650));

    std::string resultMessage;
    bool paymentComplete = false;


    sf::RectangleShape inputBoxBackground(sf::Vector2f(400, 50)); 
    inputBoxBackground.setFillColor(sf::Color(255, 255, 255, 220));
    inputBoxBackground.setPosition(sf::Vector2f(700, 600)); 

    sf::Text nameInputText(font);
    nameInputText.setCharacterSize(28);
    nameInputText.setFillColor(sf::Color::Black);
    nameInputText.setPosition(sf::Vector2f(inputBoxBackground.getPosition().x + 10, inputBoxBackground.getPosition().y + 10));

    std::string phoneInput;
    sf::Text phoneInputText(font);
    phoneInputText.setFillColor(sf::Color::Black);
    phoneInputText.setCharacterSize(28);
    phoneInputText.setPosition(sf::Vector2f(inputBoxBackground.getPosition().x + 10, inputBoxBackground.getPosition().y + 10));

    std::string emailInput;
    sf::Text emailInputText(font);
    emailInputText.setFillColor(sf::Color::Black);
    emailInputText.setCharacterSize(28);
    emailInputText.setPosition(sf::Vector2f(inputBoxBackground.getPosition().x + 10, inputBoxBackground.getPosition().y + 10));

    sf::Texture menuOptionEnter;
    LoadImageFromFile(menuOptionEnter, "Images/MenuOptions.png");

    sf::Sprite menuOptionQuitSprite(menuOptionEnter);
    menuOptionQuitSprite.setPosition(sf::Vector2f(842, 800));
    menuOptionQuitSprite.scale(sf::Vector2f(0.5, 0.5));

    sf::Text messageExit(font);
    messageExit.setString("Exit");
    messageExit.setFillColor(sf::Color::White);
    CenterTextInBox(messageExit, menuOptionQuitSprite);

    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (talkmomentNow == TalkingMoment::PayMoment)
            {
                if (auto textEvent = event->getIf<sf::Event::TextEntered>())
                {
                    char entered = static_cast<char>(textEvent->unicode);

                    if (std::isdigit(entered))
                    {
                        inputString += entered;
                        cashierText2.setString("");
                    }
                    else if ((entered == 8 || entered == 127) && !inputString.empty()) // Backspace
                    {
                        inputString.pop_back();
                    }
                }

                if (event->is<sf::Event::KeyPressed>())
                {
                    auto keyEvent = event->getIf<sf::Event::KeyPressed>();
                    if (keyEvent->code == sf::Keyboard::Key::Enter && !inputString.empty())
                    {
                        float paidAmount = std::stof(inputString);
                        if (paidAmount >= totalPrice)
                        {
                            float change = paidAmount - totalPrice;
                            if (change > 0)
                                resultMessage = "Thank you!\nYour change is: $" + std::to_string(change);
                            else
                                resultMessage = "Thank you for exact payment!";

                            paymentComplete = true;

                            if (isMember)
                            {
                                talkmomentNow = TalkingMoment::GetName;
                            }
                            else
                            {
                                talkmomentNow = TalkingMoment::GetReceipt;
                            }
                        }
                        else
                        {
                            float missing = totalPrice - paidAmount;
                            resultMessage = "Insufficient!\nStill missing: $" + std::to_string(missing);
                            paymentComplete = false;
                        }
                        resultText.setString(resultMessage);
                        inputString.clear();
                    }
                }
            }

            if (talkmomentNow == TalkingMoment::GetName)
            {
                if (event->is<sf::Event::TextEntered>())
                {
                    const auto* textEvent = event->getIf<sf::Event::TextEntered>();
                    if (textEvent)
                    {
                        char entered = static_cast<char>(textEvent->unicode);

                        if (std::isalpha(entered) && costumer.size() < 20)
                        {
                            costumer += entered;
                        }
                        else if ((entered == 8 || entered == 127) && !costumer.empty()) // Backspace
                        {
                            costumer.pop_back();
                        }
                    }
                }

                if (event->is<sf::Event::KeyPressed>())
                {
                    const auto* keyEvent = event->getIf<sf::Event::KeyPressed>();
                    if (keyEvent && keyEvent->code == sf::Keyboard::Key::Enter && !costumer.empty())
                    {
                        talkmomentNow = TalkingMoment::GetPhoneNumber;
                    }
                }
            }

            if (talkmomentNow == TalkingMoment::GetPhoneNumber)
            {
                if (event->is<sf::Event::TextEntered>())
                {
                    const auto* textEvent = event->getIf<sf::Event::TextEntered>();
                    if (textEvent)
                    {
                        char entered = static_cast<char>(textEvent->unicode);

                        if (std::isdigit(entered) && phoneInput.size() < 11)
                        {
                            phoneInput += entered;
                        }
                        else if ((entered == 8 || entered == 127) && !phoneInput.empty())
                        {
                            phoneInput.pop_back();
                        }
                    }
                }

                if (event->is<sf::Event::KeyPressed>())
                {
                    const auto* keyEvent = event->getIf<sf::Event::KeyPressed>();
                    if (keyEvent && keyEvent->code == sf::Keyboard::Key::Enter && !phoneInput.empty())
                    {
                        talkmomentNow = TalkingMoment::GetEmail;
                    }
                }
            }

            if (talkmomentNow == TalkingMoment::GetEmail)
            {
                if (event->is<sf::Event::TextEntered>())
                {
                    const auto* textEvent = event->getIf<sf::Event::TextEntered>();
                    if (textEvent)
                    {
                        char entered = static_cast<char>(textEvent->unicode);
                        // Permite qualquer caractere imprimível (ASCII > 31)
                        if (entered >= 32 && entered <= 126 && emailInput.size() < 50)
                        {
                            emailInput += entered;
                        }
                        else if ((entered == 8 || entered == 127) && !emailInput.empty()) // Backspace
                        {
                            emailInput.pop_back();
                        }
                    }
                }

                if (event->is<sf::Event::KeyPressed>())
                {
                    const auto* keyEvent = event->getIf<sf::Event::KeyPressed>();
                    if (keyEvent && keyEvent->code == sf::Keyboard::Key::Enter && !emailInput.empty())
                    {
                        email = emailInput;
                        talkmomentNow = TalkingMoment::GetReceipt;
                    }
                }
            }


        }


        window.clear();

        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

        bool hoverYes = UpdateHover(yesSprite, mousePosF);
        bool hoverNo = UpdateHover(noSprite, mousePosF);
        bool isLeftButtonPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
        //std::cout << "X: " << mousePos.x;
        //std::cout << " Y: " << mousePos.y << "\n\n";

        if (appStateNow == AppState::Cashier)
        {
            window.draw(cashierBackgroundSprite);
            window.draw(cashierDialogueSprite);

            if (talkmomentNow == TalkingMoment::Introduction)
            {
                window.draw(cashierText);
                window.draw(yesSprite);
                window.draw(noSprite);

                if (hoverYes && wasLeftButtonPressed && !isLeftButtonPressed)
                {
                    isMember = true;
                    totalPrice *= 0.9;
                    cashierText2.setString("Great!\nYour new total is: $" + std::to_string(totalPrice));
                    talkmomentNow = TalkingMoment::PayMoment;
                }



                if (hoverNo && wasLeftButtonPressed && !isLeftButtonPressed)
                {
                    isMember = false;
                    talkmomentNow = TalkingMoment::PayMoment;
                }


            }

            if (talkmomentNow == TalkingMoment::PayMoment)
            {
                window.draw(inputBoxBackground);
                if (isMember)
                {
                    window.draw(cashierText2);

                    cashierInputText.setString("$" + inputString);
                    window.draw(cashierInputText);

                    // Verifica pagamento
                    if (!inputString.empty())
                    {
                        float paidAmount = std::stof(inputString);
                        if (paidAmount >= totalPrice)
                        {
                            float change = paidAmount - totalPrice;
                            if (change > 0)
                                resultMessage = "Thank you!\nYour change is: $" + std::to_string(change);
                            else
                                resultMessage = "Thank you for exact payment!";
                            paymentComplete = true;

                        }
                        else
                        {
                            float missing = totalPrice - paidAmount;
                            resultMessage = "Insufficient!\nStill missing: $" + std::to_string(missing);
                            paymentComplete = false;
                        }

                        resultText.setString(resultMessage);
                        CenterTextInBox(resultText, cashierDialogueSprite);
                        window.draw(resultText);
                    }


                }


                if (!isMember)
                {
                    cashierInputText.setString("$" + inputString);
                    window.draw(cashierInputText);

                    // Verifica pagamento
                    if (!inputString.empty())
                    {
                        float paidAmount = std::stof(inputString);
                        if (paidAmount >= totalPrice)
                        {
                            float change = paidAmount - totalPrice;
                            if (change > 0)
                                resultMessage = "Thank you!\nYour change is: $" + std::to_string(change);
                            else
                                resultMessage = "Thank you for exact payment!";
                            paymentComplete = true;

                        }
                        else
                        {
                            float missing = totalPrice - paidAmount;
                            resultMessage = "Insufficient!\nStill missing: $" + std::to_string(missing);
                            paymentComplete = false;
                        }

                        resultText.setString(resultMessage);
                        CenterTextInBox(resultText, cashierDialogueSprite);
                        window.draw(resultText);
                    }
                }



            }

            if (talkmomentNow == TalkingMoment::GetName)
            {
                window.draw(cashierText3); // "Could you tell me your name?"
                // Atualiza o texto
                nameInputText.setString("Name: " + costumer);

                // Desenha fundo branco e texto por cima
                window.draw(inputBoxBackground);
                window.draw(nameInputText);
            }

            if (talkmomentNow == TalkingMoment::GetPhoneNumber)
            {
                window.draw(cashierText4);
                window.draw(inputBoxBackground);
                phoneInputText.setString("Phone: " + phoneInput);
                window.draw(phoneInputText);
            }

            if (talkmomentNow == TalkingMoment::GetEmail)
            {
                window.draw(cashierText5);

                emailInputText.setString("Email: " + emailInput);

                window.draw(inputBoxBackground);
                window.draw(emailInputText);
            }


            if (talkmomentNow == TalkingMoment::GetReceipt)
            {
                window.draw(cashierText6);

                std::vector<std::pair<std::string, int>> products;
                for (int i = 0; i < cart.GetItemCount(); ++i)
                {
                    std::string name = cart.GetProductAt(i).GetName();   
                    int quantity = cart.GetQuantityAt(i);                
                    products.push_back(std::make_pair(name, quantity));
                }

                if (!isMember)
                {
                    costumer = "Guest";
                    phoneInput = "None";
                    emailInput = "None";
                }

                if (receiptSaved == false)
                {
                    SaveReceiptToFile(costumer, phoneInput, emailInput, totalPrice, products);
                    receiptSaved = true;
                }
                else
                {

                }
                bool hoverExit = UpdateHoverWithText(menuOptionQuitSprite, messageExit, mousePosF);

                window.draw(menuOptionQuitSprite);
                window.draw(messageExit);


                if (hoverExit && isLeftButtonPressed && !wasLeftButtonPressed)
                {
                    cart.Clear();
                    FadeHelper(window, 1);
                    appStateNow = AppState::Start;
                    return;
                }

            }



        }

        wasLeftButtonPressed = isLeftButtonPressed;
        window.display();
    }
}

void RunSuperMarket(sf::RenderWindow& window, AppState &appStateNow, sf::Font &font, Cart& cart)
{
    FadeInHelper(window, 1, AppState::Menu);
    bool wasLeftButtonPressed = false;

    sf::Texture menuBackground;
    LoadImageFromFile(menuBackground, "Images/Menu.png");
    sf::Sprite menuBackgroundSprite(menuBackground);

    sf::Texture kartCircle;
    LoadImageFromFile(kartCircle, "Images/ReceiptCircle.png");
    sf::Sprite kartCircleSprite(kartCircle);
    kartCircleSprite.scale(sf::Vector2f(0.8, 0.8));
    kartCircleSprite.setPosition(sf::Vector2f(-25, 0));

    sf::Texture kart;
    LoadImageFromFile(kart, "Images/Kart.png");
    sf::Sprite kartSprite(kart);
    kartSprite.setPosition(sf::Vector2f(40, 100));
    kartSprite.scale(sf::Vector2f(0.5, 0.5));

    sf::Texture invertedDialogueBox;
    LoadImageFromFile(invertedDialogueBox, "Images/Dialogue Box(Upside Down).png");
    sf::Sprite invertedDialogueBoxSprite(invertedDialogueBox);
    invertedDialogueBoxSprite.setPosition(sf::Vector2f(50, 250));
    invertedDialogueBoxSprite.scale(sf::Vector2f(0.8, 0.8));

    sf::Texture menuOption;
    LoadImageFromFile(menuOption, "Images/InsideStoreOption.png");

    sf::Sprite menuOptionSprite(menuOption);
    menuOptionSprite.setPosition(sf::Vector2f(1500, 100));
    menuOptionSprite.scale(sf::Vector2f(2, 2));

    sf::Sprite menuOptionSprite2(menuOption);
    menuOptionSprite2.setPosition(sf::Vector2f(1500, 250));
    menuOptionSprite2.scale(sf::Vector2f(2, 2));

    sf::Sprite menuOptionSprite3(menuOption);
    menuOptionSprite3.setPosition(sf::Vector2f(1500, 400));
    menuOptionSprite3.scale(sf::Vector2f(2, 2));

    sf::Text menuOptionText(font);
    menuOptionText.setString("Search Products?");
    menuOptionText.setFillColor(sf::Color::White);
    CenterTextInBox(menuOptionText, menuOptionSprite);

    sf::Text menuOption2Text(font);
    menuOption2Text.setString("Pay Products?");
    menuOption2Text.setFillColor(sf::Color::White);
    CenterTextInBox(menuOption2Text, menuOptionSprite2);

    sf::Text menuOption3Text(font);
    menuOption3Text.setString("Leave SuperMarket?");
    menuOption3Text.setFillColor(sf::Color::White);
    CenterTextInBox(menuOption3Text, menuOptionSprite3);

    sf::Text kartDialogueText(font);
    kartDialogueText.setString("See Cart?");
    kartDialogueText.setFillColor(sf::Color::Black);
    CenterTextInBox(kartDialogueText, invertedDialogueBoxSprite);

    sf::Texture cartContent;
    LoadImageFromFile(cartContent, "Images/ItemList.png");
    sf::Sprite cartContentSprite(cartContent);
    cartContentSprite.setPosition(sf::Vector2f(500,20));
    cartContentSprite.scale(sf::Vector2f(2, 2.35));

    sf::Text cartContentText(font);
    cartContentText.setFillColor(sf::Color::Black);
    cartContentText.setCharacterSize(28);
    sf::Clock cartDisplayClock;
    bool showCartDisplay = false;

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

        window.clear();

        if (appStateNow == AppState::Menu)
        {
            bool hover = UpdateHoverWithText(menuOptionSprite, menuOptionText, mousePosF);
            bool hover2 = UpdateHoverWithText(menuOptionSprite2, menuOption2Text, mousePosF);
            bool hover3 = UpdateHoverWithText(menuOptionSprite3, menuOption3Text, mousePosF);
            bool mouseOverKart = IsMouseOverCircle(kartCircleSprite, mousePosF);
            int cartquantity = cart.GetItemCount();

            window.draw(menuBackgroundSprite);
            window.draw(menuOptionSprite);
            window.draw(menuOptionText);
            window.draw(menuOptionSprite2);
            window.draw(menuOption2Text);
            window.draw(menuOptionSprite3);
            window.draw(menuOption3Text);
            window.draw(kartCircleSprite);
            window.draw(kartSprite);

            if (mouseOverKart)
            {
                window.draw(invertedDialogueBoxSprite);
                window.draw(kartDialogueText);

                if (isLeftButtonPressed && !wasLeftButtonPressed)
                {
                    std::string content;
                    int totalItems = static_cast<int>(cart.GetItems().size());

                    for (std::pair<Product, int> pair : cart.GetItems())
                    {
                        content += pair.first.GetName() + " x" + std::to_string(pair.second) + "\n";
                    }

                    cartContentText.setString(content);

                 
                    int baseSize = 32;  
                    int minSize = 20;   
                    int maxLines = 15;  

                    int charSize;
                    if (totalItems <= maxLines)
                    {
                        charSize = baseSize;
                    }
                    else
                    {
                        charSize = baseSize - (totalItems - maxLines);
                        if (charSize < minSize)
                            charSize = minSize;
                    }

                    cartContentText.setCharacterSize(charSize);

                    // Garantir que texto caiba verticalmente na caixa
                    sf::FloatRect textBounds = cartContentText.getLocalBounds();
                    float boxHeight = cartContentSprite.getGlobalBounds().position.y;

                    while (textBounds.position.y > boxHeight && charSize > minSize)
                    {
                        charSize -= 1;
                        cartContentText.setCharacterSize(charSize);
                        textBounds = cartContentText.getLocalBounds();
                    }

                    CenterTextInBox(cartContentText, cartContentSprite);
                    cartDisplayClock.restart();
                    showCartDisplay = true;
                }

            }

            if (hover3 && isLeftButtonPressed && !wasLeftButtonPressed)
            {
                appStateNow = AppState::Start;
                FadeHelper(window, false);
                break;
            }

            if (hover && isLeftButtonPressed && !wasLeftButtonPressed)
            {
                appStateNow = AppState::Products;
                FadeHelper(window, false, 1);
                GetProducts(cart, appStateNow, window, font);
                FadeInHelper(window, 1, AppState::Menu);
            }

            if (hover2 && isLeftButtonPressed && !wasLeftButtonPressed)
            {
                if (cartquantity != 0)
                {
                    FadeHelper(window, false, 1);
                    appStateNow = AppState::Cashier;
                    PayProducts(window, appStateNow, font, cart);
                    FadeInHelper(window, 1, AppState::Menu);
                }


            }

            if (appStateNow == AppState::Start)
            {
                FadeHelper(window, false);
                return;
            }


            if (showCartDisplay)
            {
                if (cartDisplayClock.getElapsedTime().asSeconds() < 3.f)
                {
                    window.draw(cartContentSprite);
                    window.draw(cartContentText);
                }
                else
                {
                    showCartDisplay = false;
                }
            }

            

        }

        wasLeftButtonPressed = isLeftButtonPressed;
        window.display();
    }




}
