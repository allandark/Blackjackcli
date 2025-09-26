#include "state.h"

#include "blackjack.h"


void BaseState::set_context(Game * game)
{
    this->mGame = game;
}

//--- InGameState ---//

InGameState::InGameState(Game * game)
{
    mGame = game;
    // Transition to ingame
    mGame->mGuiManager->InGame(true);
    mGame->SetupGame();   
    mGame->NextTurn(mGame->mPlayers[0]);
    // Deal cards
    mGame->Turn(&mGame->mPlayers[0]);
    mGame->mGuiManager->SetPlayerHand(mGame->mPlayers[0]->Hand());
    mGame->Turn(&mGame->mDealer);
    mGame->mGuiManager->SetDealerHand(mGame->mDealer->Hand());
    mGame->NextTurn(mGame->mDealer);    
}

void InGameState::Update()
{
    mGame->mUserState->Update();
}

void InGameState::HandleInput()
{
    mGame->mSelectedChoice = getch();
}

//--- PostGameState ---//

void PostGameState::Update()    
{
    switch (mGame->mSelectedChoice)
    {
    case 10:        
        SAFE_DELETE(mGame->mDealer);
        for(auto player : mGame->mPlayers)
        {
            SAFE_DELETE( player);
        }
        mGame->mPlayers.clear();
        SAFE_DELETE(mGame->mDeck);
        mGame->SetupGame();        
        mGame->TransitionTo(new IdleState);
        mGame->TransitionTo(new InGameState(mGame));
        break;
    case 'q':        
        mGame->TransitionTo(new MainMenuState(mGame));
        break;
    }
}

void PostGameState::HandleInput()
{
    mGame->mSelectedChoice = getch();
    
}

//--- MainMenuState ---//

MainMenuState::MainMenuState( Game * game)
{
    mGame = game;
    mGame->mMainMenuSelection = 0;
    SAFE_DELETE(mGame->mDealer);
    for(auto player : mGame->mPlayers)
    {
        SAFE_DELETE( player);
    }
    mGame->mPlayers.clear();
    SAFE_DELETE(mGame->mDeck);
    mGame->mGuiManager->InGame(false);
}

void MainMenuState::Update()
{
    switch (mGame->mSelectedChoice)
    {
        // Enter is pressed
    case 10:
        if(mGame->mMainMenuSelection == MainMenuEntry::START_GAME)
        {            
            mGame->TransitionTo(new InGameState(mGame));
        }
        else if(mGame->mMainMenuSelection == MainMenuEntry::QUIT_GAME)
        {
            mGame->SignalShutdown();
        }

        break;
    case 'q':
        mGame->SignalShutdown();
        break;
    case KEY_DOWN:
        mGame->mMainMenuSelection++;
        if(mGame->mMainMenuSelection > 1)
        {
            mGame->mMainMenuSelection = 1;
        }
        mGame->mGuiManager->SetMenuSelection(mGame->mMainMenuSelection);
        break;
    case KEY_UP:
        mGame->mMainMenuSelection--;
        if(mGame->mMainMenuSelection < 0)
        {
            mGame->mMainMenuSelection = 0;
        }
        mGame->mGuiManager->SetMenuSelection(mGame->mMainMenuSelection);
        break;
    
    }
}

void MainMenuState::HandleInput()
{
    mGame->mSelectedChoice = getch();
}




void IdleState::Update()
{
    switch (mGame->mSelectedChoice)
    {
        case 'h':
            mGame->mPlayers[0]->mState = PlayerState::HIT;
            mGame->TransitionTo(new WaitingState);
            break;
        case 's':
            mGame->mPlayers[0]->mState = PlayerState::STAND;            
            mGame->TransitionTo(new WaitingState);
            break;
    }


}


void WaitingState::Update()
{
    
    if(mGame->mPlayers[0]->mState == PlayerState::HIT )
        {
            mGame->Turn(&mGame->mPlayers[0]);
            if(mGame->CheckForBust(mGame->mPlayers[0]))
            {
                mGame->mPlayers[0]->mState = PlayerState::BUST;                
            }
            mGame->mGuiManager->SetPlayerHand(mGame->mPlayers[0]->Hand());
            if (mGame->mPlayers[0]->mState == PlayerState::HIT ||
                mGame->mPlayers[0]->mState == PlayerState::IDLE)
            {
                mGame->NextTurn(mGame->mPlayers[0]);
                return;
            }
        }

    if( mGame->mPlayers[0]->mState == PlayerState::BUST || 
        mGame->mPlayers[0]->mState == PlayerState::STAND)
    {
        if(mGame->CheckForBust(mGame->mDealer))
        {
            mGame->mDealer->mState = PlayerState::BUST;                
        }
        mGame->Turn(&mGame->mDealer);
        mGame->mDealer->DealerTurn();

        mGame->mGuiManager->SetDealerHand(mGame->mDealer->Hand());
    }
        

    // Check if game is done
    if((mGame->mPlayers[0]->mState == PlayerState::BUST || 
        mGame->mPlayers[0]->mState == PlayerState::STAND) &&
        (mGame->mDealer->mState == PlayerState::BUST || 
        mGame->mDealer->mState == PlayerState::STAND))
    {
        mGame->mGuiManager->SetDealerHand(mGame->mDealer->Hand(), true);
        Player* winner =  mGame->FindWinner();
        mGame->mGuiManager->SetLogText(std::format("{} won the game - Press 'q' to exit or enter to play again",winner->Name()));
        mGame->TransitionTo(new PostGameState);

    }          
        
}




