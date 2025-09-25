#ifndef _STATE_H_
#define _STATE_H_

class Game;

class BaseState
{
protected:
    Game * mGame;
public:
    virtual ~BaseState() = default;
    void set_context( Game * game);

    virtual void Update() = 0;

};

class GameState : public BaseState {};

class MainMenuState : public GameState
{
public:
    void Update() override;
};

class InGameState : public GameState
{
public:
    void Update() override;
};

class PostState : public GameState
{
public:
    void Update() override;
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