#ifndef _GUI_H_
#define _GUI_H_
#include <curses.h>
#include <vector>
#include <string>

// Forward declarations
struct Card;
class GuiComponent;
class GuiEvent;

class IGuiMediator
{
public:
    virtual void notify(const GuiComponent& sender, const GuiEvent& event) = 0;
private:
};

struct CardComponent
{
    WINDOW* win;
    Card* card;
    bool revealed;
};

class GuiManager : IGuiMediator
{
public:
    GuiManager();
    ~GuiManager();
    virtual void notify(const GuiComponent& sender, const GuiEvent& event) override;


    void DealerHand(std::vector<Card*> hand);
    void RevealDealerHand(std::vector<Card*> hand);
    void PlayerHand(std::vector<Card*> hand);

    void Print(const std::string& str);


    
private:
    void CreateWindow(WINDOW** win,int height,int width, int y, int x );
    void CreateCardSlots();
    void SetCard( Card* card, int id, bool face_up, bool player);

    std::string GeneratePattern(bool even);
    
private:
    int screen_width, screen_height;
    int log_win_height, log_win_width;
    int board_win_height, board_win_width;
    int card_width, card_height;
    int red_color, black_color; 
    WINDOW* log_win, *board_win;
    WINDOW* dealer_card_wins[10];
    WINDOW* player_card_wins[10];
};



class GuiComponent
{
public:
    GuiComponent(GuiManager* manager_);
protected:
    GuiManager *manager;
};

class GuiEvent
{
public:
private:
};

class GuiCard
{
public:
private:
};


#endif // _GUI_H_