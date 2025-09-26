#ifndef _GUI_H_
#define _GUI_H_
#include <curses.h>
#include <vector>
#include <string>


// Forward declarations
struct Card;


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

class GuiScreen
{
public:
    virtual void Update() = 0;
    virtual void Show(bool show) = 0;
protected:
    virtual void CreateWindow(WINDOW** win,int height,int width, int y, int x );
    int mScreenWidth, mScreenHeight; 
    bool mShow;
};

class GuiInGameScreen : public GuiScreen
{
public:
    GuiInGameScreen();
    virtual void Update() override;
    virtual void Show(bool show) override;

    void SetDealerHand(std::vector<Card*> hand , bool revealed = false); 
    void SetPlayerHand(std::vector<Card*> hand);
    void SetLogText(const std::string& str);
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
    START_GAME = 0,
    QUIT_GAME
};

class GuiInGameMenu : public GuiScreen
{
public:
    GuiInGameMenu();
    virtual void Update() override;
    virtual void Show(bool show) override;

    void SetMenuSelection(int selected);
    void RegenerateScreen();
private:
    
    void DrawMenu();
    void DrawTextHeighlighted(WINDOW** win, int x, int y,std::string str, bool highlight);
private:
    WINDOW* mWindow;
    int mSelected, mPreviousSelected;
    int mWinHeight, mWinWidth;
};

class GuiManager 
{
public:
    GuiManager();
    ~GuiManager();

    void Update();
    void Clear();

    void SetDealerHand(std::vector<Card*> hand , bool revealed = false); 
    void SetPlayerHand(std::vector<Card*> hand);
    void SetLogText(const std::string& str);
    void SetMenuSelection(int selected);

    void InGame(bool in_game);

private:

    int mScreenWidth, mScreenHeight;
    bool mInGame;

    GuiInGameScreen* mInGameScreen;
    GuiInGameMenu* mInGameMenu;

};



#endif // _GUI_H_