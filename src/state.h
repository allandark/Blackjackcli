#ifndef _STATE_H_
#define _STATE_H_

// Forward declarations
class Game;
class Player;

/// @brief Base class for Finite State Machines
class BaseState
{
protected:
    Game * mGame;
public:
    virtual ~BaseState() = default;

    /// @brief Set the game ptr as context for the states.
    /// @param game ptr to the game
    void set_context( Game * game);

    /// @brief Update function to be called in the main loop.
    virtual void Update() = 0;
    

};

/// @brief Class implementing the top level game states.
class GameState : public BaseState 
{
public:
    /// @brief Input Function to poll key events.
    virtual void HandleInput() = 0;
};


/// @brief Top level game state implementation for ingame.
class InGameState : public GameState
{
public:
    InGameState(Game * game);
    virtual void Update() override;
    virtual void HandleInput() override;
};

/// @brief Top level game state implementation for post game.
class PostGameState :  public GameState
{
public:
    PostGameState()= default;
    virtual void Update() override;
    virtual void HandleInput() override;
};

/// @brief Top level game state implementation for main menu.
class MainMenuState : public GameState
{
public:
    MainMenuState( Game * game);
    void Update() override;
    virtual void HandleInput() override;
};


/// @brief Parent class for the user input state. This is for handling wheter waiting for user action or not.
class UserState : public BaseState {};

/// @brief Implementation of the idle state. This is when the game waits for user input.
class IdleState : public UserState
{
public:
    void Update() override;
};

/// @brief  Implementation of the waiting state. This is when the user waits for game proceed.
class WaitingState : public UserState
{
public:
    void Update() override;
};



#endif //_STATE_H_