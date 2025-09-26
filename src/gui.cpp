#include "gui.h"
#include "deck.h"
#include "fix_cp.h"

UIInGameState::UIInGameState(const UIInGameState& other)
{
    this->dealerHand.clear();
    for(auto card : other.dealerHand)
    {
        this->dealerHand.push_back(card);
    }
    this->playerStand = other.playerStand;
    this->playerHand.clear();
    for(auto card : other.playerHand)
    {
        this->playerHand.push_back(card);
    }
    this->dealerHandRevealed = other.dealerHandRevealed;
    this->dealerStand = other.dealerStand;
    this->logText = other.logText;
    this->initialized = other.initialized;
}
UIInGameState& UIInGameState::operator=(const UIInGameState& other)
{
    this->dealerHand.clear();
    for(auto card : other.dealerHand)
    {
        this->dealerHand.push_back(card);
    }
    this->playerHand.clear();
    this->dealerStand = other.dealerStand;
    this->playerStand = other.playerStand;
    for(auto card : other.playerHand)
    {
        this->playerHand.push_back(card);
    }
    this->dealerHandRevealed = other.dealerHandRevealed;
    this->logText = other.logText;
    this->initialized = other.initialized;
    return *this;
}
bool UIInGameState::operator!=(const UIInGameState& other)
{
    return  this->dealerHand != other.dealerHand ||
            this->dealerHandRevealed != other.dealerHandRevealed ||
            this->playerHand != other.playerHand ||
            this->logText != other.logText ||
            this->initialized != other.initialized || 
            this->dealerStand != other.dealerStand ||
            this->playerStand != other.playerStand;
}

void GuiScreen::CreateWindow(WINDOW** win,int height,int width, int y, int x )
{
    *win = newwin(height ,width, y , x );
    box(*win,0,0);
    refresh();
    wrefresh(*win);
}


GuiInGameScreen::GuiInGameScreen()
{
    mInGameState.dealerHand.clear();
    mInGameState.playerHand.clear();
    mInGameState.dealerHandRevealed = false;
    mInGameState.logText = "";
    mInGameState.initialized = true;
    mInGameState.playerStand = false;
    mInGameState.dealerStand = false;
    mInGamePreviousState.initialized = false;

   
    //RegenerateBoard();
}

void GuiInGameScreen::Update()
{
    if(!mShow)
    {
        return;
    }
    if(is_termresized())
        {
            RegenerateScreen();
        }

    if(mInGameState != mInGamePreviousState)
    {
        DrawPlayerHand();
        DrawDealerHand();
        DrawLogText();
        mInGameState.initialized = true;
        mInGamePreviousState = mInGameState;
    }
}

void GuiInGameScreen::Show(bool show) 
{
    mShow = show;
    mInGameState.initialized = false; // Force redraw
}


void GuiInGameScreen::SetDealerHand(std::vector<Card*> hand, bool revealed)
{
    mInGameState.dealerHand.clear();
    mInGameState.dealerHandRevealed = revealed;
    for(auto card : hand)
    {
        mInGameState.dealerHand.push_back(card);
    }
}

void GuiInGameScreen::SetPlayerHand(std::vector<Card*> hand)
{
    mInGameState.playerHand.clear();
    for(auto card : hand)
    {
        mInGameState.playerHand.push_back(card);
    }
}

void GuiInGameScreen::SetLogText(const std::string& str)
{
    mInGameState.logText = str;
}


void GuiInGameScreen::RegenerateScreen()
{
    resize_term(0, 0);  // Auto-detect new size
    clear();
    refresh();
    getmaxyx(stdscr, mScreenHeight, mScreenWidth);

    mBoardWinHeight = mScreenHeight - 7; 
    mBoardWinWidth = mScreenWidth - 5;
    CreateWindow(&mBoardWindow, mBoardWinHeight,mBoardWinWidth, 1, 1 );
    std::string dealer_str = "Dealer";
    std::string player_str = "Player";
    mvwprintw(mBoardWindow, 1, mBoardWinWidth/2 - (int)dealer_str.length()/2,dealer_str.c_str());
    mvwprintw(mBoardWindow, mBoardWinHeight-2, mBoardWinWidth/2 - (int)player_str.length()/2,player_str.c_str());
    refresh();
    wrefresh(mBoardWindow);

    mLogWinHeight = 5;
    mlogWinWidth = mScreenWidth - 5;
    CreateWindow(&mLogWindow, mLogWinHeight,mlogWinWidth, mScreenHeight - 1 - mLogWinHeight, 1 );

    mCardWidth = 11;
    mCardHeight = 9;
    int dealer_offset_y = 3;
    for(int i =0; i < 10; i++)
    {
        int dealer_offset_x = 3 + i*mCardWidth;
        CreateWindow(&mDealerCardWindows[i], mCardHeight, mCardWidth, dealer_offset_y, dealer_offset_x );
    }

    int player_offset_y = mScreenHeight - mLogWinHeight - 3 - mCardHeight;
    for(int i =0; i < 10; i++)
    {
        int player_offset_x = 3 + i*mCardWidth;
        CreateWindow(&mPlayerCardWindows[i], mCardHeight, mCardWidth, player_offset_y, player_offset_x);
    }

    int status;
    status = init_pair(mRedColor, COLOR_RED, COLOR_WHITE );
    status = init_pair(mBlackColor, COLOR_BLACK, COLOR_WHITE);
    mInGameState.initialized = false;
    mInGamePreviousState.initialized = true;
}


void GuiInGameScreen::DrawCard( Card* card, int id, bool face_up, bool player)
{
    WINDOW * win = player ? mPlayerCardWindows[id] : mDealerCardWindows[id];
    if(face_up && card)
    {
        wclear(win);
        if( card->suit == Suit::CLUBS || 
            card->suit == Suit::DIAMONDS)
        {
            wattr_on(win, A_COLOR,&mBlackColor);
        }
        else 
        {
            wattr_on(win, A_COLOR,&mRedColor);
        }
        
        box(win, 0, 0);
        mvwprintw(win, 1, 1, "%s", card->value.c_str());
        std::string suit = Deck::GetSuitString( card->suit).c_str();
        mvwprintw(win, mCardHeight/2, mCardWidth/2 - (int)suit.length()/2, "%s", suit.c_str());
        mvwprintw(win, mCardHeight - 2, mCardWidth - 3, "%s", card->value.c_str());        
  
        if( card->suit == Suit::CLUBS || 
            card->suit == Suit::DIAMONDS)
        {
            wattr_off(win, A_COLOR,&mBlackColor);
        }
        else 
        {
            wattr_off(win, A_COLOR,&mRedColor);
        }
        getch();
        refresh();
        wrefresh(win);
    }
    else if(!face_up)
    {
        wclear(win);
        wattr_on(win, A_COLOR,&mBlackColor);
        box(win, 0, 0);
        for(int i=1; i < mCardHeight -1; i++)
        {
            mvwprintw(win, i, 1, "%s", GeneratePattern(i % 2 == 0).c_str()); 
        }
        wattr_off(win, A_COLOR,&mBlackColor);
        getch();
        refresh();
        wrefresh(win);
    }
}

std::string GuiInGameScreen::GeneratePattern(bool even)
{
    std::string result;
    for(int i = 0; i < mCardWidth -2; i++)
    {
        if( even)
        {
            result = (i % 2 == 0) ? result + "X" : result + " ";
        }
        else 
        {
            result = (i % 2 == 0) ? result + " " : result + "X";
        }
        
    }
    return result;
}


void GuiInGameScreen::DrawDealerHand()
{
    for(int i=0; i < mInGameState.dealerHand.size(); i++)
    {
        if(mInGameState.dealerHandRevealed)
        {
            DrawCard(mInGameState.dealerHand[i], i, true, false);
        }
        else 
        {
            if(i == 1)
            {
                DrawCard(mInGameState.dealerHand[i], i, true, false);
            }
            else
            {
                DrawCard(mInGameState.dealerHand[i], i, false, false);
            }
            
        }
    }
}

void GuiInGameScreen::DrawPlayerHand()
{
    for(int i=0; i < mInGameState.playerHand.size(); i++)
    {
        DrawCard(mInGameState.playerHand[i], i, true, true);
    }
}


void GuiInGameScreen::DrawLogText()
{
    wclear(mLogWindow);
    box(mLogWindow,0,0);
    mvwprintw(mLogWindow, 2, 1, mInGameState.logText.c_str());

    if(mInGameState.dealerStand)
    {
        std::string dealer_stand = "Dealer - Stand";
        mvwprintw(mLogWindow, 1, mBoardWinWidth - 1 - (int)dealer_stand.length(), dealer_stand.c_str());
    }
    if(mInGameState.playerStand)
    {
        std::string player_stand = "Player - Stand";
        mvwprintw(mLogWindow, 3, mBoardWinWidth - 1 - (int)player_stand.length(), player_stand.c_str());
    }
    refresh();
    wrefresh(mLogWindow);
}

GuiInGameMenu::GuiInGameMenu()
{

    mPreviousSelected = -1;
    mSelected = 0;
}

void GuiInGameMenu::Update()
{
    if(!mShow)
    {
        return;
    }
    if(is_termresized())
    {
        RegenerateScreen();
    }

    if(mSelected != mPreviousSelected)
    {
        DrawMenu();
        mPreviousSelected = mSelected;
    }
}
void GuiInGameMenu::Show(bool show)
{
    mShow = show;
    // Force Redraw
    mSelected = 0;
    mPreviousSelected = -1;

}

void GuiInGameMenu::SetMenuSelection(int selected)
{
    mSelected = selected;
}

void GuiInGameMenu::RegenerateScreen()
{
    resize_term(0, 0);  // Auto-detect new size
    clear();
    refresh();
    getmaxyx(stdscr, mScreenHeight, mScreenWidth);
    mWinHeight = mScreenHeight - 7; 
    mWinWidth = mScreenWidth - 5;
    CreateWindow(&mWindow,mWinHeight, mWinWidth,1,1 );
    keypad(mWindow, true);
}

void GuiInGameMenu::DrawMenu()
{
    std::string title_str  = "Blackjack CLI";
    std::string start_game_str = "Start Game";
    std::string quit_game_str =   "Quit Game";
    int x_center_offset = mWinWidth / 2 ; 
    mvwprintw(mWindow, 1,x_center_offset - (int)title_str.length()/2, title_str.c_str());
    DrawTextHeighlighted(   &mWindow, 
                            x_center_offset - (int)title_str.length()/2,3,
                            start_game_str, mSelected == 0 ? true : false  );
    DrawTextHeighlighted(   &mWindow, 
                            x_center_offset - (int)title_str.length()/2,5,
                            quit_game_str, mSelected == 1 ? true : false  );
    refresh();
    wrefresh(mWindow);
}

void GuiInGameMenu::DrawTextHeighlighted(WINDOW** win, int x, int y,std::string str, bool highlight)
{
    if(highlight) 
    {
        wattr_on(*win, A_REVERSE,0);
    }
    mvwprintw(*win, y, x, str.c_str());
    if(highlight) 
    {
        wattr_off(*win, A_REVERSE,0);
    }
}


GuiManager::GuiManager()
{
    // Init curses
    initscr();
    cbreak();
    halfdelay(1); // 100 ms input delay  
    noecho();
    start_color();
    keypad(stdscr, TRUE);
    getmaxyx(stdscr, mScreenHeight, mScreenWidth);

    mInGameScreen = new GuiInGameScreen;
    mInGameMenu = new GuiInGameMenu;
    mInGame = false;
}


GuiManager::~GuiManager()
{
    SAFE_DELETE(mInGameScreen);
    SAFE_DELETE(mInGameMenu);
    endwin();
}

void GuiManager::Update()
{
    mInGameScreen->Update();
    mInGameMenu->Update();
}

void GuiManager::InGame(bool in_game)
{
    if(in_game )
    {
        mInGameMenu->Show(false);
        mInGameScreen->Show(true);
        mInGameScreen->RegenerateScreen();
    } else 
    {
        mInGameScreen->Show(false);
        mInGameMenu->Show(true);
        mInGameMenu->RegenerateScreen();
    }
    mInGame = in_game;
}

void GuiManager::Clear()
{
    clear();
    refresh();
}


void GuiManager::SetDealerHand(std::vector<Card*> hand, bool revealed)
{
    mInGameScreen->SetDealerHand(hand, revealed);
}

void GuiManager::SetPlayerHand(std::vector<Card*> hand)
{
    mInGameScreen->SetPlayerHand(hand);
}

void GuiManager::SetLogText(const std::string& str)
{
    mInGameScreen->SetLogText(str);
}

void GuiManager::SetMenuSelection(int selected)
{
    mInGameMenu->SetMenuSelection(selected); 
}


