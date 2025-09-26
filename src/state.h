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

    /// @brief Set the game ptr as context for the states
    /// @param game ptr to the game
    void set_context( Game * game);

    /// @brief Update function to be called in the main loop
    virtual void Update() = 0;
    

};

/// @brief Class implementing the top level game states
class GameState : public BaseState 
{
public:
    /// @brief 
    virtual void HandleInput() = 0;
};


class InGameState : public GameState
{
public:
    InGameState(Game * game);
    virtual void Update() override;
    virtual void HandleInput() override;
};

class PostGameState :  public GameState
{
public:
    PostGameState()= default;
    virtual void Update() override;
    virtual void HandleInput() override;
};

class MainMenuState : public GameState
{
public:
    MainMenuState( Game * game);
    void Update() override;
    virtual void HandleInput() override;
};



class UserState : public BaseState {};

class IdleState : public UserState
{
public:
    void Update() override;
};

class WaitingState : public UserState
{
public:
    void Update() override;
};



#endif //_STATE_H_