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
        .n_decks = 1,
        .cut_pct = 0.1f
    };

    mSelectedChoice = 0;
    mGameState = NULL;
    mUserState = NULL;
    

    TransitionToInGame();
    TransitionTo(new InGameState);
    mIsRunning = true;
}

Game::~Game()
{
    SAFE_DELETE(mGuiManager);
    SAFE_DELETE(mDeck);
    SAFE_DELETE(mGameState);
    SAFE_DELETE(mUserState);


}

int16_t Game::Run()
{
    while(mIsRunning)
    {
        mGameState->Update();
        HandleInput();
    }
    return 0;
}

void Game::HandleInput()
{
    mSelectedChoice = getch();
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


void Game::NextTurn()
{
    for(auto p : mPlayers)
    {        
        mTurnQueue.push(p);
    }
    mTurnQueue.push(mDealer);

    mCurrentPlayer = mTurnQueue.front();
    mTurnQueue.pop();    
    mGuiManager->Print(std::format("{}'s turn - Hit(h) or Stand(s)?",mCurrentPlayer->Name()));
    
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


void Game::UserStateHandler()
{
    mUserState->Update();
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
        mGuiManager->Print("Dealer won the game!");
        return mDealer;
    }
    else
    {
        mGuiManager->Print("Player won the game!");
        return mPlayers[0];
    } 
}


void Game::TransitionToInGame()
{

    SetupGame();   
    NextTurn();
    // Deal cards
    Turn();
    mGuiManager->PlayerHand(mCurrentPlayer->Hand());
    mCurrentPlayer = mTurnQueue.front();
    mTurnQueue.pop();
    Turn();
    mGuiManager->DealerHand(mCurrentPlayer->Hand());
    NextTurn();    
    TransitionTo(new IdleState);
}

void Game::TransitionToPostGame()
{
    delete mDealer;
    for(auto player : mPlayers)
    {
        delete player;
    }
    delete mDeck;
}

void Game::Turn()
{
    if(mCurrentPlayer->first_turn){
        mCurrentPlayer->GiveCard(mDeck->PickCard());
        mCurrentPlayer->first_turn = false;
    }
    mCurrentPlayer->GiveCard(mDeck->PickCard());
    uint8_t value = mCurrentPlayer->CalculateValue();
    mCurrentPlayer->status = PlayerStatus::IDLE;   
}


