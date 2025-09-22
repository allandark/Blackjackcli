#ifndef _DECK_H_
#define _DECK_H_
#include "globals.h"

enum Suit
{
    SPADES = 0,
    HEARTS,
    DIAMONDS,
    CLUBS
};


struct Card
{
    Suit suit;
    std::string value;

    std::string ToString();
    Card& operator=(const Card& other);
};


class Deck
{
public:
    Deck(uint16_t n_decks = 1 , const std::string& name_ = "Default Deck" );
    Deck(const Deck& other);
    ~Deck();
    Deck& operator=(const Deck& other);

    /// @brief Generates the deck
    void Regenerate(); 

    /// @brief Shuffles the deck
    void Shuffle();

    /// @brief Picks the card on top of the deck and moves it to discard pile. Warning: user must free card memory
    /// @return The next card or NULL if no card remaining
    Card* PickCard();

    /// @brief Number of cards left in current deck
    /// @return Number
    size_t CurrentCount();

    /// @brief Number of cards left in discard pile
    /// @return Number
    size_t DiscardCount();

    /// @brief Converts the deck into a string
    /// @return string
    std::string ToString();

private:
    std::vector<Card> discard_pile;
    std::vector<Card> current_deck;

    uint16_t n_deck; // Number of decks used
    std::string name; // Name of deck
};




#endif // _DECK_H_