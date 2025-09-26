#ifndef _GUI_H_
#define _GUI_H_
#include <curses.h>
#include <vector>
#include <string>


// Forward declarations
struct Card;

/// @brief The Immediate UI state
class UIInGameState
{
public:
    std::vector<Card*> dealerHand;
    bool dealerHandRevealed;
    bool dealerStand;
    std::vector<Card*> playerHand;
    bool playerStand;
    std::string logText;
    bool initialized;
public:
    UIInGameState() = default;
    UIInGameState(const UIInGameState& other);
    UIInGameState& operator=(const UIInGameState& other);
    bool operator!=(const UIInGameState& other);
};

/// @brief Base class for full screen UI
class GuiScreen
{
public:
    /// @brief Update function to run once every game loop
    virtual void Update() = 0;

    /// @brief Make UI screen visible
    /// @param show screen
    virtual void Show(bool show) = 0;
protected:
    virtual void CreateWindow(WINDOW** win,int height,int width, int y, int x );
    int mScreenWidth, mScreenHeight; 
    bool mShow;
};

/// @brief Ingame UI Screen implementation
class GuiInGameScreen : public GuiScreen
{
public:
    GuiInGameScreen();
    virtual void Update() override;
    virtual void Show(bool show) override;

    /// @brief Set the dealer hand as UI cards, Second card is always revealed
    /// @param hand 
    /// @param revealed reveal all dealer cards
    void SetDealerHand(std::vector<Card*> hand , bool revealed = false); 

    /// @brief Set the player hand as UI cads
    /// @param hand 
    void SetPlayerHand(std::vector<Card*> hand);

    /// @brief Set the text in the bottom panel
    /// @param str text to display
    void SetLogText(const std::string& str);

    /// @brief Rebuild the screen UI elements
    void RegenerateScreen();
private:
    
    void DrawDealerHand();
    void DrawPlayerHand();
    void DrawLogText();
    void DrawCard( Card* card, int id, bool face_up, bool player);
    
    std::string GeneratePattern(bool even);
    
private:
    int mLogWinHeight, mlogWinWidth;
    int mBoardWinHeight, mBoardWinWidth;
    int mCardWidth, mCardHeight;
    int mRedColor, mBlackColor; 
    WINDOW* mLogWindow, *mBoardWindow;
    WINDOW* mDealerCardWindows[10];
    WINDOW* mPlayerCardWindows[10];
    UIInGameState mInGameState, mInGamePreviousState;

};

enum MainMenuEntry
{
    START_GAME,
    QUIT_GAME
};

/// @brief UI screen for the Main Menu
class GuiInGameMenu : public GuiScreen
{
public:
    GuiInGameMenu();
    virtual void Update() override;
    virtual void Show(bool show) override;

    /// @brief Set which menu item is selected
    /// @param selected integer representing the index of the menu item
    void SetMenuSelection(int selected);

    /// @brief Rebuild the complete UI screen
    void RegenerateScreen();
private:
    
    void DrawMenu();
    void DrawTextHeighlighted(WINDOW** win, int x, int y,std::string str, bool highlight);
private:
    WINDOW* mWindow;
    int mSelected, mPreviousSelected;
    int mWinHeight, mWinWidth;
};

/// @brief Main UI Manger
class GuiManager 
{
public:
    GuiManager();
    ~GuiManager();

    /// @brief Update function to be called in the main loop
    void Update();

    /// @brief Full screen clear
    void Clear();

    /// @brief Pass through to GuiInGameScreen 
    /// @param hand 
    /// @param revealed 
    void SetDealerHand(std::vector<Card*> hand , bool revealed = false); 

    /// @brief Pass through to GuiInGameScreen
    /// @param hand 
    void SetPlayerHand(std::vector<Card*> hand);

    /// @brief Pass through to GuiInGameScreen
    /// @param str 
    void SetLogText(const std::string& str);

    /// @brief Pass through to GuiInGameMenu
    /// @param selected 
    void SetMenuSelection(int selected);

    /// @brief Sets whether the game is in Main menu or Ingame state
    /// @param in_game 
    void InGame(bool in_game);

private:

    int mScreenWidth, mScreenHeight;
    bool mInGame;

    GuiInGameScreen* mInGameScreen;
    GuiInGameMenu* mInGameMenu;

};



#endif // _GUI_H_