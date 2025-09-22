#include "blackjack.h"


int main(int argc, char** argv){
    int return_code = 0;
    Game* g = Game::GetInstance();
    return_code = g->Run();
    return_code = Game::Shutdown();
    return return_code;
}


Game* Game::instance = nullptr;
Game* Game::GetInstance()
{
    if(instance == nullptr)
    {
        instance = new Game();
    }
    return instance;
}

int Game::Shutdown()
{
    delete instance;
    return 0;
}


Game::Game()
{
    deck = new Deck(1);
    is_running = true;
}

Game::~Game()
{
    if( deck)
    {
        delete deck;
    }
    
}

int Game::Run()
{
    // TEMP
    deck->Shuffle();
    int i=0;
    // END
    while(is_running)
    {
        auto cc = deck->CurrentCount();
        auto dc = deck->DiscardCount();
        Card* card = deck->PickCard();
        std::cout << deck->ToString();


        std::cin.get();

        i++;
        if(i==10)
        {
            std::cout << "Regenerating deck" << std::endl;
            deck->Regenerate();
            deck->Shuffle();
            i = 0;
        }
    }

    return 0;
}