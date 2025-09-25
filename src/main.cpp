#include "blackjack.h"


int main(int argc, char** argv){
    int return_code = 0;
    Game* g = Game::GetInstance();
    return_code = g->Run();
    return_code = Game::Shutdown();
    return return_code;
}
