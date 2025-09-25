#include "gui.h"
#include "deck.h"

GuiManager::GuiManager()
{
    // Init curses
    initscr();
    cbreak();
    halfdelay(1); // 100 ms input delay  
    noecho();
    start_color();
    getmaxyx(stdscr, screen_height, screen_width);

    board_win_height = screen_height - 7; 
    board_win_width = screen_width - 5;
    CreateWindow(&board_win, board_win_height,board_win_width, 1, 1 );

    log_win_height = 5;
    log_win_width = screen_width - 5;
    CreateWindow(&log_win, log_win_height,log_win_width, screen_height - 1 - log_win_height, 1 );

    card_width = 11;
    card_height = 9;
    int dealer_offset_y = 2;
    for(int i =0; i < 10; i++)
    {
        int dealer_offset_x = 3 + i*card_width;
        CreateWindow(&dealer_card_wins[i], card_height, card_width, dealer_offset_y, dealer_offset_x );
    }

    int player_offset_y = screen_height - log_win_height - 3 - card_height;
    for(int i =0; i < 10; i++)
    {
        int player_offset_x = 3 + i*card_width;
        CreateWindow(&player_card_wins[i], card_height, card_width, player_offset_y, player_offset_x);
    }

    int status;
    status = init_pair(red_color, COLOR_RED, COLOR_WHITE );
    status = init_pair(black_color, COLOR_BLACK, COLOR_WHITE);
    

    
}


GuiManager::~GuiManager()
{

}

void GuiManager::DealerHand(std::vector<Card*> hand)
{
    for(int i=0; i < hand.size(); i++)
    {
        SetCard(hand[i], i, false, false);
    }
}

void GuiManager::RevealDealerHand(std::vector<Card*> hand)
{
    for(int i=0; i < hand.size(); i++)
    {
        SetCard(hand[i], i, true, false);
    }
}

void GuiManager::PlayerHand(std::vector<Card*> hand)
{
    for(int i=0; i < hand.size(); i++)
    {
        SetCard(hand[i], i, true, true);
    }
}

void GuiManager::SetCard( Card* card, int id, bool face_up, bool player)
{


    WINDOW * win = player ? player_card_wins[id] : dealer_card_wins[id];
    if(face_up && card)
    {
        wclear(win);
        if( card->suit == Suit::CLUBS || 
            card->suit == Suit::DIAMONDS)
        {
            wattr_on(win, A_COLOR,&black_color);
        }
        else 
        {
            wattr_on(win, A_COLOR,&red_color);
        }
        
        box(win, 0, 0);
        mvwprintw(win, 1, 1, "%s", card->value.c_str());
        std::string suit = Deck::GetSuitString( card->suit).c_str();
        mvwprintw(win, card_height/2, card_width/2 - (int)suit.length()/2, "%s", suit.c_str());
        mvwprintw(win, card_height - 2, card_width - 2, "%s", card->value.c_str());        
  
        if( card->suit == Suit::CLUBS || 
            card->suit == Suit::DIAMONDS)
        {
            wattr_off(win, A_COLOR,&black_color);
        }
        else 
        {
            wattr_off(win, A_COLOR,&red_color);
        }
        getch();
        refresh();
        wrefresh(win);
    }
    else if(!face_up)
    {
        wclear(win);
        wattr_on(win, A_COLOR,&black_color);
        box(win, 0, 0);
        for(int i=1; i < card_height -1; i++)
        {
            mvwprintw(win, i, 1, "%s", GeneratePattern(i % 2 == 0).c_str()); 
        }
        wattr_off(win, A_COLOR,&black_color);
        getch();
        refresh();
        wrefresh(win);
    }
}

std::string GuiManager::GeneratePattern(bool even)
{
    std::string result;
    for(int i = 0; i < card_width -2; i++)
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

void GuiManager::CreateWindow(WINDOW** win,int height,int width, int y, int x )
{
    *win = newwin(height ,width, y , x );
    box(*win,0,0);
    refresh();
    wrefresh(*win);
}

void GuiManager::Print(const std::string& str)
{
    wclear(log_win);
    box(log_win,0,0);
    mvwprintw(log_win,1 , 1, str.c_str());
    refresh();
    wrefresh(log_win);
}
void GuiManager::notify(const GuiComponent& sender, const GuiEvent& event) {}