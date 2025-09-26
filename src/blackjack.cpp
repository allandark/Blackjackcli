#include "blackjack.h"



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



    mGuiManager = new GuiManager;

    // Default config
    config = {
        .n_players = 1,
        .n_decks = 2,
        .cut_pct = 0.1f
    };

    mSelectedChoice = 0;
    mMainMenuSelection = 0;
    mGameState = NULL;
    mUserState = NULL;
    mDealer = NULL;
    mDeck = NULL;    
    mGuiManager->InGame(false);
    TransitionTo(new MainMenuState(this));
    mIsRunning = true;
}

Game::~Game()
{
    SAFE_DELETE(mGuiManager);
    
    SAFE_DELETE(mGameState);
    SAFE_DELETE(mUserState);
    for(auto player : mPlayers)
    {
        SAFE_DELETE(player);
    }
    mPlayers.clear();
    SAFE_DELETE(mDealer);
    SAFE_DELETE(mDeck);
    

}

int16_t Game::Run()
{
    while(mIsRunning)
    {
        mGuiManager->Update();
        mGameState->Update();
        mGameState->HandleInput();
    }
    return 0;
}


void Game::TransitionTo(GameState * state)
{
    if(mGameState != NULL)
    {
        delete mGameState;
    }
    mGameState = state;
    mGameState->set_context(this);
}

void Game::TransitionTo(UserState * state)
{
    if(mUserState != NULL)
    {
        delete mUserState;
    }
    mUserState = state;
    mUserState->set_context(this);
}

void Game::SetConfig(const GameConfig& conf)
{
    config.n_decks = conf.n_decks;
    config.n_players = conf.n_players;
    config.cut_pct = conf.cut_pct;
}

void Game::SignalShutdown()
{
    mIsRunning = false;
}


void Game::NextTurn(Player* player)
{

    switch(player->mState )
    {
        case PlayerState::STAND:
            mGuiManager->SetLogText(std::format("{} chose Stand!",player->Name()));
            TransitionTo(new WaitingState);
            break;
        case PlayerState::BUST:
            mGuiManager->SetLogText(std::format("{} is bust!", player->Name()));
            TransitionTo(new WaitingState);
            break;
        case PlayerState::IDLE:
        case PlayerState::HIT:
            mGuiManager->SetLogText(std::format("{}'s turn - Hit(h) or Stand(s)?",player->Name()));

            TransitionTo(new IdleState);
            break;
    }

    
    
}
void Game::SetupGame()
{
    // Initialize Players
    mDealer = new Player("Dealer");
    for(uint16_t i=0; i < config.n_players; i++)
    {
        std::stringstream ss;
        ss << "Player" << (i+1);
        Player* p = new Player(ss.str());
        mPlayers.push_back(p);        
    }
    
    // Build deck
    mDeck = new Deck(config.n_decks);
    mDeck->Regenerate();
    mDeck->Shuffle_n_cut(config.cut_pct);

}



bool Game::CheckForBust(Player* player)
{
    return player->CalculateValue() > 21;
}

Player * Game::FindWinner()
{
    int p_value = mPlayers[0]->CalculateValue();
    int d_value = mDealer->CalculateValue();
    if (    p_value > 21 || 
            d_value == p_value ||
            (d_value > p_value && d_value < 22))
    {
        mGuiManager->SetLogText("Dealer won the game!");
        return mDealer;
    }
    else
    {
        mGuiManager->SetLogText("Player won the game!");
        return mPlayers[0];
    } 
}


void Game::Turn(Player** player)
{
    if((*player)->mState == PlayerState::STAND)
    {
        return;
    }
    if((*player)->mFirstTurn){
        (*player)->GiveCard(mDeck->PickCard());
        (*player)->mFirstTurn = false;
    }
    (*player)->GiveCard(mDeck->PickCard());
    uint8_t value = (*player)->CalculateValue();
    (*player)->mState = PlayerState::IDLE;   
}


