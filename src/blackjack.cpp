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
    // Init curses
    initscr();
    cbreak();
    // raw();
    noecho();
    start_color();

    // Default config
    config = {
        .n_players = 1,
        .n_decks = 1,
        .cut_pct = 0.1f
    };

    selected_choice = 0;
    state = GameState::Ingame; //TODO
    is_running = true;

    // TEMP
    TransitionToInGame();
}

Game::~Game()
{
    if( deck)
    {
        delete deck;
    }
    
}

int16_t Game::Run()
{
    while(is_running)
    {
        Draw();
        HandleState();
        HandleInput();

    }

    return 0;
}

void Game::HandleInput()
{
    int value = getch();
    std::cout << "Choice: " << value << std::endl;
}

void Game::HandleState()
{
    switch (state)
    {
    case MainMenu:
        StateMainMenu();
        break;
    case Ingame:
        StateInGame();
        break;
    case Postgame:
        StatePostGame();
        break;
    }
}

void Game::SetConfig(const GameConfig& conf)
{
    config.n_decks = conf.n_decks;
    config.n_players = conf.n_players;
    config.cut_pct = conf.cut_pct;
}

void Game::Draw()
{

}

void Game::StateMainMenu()
{

}

void Game::StateInGame()
{

}

void Game::StatePostGame()
{

}

void Game::TransitionToPostGame()
{
    delete dealer;
    for(auto player : players)
    {
        delete player;
    }
    delete deck;
}

void Game::TransitionToInGame()
{
    // Initialize game
    std::cout   << "Staring game for " << config.n_players 
                << " players" << std::endl;
    dealer = new Player("Dealer");
    for(uint16_t i=0; i < config.n_players; i++)
    {
        std::stringstream ss;
        ss << "Player" << (i+1);
        players.push_back(new Player(ss.str()));
    }
    std::cout   << "Building " << config.n_decks 
                << " Deck(s)" << ". Cutting: " 
                << (int)(config.n_decks*52*config.cut_pct)
                << " Cards" << std::endl;
    deck = new Deck(config.n_decks);
    deck->Regenerate();
    deck->Shuffle_n_cut(config.cut_pct);
    std::cout << "Game Ready! " <<  players[0]->Name() << "'s turn" << std::endl;
}

void Game::TestDeck()
{
    // TEMP
    // TODO: load deck from config
    deck = new Deck(1);
    deck->Shuffle_n_cut();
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
            deck->Shuffle_n_cut();
            i = 0;
        }
    }
}